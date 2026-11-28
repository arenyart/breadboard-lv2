#include "../circuit/mna_solver.hpp"
#include "../circuit/netlist.hpp"
#include "../circuit/presets.hpp"

#include <lv2/atom/atom.h>
#include <lv2/atom/forge.h>
#include <lv2/atom/util.h>
#include <lv2/core/lv2.h>
#include <lv2/log/log.h>
#include <lv2/log/logger.h>
#include <lv2/patch/patch.h>
#include <lv2/state/state.h>
#include <lv2/urid/urid.h>
#include <lv2/worker/worker.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>

#define BREADBOARD_URI         "https://github.com/breadboard-lv2/breadboard"
#define BREADBOARD_CIRCUIT_URI BREADBOARD_URI "#circuit"

namespace {

enum PortIndex : uint32_t {
    PORT_IN             = 0,
    PORT_OUT            = 1,
    PORT_CONTROL        = 2,
    PORT_NOTIFY         = 3,
    PORT_PRESET         = 4,
    PORT_POT1           = 5,
    PORT_POT2           = 6,
    PORT_POT3           = 7,
    PORT_POT4           = 8,
    PORT_INPUT_LEVEL    = 9,
    PORT_OUTPUT_LEVEL   = 10,
    PORT_VCC            = 11,
    PORT_OVERSAMPLE     = 12,
    PORT_OUT_PEAK       = 13,
    PORT_CIRCUIT_STATUS = 14,
    PORT_NODE_COUNT     = 15
};

constexpr size_t kMaxCircuitStringLen = 8192;
constexpr int kCrossfadeSamples = 128;
constexpr double kFullScaleVolts = 0.5; // 0 dBFS <-> 0.5V peak guitar pickup reference

struct URIs {
    LV2_URID atom_Blank;
    LV2_URID atom_Object;
    LV2_URID atom_String;
    LV2_URID atom_URID;
    LV2_URID patch_Get;
    LV2_URID patch_Set;
    LV2_URID patch_property;
    LV2_URID patch_value;
    LV2_URID bb_circuit;
};

enum class WorkOp : uint32_t {
    CompileCircuit = 1,
    FreeSolver = 2
};

struct WorkMessage {
    WorkOp op;
    double sample_rate;
    int oversample;
    double vcc;
    std::array<double, 4> pots;
    breadboard::MNASolver* solver_ptr; // used for FreeSolver or response
    uint32_t dsl_len;
    char dsl[kMaxCircuitStringLen];
};

struct WorkResponse {
    breadboard::MNASolver* new_solver;
    uint32_t dsl_len;
    char dsl[kMaxCircuitStringLen];
};

struct BreadboardPlugin {
    // LV2 host features
    LV2_URID_Map* map = nullptr;
    LV2_Worker_Schedule* schedule = nullptr;
    LV2_Log_Log* log = nullptr;
    LV2_Log_Logger logger{};
    URIs uris{};
    LV2_Atom_Forge forge{};

    // Connected ports
    const float* p_in = nullptr;
    float* p_out = nullptr;
    const LV2_Atom_Sequence* p_control = nullptr;
    LV2_Atom_Sequence* p_notify = nullptr;

    const float* p_preset = nullptr;
    const float* p_pot1 = nullptr;
    const float* p_pot2 = nullptr;
    const float* p_pot3 = nullptr;
    const float* p_pot4 = nullptr;
    const float* p_input_level = nullptr;
    const float* p_output_level = nullptr;
    const float* p_vcc = nullptr;
    const float* p_oversample = nullptr;

    float* p_out_peak = nullptr;
    float* p_circuit_status = nullptr;
    float* p_node_count = nullptr;

    // Audio / solver state
    double sample_rate = 48000.0;
    int last_preset = 1; // Default: Silicon Fuzz Face
    int last_oversample = 2;
    bool notify_needed = true;
    bool first_run = true;

    breadboard::MNASolver* active_solver = nullptr;
    breadboard::MNASolver* prev_solver = nullptr;
    int xfade_pos = 0;

    std::string current_dsl;

    // Peak metering
    float peak_env = 0.0f;
    float peak_decay = 0.9999f;
};

static void mapURIs(LV2_URID_Map* map, URIs* uris) {
    uris->atom_Blank     = map->map(map->handle, LV2_ATOM__Blank);
    uris->atom_Object    = map->map(map->handle, LV2_ATOM__Object);
    uris->atom_String    = map->map(map->handle, LV2_ATOM__String);
    uris->atom_URID      = map->map(map->handle, LV2_ATOM__URID);
    uris->patch_Get      = map->map(map->handle, LV2_PATCH__Get);
    uris->patch_Set      = map->map(map->handle, LV2_PATCH__Set);
    uris->patch_property = map->map(map->handle, LV2_PATCH__property);
    uris->patch_value    = map->map(map->handle, LV2_PATCH__value);
    uris->bb_circuit     = map->map(map->handle, BREADBOARD_CIRCUIT_URI);
}

static breadboard::MNASolver* buildSolverFromDSL(const std::string& dsl,
                                                 double sample_rate,
                                                 int oversample,
                                                 double vcc,
                                                 const std::array<double, 4>& pots) {
    auto net = breadboard::compileBreadboardNetlist(dsl);
    auto* solver = new breadboard::MNASolver();
    solver->compile(net, sample_rate, oversample, vcc, pots);
    return solver;
}

static void requestCircuitCompile(BreadboardPlugin* self,
                                  const char* dsl,
                                  size_t len,
                                  double vcc,
                                  const std::array<double, 4>& pots) {
    if (len >= kMaxCircuitStringLen) len = kMaxCircuitStringLen - 1;

    if (self->schedule) {
        WorkMessage msg{};
        msg.op = WorkOp::CompileCircuit;
        msg.sample_rate = self->sample_rate;
        msg.oversample = self->last_oversample;
        msg.vcc = vcc;
        msg.pots = pots;
        msg.solver_ptr = nullptr;
        msg.dsl_len = static_cast<uint32_t>(len);
        std::memcpy(msg.dsl, dsl, len);
        msg.dsl[len] = '\0';
        self->schedule->schedule_work(self->schedule->handle,
                                      offsetof(WorkMessage, dsl) + len + 1,
                                      &msg);
    } else {
        // Fallback for hosts without LV2 Worker
        std::string s(dsl, len);
        auto* next = buildSolverFromDSL(s, self->sample_rate, self->last_oversample, vcc, pots);
        delete self->prev_solver;
        self->prev_solver = self->active_solver;
        self->active_solver = next;
        self->xfade_pos = 0;
        self->current_dsl = std::move(s);
        self->notify_needed = true;
    }
}

static void retirePrevSolver(BreadboardPlugin* self) {
    if (!self->prev_solver) return;
    if (self->schedule) {
        WorkMessage msg{};
        msg.op = WorkOp::FreeSolver;
        msg.solver_ptr = self->prev_solver;
        self->prev_solver = nullptr;
        self->schedule->schedule_work(self->schedule->handle,
                                      offsetof(WorkMessage, dsl),
                                      &msg);
    } else {
        delete self->prev_solver;
        self->prev_solver = nullptr;
    }
}

static LV2_Handle instantiate(const LV2_Descriptor* /*descriptor*/,
                              double rate,
                              const char* /*bundle_path*/,
                              const LV2_Feature* const* features) {
    auto* self = new BreadboardPlugin();
    self->sample_rate = (rate > 1000.0) ? rate : 48000.0;
    self->peak_decay = std::exp(-1.0f / static_cast<float>(0.25 * self->sample_rate));

    for (int i = 0; features[i]; ++i) {
        if (std::strcmp(features[i]->URI, LV2_URID__map) == 0) {
            self->map = static_cast<LV2_URID_Map*>(features[i]->data);
        } else if (std::strcmp(features[i]->URI, LV2_WORKER__schedule) == 0) {
            self->schedule = static_cast<LV2_Worker_Schedule*>(features[i]->data);
        } else if (std::strcmp(features[i]->URI, LV2_LOG__log) == 0) {
            self->log = static_cast<LV2_Log_Log*>(features[i]->data);
        }
    }

    if (!self->map) {
        delete self;
        return nullptr;
    }

    lv2_log_logger_init(&self->logger, self->map, self->log);
    mapURIs(self->map, &self->uris);
    lv2_atom_forge_init(&self->forge, self->map);

    // Initialize default Silicon Fuzz Face preset
    const auto& preset = breadboard::getPresets()[self->last_preset];
    self->current_dsl = preset.netlist;
    std::array<double, 4> init_pots = {
        preset.default_pots[0], preset.default_pots[1],
        preset.default_pots[2], preset.default_pots[3]
    };
    self->active_solver = buildSolverFromDSL(self->current_dsl, self->sample_rate, 2, 9.0, init_pots);
    self->notify_needed = true;
    return self;
}

static void connect_port(LV2_Handle instance, uint32_t port, void* data) {
    auto* self = static_cast<BreadboardPlugin*>(instance);
    switch (static_cast<PortIndex>(port)) {
        case PORT_IN:             self->p_in = static_cast<const float*>(data); break;
        case PORT_OUT:            self->p_out = static_cast<float*>(data); break;
        case PORT_CONTROL:        self->p_control = static_cast<const LV2_Atom_Sequence*>(data); break;
        case PORT_NOTIFY:         self->p_notify = static_cast<LV2_Atom_Sequence*>(data); break;
        case PORT_PRESET:         self->p_preset = static_cast<const float*>(data); break;
        case PORT_POT1:           self->p_pot1 = static_cast<const float*>(data); break;
        case PORT_POT2:           self->p_pot2 = static_cast<const float*>(data); break;
        case PORT_POT3:           self->p_pot3 = static_cast<const float*>(data); break;
        case PORT_POT4:           self->p_pot4 = static_cast<const float*>(data); break;
        case PORT_INPUT_LEVEL:    self->p_input_level = static_cast<const float*>(data); break;
        case PORT_OUTPUT_LEVEL:   self->p_output_level = static_cast<const float*>(data); break;
        case PORT_VCC:            self->p_vcc = static_cast<const float*>(data); break;
        case PORT_OVERSAMPLE:     self->p_oversample = static_cast<const float*>(data); break;
        case PORT_OUT_PEAK:       self->p_out_peak = static_cast<float*>(data); break;
        case PORT_CIRCUIT_STATUS: self->p_circuit_status = static_cast<float*>(data); break;
        case PORT_NODE_COUNT:     self->p_node_count = static_cast<float*>(data); break;
    }
}

static void activate(LV2_Handle instance) {
    auto* self = static_cast<BreadboardPlugin*>(instance);
    self->peak_env = 0.0f;
    self->notify_needed = true;
}

static void writeCircuitPatchNotify(BreadboardPlugin* self, int64_t frame_time) {
    if (!self->p_notify) return;
    lv2_atom_forge_frame_time(&self->forge, frame_time);
    LV2_Atom_Forge_Frame frame;
    lv2_atom_forge_object(&self->forge, &frame, 0, self->uris.patch_Set);
    lv2_atom_forge_key(&self->forge, self->uris.patch_property);
    lv2_atom_forge_urid(&self->forge, self->uris.bb_circuit);
    lv2_atom_forge_key(&self->forge, self->uris.patch_value);
    lv2_atom_forge_string(&self->forge, self->current_dsl.c_str(),
                          static_cast<uint32_t>(self->current_dsl.size()));
    lv2_atom_forge_pop(&self->forge, &frame);
}

static void run(LV2_Handle instance, uint32_t n_samples) {
    auto* self = static_cast<BreadboardPlugin*>(instance);
    if (!self->p_in || !self->p_out) return;

    const double pot1 = self->p_pot1 ? std::clamp(static_cast<double>(*self->p_pot1), 0.0, 1.0) : 0.85;
    const double pot2 = self->p_pot2 ? std::clamp(static_cast<double>(*self->p_pot2), 0.0, 1.0) : 0.55;
    const double pot3 = self->p_pot3 ? std::clamp(static_cast<double>(*self->p_pot3), 0.0, 1.0) : 0.50;
    const double pot4 = self->p_pot4 ? std::clamp(static_cast<double>(*self->p_pot4), 0.0, 1.0) : 0.50;
    const std::array<double, 4> pots = {pot1, pot2, pot3, pot4};

    const double in_db  = self->p_input_level  ? std::clamp(static_cast<double>(*self->p_input_level),  -24.0, 24.0) : 0.0;
    const double out_db = self->p_output_level ? std::clamp(static_cast<double>(*self->p_output_level), -24.0, 24.0) : 0.0;
    const double in_gain  = std::pow(10.0, in_db / 20.0) * kFullScaleVolts;
    const double out_gain = std::pow(10.0, out_db / 20.0) / kFullScaleVolts;

    const double vcc = self->p_vcc ? std::clamp(static_cast<double>(*self->p_vcc), 3.0, 18.0) : 9.0;

    // Check oversample mode change
    int os = self->p_oversample ? static_cast<int>(std::lround(*self->p_oversample)) : 2;
    if (os != 1 && os != 2 && os != 4) os = 2;
    if (os != self->last_oversample) {
        self->last_oversample = os;
        if (self->active_solver) {
            self->active_solver->setSampleRate(self->sample_rate, os);
        }
    }

    // Prepare notify atom sequence
    LV2_Atom_Forge_Frame notify_frame{};
    if (self->p_notify) {
        const uint32_t out_capacity = self->p_notify->atom.size;
        lv2_atom_forge_set_buffer(&self->forge, reinterpret_cast<uint8_t*>(self->p_notify), out_capacity);
        lv2_atom_forge_sequence_head(&self->forge, &notify_frame, 0);
    }

    // Check preset control port change (skip first_run so restored LV2 State isn't overwritten)
    if (self->p_preset) {
        int preset_idx = static_cast<int>(std::lround(*self->p_preset));
        preset_idx = std::clamp(preset_idx, 0, static_cast<int>(breadboard::kNumPresets - 1));
        if (self->first_run) {
            self->last_preset = preset_idx;
            self->first_run = false;
        } else if (preset_idx != self->last_preset) {
            self->last_preset = preset_idx;
            const char* preset_dsl = breadboard::getPresets()[preset_idx].netlist;
            requestCircuitCompile(self, preset_dsl, std::strlen(preset_dsl), vcc, pots);
        }
    } else {
        self->first_run = false;
    }

    // Handle incoming LV2 Atom patch messages
    if (self->p_control) {
        LV2_ATOM_SEQUENCE_FOREACH(self->p_control, ev) {
            if (ev->body.type == self->uris.atom_Object || ev->body.type == self->uris.atom_Blank) {
                const auto* obj = reinterpret_cast<const LV2_Atom_Object*>(&ev->body);
                if (obj->body.otype == self->uris.patch_Set) {
                    const LV2_Atom* prop = nullptr;
                    const LV2_Atom* val  = nullptr;
                    lv2_atom_object_get(obj,
                                        self->uris.patch_property, &prop,
                                        self->uris.patch_value, &val,
                                        0);
                    if (prop && prop->type == self->uris.atom_URID &&
                        reinterpret_cast<const LV2_Atom_URID*>(prop)->body == self->uris.bb_circuit &&
                        val && val->type == self->uris.atom_String) {
                        const char* str = reinterpret_cast<const char*>(LV2_ATOM_BODY_CONST(val));
                        size_t len = strnlen(str, val->size);
                        requestCircuitCompile(self, str, len, vcc, pots);
                    }
                } else if (obj->body.otype == self->uris.patch_Get) {
                    const LV2_Atom* prop = nullptr;
                    lv2_atom_object_get(obj, self->uris.patch_property, &prop, 0);
                    if (!prop || (prop->type == self->uris.atom_URID &&
                                  reinterpret_cast<const LV2_Atom_URID*>(prop)->body == self->uris.bb_circuit)) {
                        self->notify_needed = true;
                    }
                }
            }
        }
    }

    if (self->notify_needed && self->p_notify) {
        writeCircuitPatchNotify(self, 0);
        self->notify_needed = false;
    }

    if (self->p_notify) {
        lv2_atom_forge_pop(&self->forge, &notify_frame);
    }

    // Process audio block
    float peak = self->peak_env;
    const float decay = self->peak_decay;
    auto* active = self->active_solver;
    auto* prev = self->prev_solver;

    for (uint32_t i = 0; i < n_samples; ++i) {
        double vin = static_cast<double>(self->p_in[i]) * in_gain;
        double vout = active ? active->processSample(vin, vcc, pots) : 0.0;

        if (prev) {
            double vprev = prev->processSample(vin, vcc, pots);
            double mix = static_cast<double>(self->xfade_pos) / static_cast<double>(kCrossfadeSamples);
            vout = vprev * (1.0 - mix) + vout * mix;
            if (++self->xfade_pos >= kCrossfadeSamples) {
                retirePrevSolver(self);
                prev = nullptr;
            }
        }

        double y = vout * out_gain;
        // Soft safety limiter at +12 dBFS (4.0) to protect speakers during wild breadboarding
        if (std::fabs(y) > 2.0) {
            y = 4.0 * std::tanh(y * 0.25);
        }
        float yf = std::isfinite(y) ? static_cast<float>(y) : 0.0f;
        self->p_out[i] = yf;

        float a = std::fabs(yf);
        peak = (a > peak) ? a : (peak * decay);
    }
    self->peak_env = peak;

    // Update monitored output control ports
    if (self->p_out_peak) {
        float db = (peak > 1e-4f) ? (20.0f * std::log10(peak)) : -60.0f;
        *self->p_out_peak = std::clamp(db, -60.0f, 12.0f);
    }
    if (self->p_circuit_status) {
        int st = active ? static_cast<int>(active->status()) : static_cast<int>(breadboard::CircuitStatus::Error);
        *self->p_circuit_status = static_cast<float>(st);
    }
    if (self->p_node_count) {
        int nc = active ? active->numNodes() : 0;
        *self->p_node_count = static_cast<float>(nc);
    }
}

static LV2_Worker_Status work(LV2_Handle /*instance*/,
                              LV2_Worker_Respond_Function respond,
                              LV2_Worker_Respond_Handle handle,
                              uint32_t size,
                              const void* data) {
    if (size < offsetof(WorkMessage, dsl)) {
        return LV2_WORKER_ERR_UNKNOWN;
    }
    const auto* msg = static_cast<const WorkMessage*>(data);

    if (msg->op == WorkOp::FreeSolver) {
        delete msg->solver_ptr;
        return LV2_WORKER_SUCCESS;
    }

    if (msg->op == WorkOp::CompileCircuit) {
        size_t len = std::min<size_t>(msg->dsl_len, kMaxCircuitStringLen - 1);
        std::string dsl(msg->dsl, len);
        auto* solver = buildSolverFromDSL(dsl, msg->sample_rate, msg->oversample, msg->vcc, msg->pots);

        WorkResponse resp{};
        resp.new_solver = solver;
        resp.dsl_len = static_cast<uint32_t>(len);
        std::memcpy(resp.dsl, dsl.c_str(), len);
        resp.dsl[len] = '\0';
        respond(handle, static_cast<uint32_t>(offsetof(WorkResponse, dsl) + len + 1), &resp);
        return LV2_WORKER_SUCCESS;
    }

    return LV2_WORKER_ERR_UNKNOWN;
}

static LV2_Worker_Status work_response(LV2_Handle instance,
                                       uint32_t size,
                                       const void* data) {
    auto* self = static_cast<BreadboardPlugin*>(instance);
    if (size < offsetof(WorkResponse, dsl)) {
        return LV2_WORKER_ERR_UNKNOWN;
    }
    const auto* resp = static_cast<const WorkResponse*>(data);
    if (!resp->new_solver) {
        return LV2_WORKER_SUCCESS;
    }

    // If a previous crossfade is still pending, schedule it for worker cleanup
    if (self->prev_solver) {
        retirePrevSolver(self);
    }
    self->prev_solver = self->active_solver;
    self->active_solver = resp->new_solver;
    self->xfade_pos = 0;

    size_t len = std::min<size_t>(resp->dsl_len, kMaxCircuitStringLen - 1);
    self->current_dsl.assign(resp->dsl, len);
    self->notify_needed = true;
    return LV2_WORKER_SUCCESS;
}

static LV2_State_Status state_save(LV2_Handle instance,
                                   LV2_State_Store_Function store,
                                   LV2_State_Handle handle,
                                   uint32_t /*flags*/,
                                   const LV2_Feature* const* /*features*/) {
    auto* self = static_cast<BreadboardPlugin*>(instance);
    return store(handle,
                 self->uris.bb_circuit,
                 self->current_dsl.c_str(),
                 self->current_dsl.size() + 1,
                 self->uris.atom_String,
                 LV2_STATE_IS_POD | LV2_STATE_IS_PORTABLE);
}

static LV2_State_Status state_restore(LV2_Handle instance,
                                      LV2_State_Retrieve_Function retrieve,
                                      LV2_State_Handle handle,
                                      uint32_t /*flags*/,
                                      const LV2_Feature* const* /*features*/) {
    auto* self = static_cast<BreadboardPlugin*>(instance);
    size_t size = 0;
    uint32_t type = 0;
    uint32_t valflags = 0;
    const void* val = retrieve(handle, self->uris.bb_circuit, &size, &type, &valflags);
    if (!val || type != self->uris.atom_String || size == 0) {
        return LV2_STATE_SUCCESS;
    }

    const char* str = static_cast<const char*>(val);
    size_t len = strnlen(str, std::min<size_t>(size, kMaxCircuitStringLen - 1));
    std::string dsl(str, len);

    std::array<double, 4> pots = {0.75, 0.55, 0.50, 0.50};
    if (self->p_pot1) pots[0] = std::clamp(static_cast<double>(*self->p_pot1), 0.0, 1.0);
    if (self->p_pot2) pots[1] = std::clamp(static_cast<double>(*self->p_pot2), 0.0, 1.0);
    if (self->p_pot3) pots[2] = std::clamp(static_cast<double>(*self->p_pot3), 0.0, 1.0);
    if (self->p_pot4) pots[3] = std::clamp(static_cast<double>(*self->p_pot4), 0.0, 1.0);
    double vcc = self->p_vcc ? std::clamp(static_cast<double>(*self->p_vcc), 3.0, 18.0) : 9.0;

    auto* solver = buildSolverFromDSL(dsl, self->sample_rate, self->last_oversample, vcc, pots);
    delete self->prev_solver;
    self->prev_solver = nullptr;
    delete self->active_solver;
    self->active_solver = solver;
    self->current_dsl = std::move(dsl);
    self->notify_needed = true;
    self->first_run = true; // Don't overwrite restored custom circuit with preset port value
    return LV2_STATE_SUCCESS;
}

static void deactivate(LV2_Handle /*instance*/) {}

static void cleanup(LV2_Handle instance) {
    auto* self = static_cast<BreadboardPlugin*>(instance);
    delete self->active_solver;
    delete self->prev_solver;
    delete self;
}

static const void* extension_data(const char* uri) {
    static const LV2_Worker_Interface worker = {
        work,
        work_response,
        nullptr
    };
    static const LV2_State_Interface state = {
        state_save,
        state_restore
    };
    if (std::strcmp(uri, LV2_WORKER__interface) == 0) {
        return &worker;
    }
    if (std::strcmp(uri, LV2_STATE__interface) == 0) {
        return &state;
    }
    return nullptr;
}

static const LV2_Descriptor kDescriptor = {
    BREADBOARD_URI,
    instantiate,
    connect_port,
    activate,
    run,
    deactivate,
    cleanup,
    extension_data
};

} // namespace

#ifdef BREADBOARD_COMPAT_GLIBCXX
#include <cstdlib>
extern "C" __attribute__((visibility("hidden"))) void __wrap__ZSt28__throw_bad_array_new_lengthv() {
    std::abort();
}
#endif

LV2_SYMBOL_EXPORT
const LV2_Descriptor* lv2_descriptor(uint32_t index) {
    return (index == 0) ? &kDescriptor : nullptr;
}
