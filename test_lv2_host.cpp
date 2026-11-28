#include <lilv/lilv.h>
#include <lv2/atom/atom.h>
#include <lv2/atom/forge.h>
#include <lv2/atom/util.h>
#include <lv2/core/lv2.h>
#include <lv2/patch/patch.h>
#include <lv2/state/state.h>
#include <lv2/urid/urid.h>
#include <lv2/worker/worker.h>

#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

#define BREADBOARD_URI         "https://github.com/breadboard-lv2/breadboard"
#define BREADBOARD_CIRCUIT_URI BREADBOARD_URI "#circuit"

static int g_failures = 0;
#define CHECK(cond, msg, ...) do { \
    if (!(cond)) { \
        std::fprintf(stderr, "FAIL [%s:%d]: " msg "\n", __FILE__, __LINE__, ##__VA_ARGS__); \
        ++g_failures; \
    } \
} while (0)

struct SimpleURIDMap {
    std::unordered_map<std::string, LV2_URID> str_to_id;
    std::vector<std::string> id_to_str{""};

    LV2_URID map(const char* uri) {
        auto it = str_to_id.find(uri);
        if (it != str_to_id.end()) return it->second;
        LV2_URID id = static_cast<LV2_URID>(id_to_str.size());
        id_to_str.emplace_back(uri);
        str_to_id[uri] = id;
        return id;
    }

    static LV2_URID map_cb(LV2_URID_Map_Handle h, const char* uri) {
        return static_cast<SimpleURIDMap*>(h)->map(uri);
    }
};

struct WorkerHarness {
    const LV2_Worker_Interface* iface = nullptr;
    LV2_Handle plugin_handle = nullptr;
    std::vector<std::vector<uint8_t>> pending_jobs;
    std::vector<std::vector<uint8_t>> pending_resps;

    static LV2_Worker_Status schedule_cb(LV2_Worker_Schedule_Handle h, uint32_t size, const void* data) {
        auto* self = static_cast<WorkerHarness*>(h);
        const auto* bytes = static_cast<const uint8_t*>(data);
        self->pending_jobs.emplace_back(bytes, bytes + size);
        return LV2_WORKER_SUCCESS;
    }

    static LV2_Worker_Status respond_cb(LV2_Worker_Respond_Handle h, uint32_t size, const void* data) {
        auto* self = static_cast<WorkerHarness*>(h);
        const auto* bytes = static_cast<const uint8_t*>(data);
        self->pending_resps.emplace_back(bytes, bytes + size);
        return LV2_WORKER_SUCCESS;
    }

    void flush() {
        while (!pending_jobs.empty() || !pending_resps.empty()) {
            auto jobs = std::move(pending_jobs);
            pending_jobs.clear();
            for (const auto& j : jobs) {
                if (iface && iface->work) {
                    iface->work(plugin_handle, respond_cb, this,
                                static_cast<uint32_t>(j.size()), j.data());
                }
            }
            auto resps = std::move(pending_resps);
            pending_resps.clear();
            for (const auto& r : resps) {
                if (iface && iface->work_response) {
                    iface->work_response(plugin_handle,
                                         static_cast<uint32_t>(r.size()), r.data());
                }
            }
        }
    }
};

struct SavedEntry {
    LV2_URID type;
    uint32_t flags;
    std::vector<uint8_t> data;
};

struct StateStore {
    std::unordered_map<LV2_URID, SavedEntry> entries;

    static LV2_State_Status store_cb(LV2_State_Handle h, uint32_t key,
                                     const void* val, size_t size,
                                     uint32_t type, uint32_t flags) {
        auto* self = static_cast<StateStore*>(h);
        const auto* b = static_cast<const uint8_t*>(val);
        self->entries[key] = {type, flags, std::vector<uint8_t>(b, b + size)};
        return LV2_STATE_SUCCESS;
    }

    static const void* retrieve_cb(LV2_State_Handle h, uint32_t key,
                                   size_t* size, uint32_t* type, uint32_t* flags) {
        auto* self = static_cast<StateStore*>(h);
        auto it = self->entries.find(key);
        if (it == self->entries.end()) return nullptr;
        if (size) *size = it->second.data.size();
        if (type) *type = it->second.type;
        if (flags) *flags = it->second.flags;
        return it->second.data.data();
    }
};

int main(int argc, char** argv) {
    const char* bundle_path = (argc > 1) ? argv[1] : "build/breadboard.lv2/";
    std::printf("=== LV2 Host Integration Test (Lilv + Worker + Patch + State) ===\n");
    std::printf("  Loading bundle: %s\n", bundle_path);

    LilvWorld* world = lilv_world_new();
    LilvNode* bundle_uri = lilv_new_file_uri(world, nullptr, bundle_path);
    lilv_world_load_bundle(world, bundle_uri);

    LilvNode* plugin_uri = lilv_new_uri(world, BREADBOARD_URI);
    const LilvPlugins* plugins = lilv_world_get_all_plugins(world);
    const LilvPlugin* plugin = lilv_plugins_get_by_uri(plugins, plugin_uri);
    CHECK(plugin != nullptr, "Failed to discover plugin %s in bundle", BREADBOARD_URI);
    if (!plugin) return 1;

    LilvNode* name_node = lilv_plugin_get_name(plugin);
    uint32_t n_ports = lilv_plugin_get_num_ports(plugin);
    std::printf("  Discovered plugin: '%s', ports=%u\n", lilv_node_as_string(name_node), n_ports);
    CHECK(n_ports == 16, "Expected 16 LV2 ports, got %u", n_ports);
    lilv_node_free(name_node);

    SimpleURIDMap urid_map;
    LV2_URID_Map lv2_map = {&urid_map, SimpleURIDMap::map_cb};
    LV2_Feature map_feature = {LV2_URID__map, &lv2_map};

    WorkerHarness worker;
    LV2_Worker_Schedule lv2_sched = {&worker, WorkerHarness::schedule_cb};
    LV2_Feature worker_feature = {LV2_WORKER__schedule, &lv2_sched};

    const LV2_Feature* features[] = {&map_feature, &worker_feature, nullptr};

    LilvInstance* inst = lilv_plugin_instantiate(plugin, 48000.0, features);
    CHECK(inst != nullptr, "Failed to instantiate LV2 plugin");
    if (!inst) return 1;

    const LV2_Descriptor* desc = lilv_instance_get_descriptor(inst);
    LV2_Handle handle = lilv_instance_get_handle(inst);
    worker.plugin_handle = handle;
    worker.iface = static_cast<const LV2_Worker_Interface*>(desc->extension_data(LV2_WORKER__interface));
    const auto* state_iface = static_cast<const LV2_State_Interface*>(desc->extension_data(LV2_STATE__interface));
    CHECK(worker.iface != nullptr, "Missing LV2 Worker interface");
    CHECK(state_iface != nullptr, "Missing LV2 State interface");

    // Port buffers
    constexpr uint32_t N = 256;
    std::vector<float> in_buf(N, 0.0f);
    std::vector<float> out_buf(N, 0.0f);
    std::vector<uint8_t> ctrl_buf(16384, 0);
    std::vector<uint8_t> notify_buf(16384, 0);

    float p_preset = 1.0f, p_pot1 = 0.85f, p_pot2 = 0.55f, p_pot3 = 0.50f, p_pot4 = 0.50f;
    float p_in_lvl = 0.0f, p_out_lvl = 0.0f, p_vcc = 9.0f, p_os = 2.0f;
    float p_peak = -60.0f, p_status = -1.0f, p_nodes = 0.0f;

    auto connectAll = [&](LilvInstance* target) {
        lilv_instance_connect_port(target, 0, in_buf.data());
        lilv_instance_connect_port(target, 1, out_buf.data());
        lilv_instance_connect_port(target, 2, ctrl_buf.data());
        lilv_instance_connect_port(target, 3, notify_buf.data());
        lilv_instance_connect_port(target, 4, &p_preset);
        lilv_instance_connect_port(target, 5, &p_pot1);
        lilv_instance_connect_port(target, 6, &p_pot2);
        lilv_instance_connect_port(target, 7, &p_pot3);
        lilv_instance_connect_port(target, 8, &p_pot4);
        lilv_instance_connect_port(target, 9, &p_in_lvl);
        lilv_instance_connect_port(target, 10, &p_out_lvl);
        lilv_instance_connect_port(target, 11, &p_vcc);
        lilv_instance_connect_port(target, 12, &p_os);
        lilv_instance_connect_port(target, 13, &p_peak);
        lilv_instance_connect_port(target, 14, &p_status);
        lilv_instance_connect_port(target, 15, &p_nodes);
    };

    connectAll(inst);
    lilv_instance_activate(inst);

    LV2_Atom_Forge forge;
    lv2_atom_forge_init(&forge, &lv2_map);

    auto clearSeq = [&](std::vector<uint8_t>& buf) {
        auto* seq = reinterpret_cast<LV2_Atom_Sequence*>(buf.data());
        seq->atom.type = urid_map.map(LV2_ATOM__Sequence);
        seq->atom.size = sizeof(LV2_Atom_Sequence_Body);
        seq->body.unit = 0;
        seq->body.pad = 0;
    };
    auto resetNotifyCap = [&]() {
        auto* seq = reinterpret_cast<LV2_Atom_Sequence*>(notify_buf.data());
        seq->atom.size = static_cast<uint32_t>(notify_buf.size());
    };

    // Run 40 blocks (~213ms) of 220Hz sine through default Silicon Fuzz Face
    for (int blk = 0; blk < 40; ++blk) {
        for (uint32_t i = 0; i < N; ++i) {
            double t = static_cast<double>(blk * N + i) / 48000.0;
            in_buf[i] = static_cast<float>(0.4 * std::sin(2.0 * 3.14159265358979323846 * 220.0 * t));
        }
        clearSeq(ctrl_buf);
        resetNotifyCap();
        lilv_instance_run(inst, N);
        worker.flush();
    }
    std::printf("  Default Si Fuzz Face: status=%.0f, nodes=%.0f, out_peak=%.1f dB\n", p_status, p_nodes, p_peak);
    CHECK(p_status == 0.0f, "Expected circuit_status=0 (Ok)");
    CHECK(p_nodes == 11.0f, "Expected 11 active nodes for Si Fuzz Face, got %.0f", p_nodes);
    CHECK(p_peak > -15.0f, "Expected strong audio output, got %.1f dB", p_peak);

    // Send custom breadboard circuit via LV2 Patch Set (voltage divider: IN -> 10k -> OUT -> 10k -> GND)
    const char* custom_dsl = "W:W1:IN,A1:orange;R:R1:B1,B5:10k;R:R2:C5,GN5:10k;W:W2:D5,OUT:green";
    {
        LV2_Atom_Forge_Frame seq_frame, obj_frame;
        lv2_atom_forge_set_buffer(&forge, ctrl_buf.data(), static_cast<uint32_t>(ctrl_buf.size()));
        lv2_atom_forge_sequence_head(&forge, &seq_frame, 0);
        lv2_atom_forge_frame_time(&forge, 0);
        lv2_atom_forge_object(&forge, &obj_frame, 0, urid_map.map(LV2_PATCH__Set));
        lv2_atom_forge_key(&forge, urid_map.map(LV2_PATCH__property));
        lv2_atom_forge_urid(&forge, urid_map.map(BREADBOARD_CIRCUIT_URI));
        lv2_atom_forge_key(&forge, urid_map.map(LV2_PATCH__value));
        lv2_atom_forge_string(&forge, custom_dsl, static_cast<uint32_t>(std::strlen(custom_dsl)));
        lv2_atom_forge_pop(&forge, &obj_frame);
        lv2_atom_forge_pop(&forge, &seq_frame);

        resetNotifyCap();
        lilv_instance_run(inst, N);
        worker.flush();
    }

    // Run 10 blocks to finish crossfade and check new node count + clean divider level
    double rms_sq = 0.0;
    for (int blk = 0; blk < 10; ++blk) {
        for (uint32_t i = 0; i < N; ++i) {
            double t = static_cast<double>(blk * N + i) / 48000.0;
            in_buf[i] = static_cast<float>(0.5 * std::sin(2.0 * 3.14159265358979323846 * 400.0 * t));
        }
        clearSeq(ctrl_buf);
        resetNotifyCap();
        lilv_instance_run(inst, N);
        worker.flush();
        if (blk == 9) {
            for (uint32_t i = 0; i < N; ++i) rms_sq += out_buf[i] * out_buf[i];
        }
    }
    double divider_rms = std::sqrt(rms_sq / N);
    std::printf("  Custom Patch Circuit: status=%.0f, nodes=%.0f, rms=%.4f\n", p_status, p_nodes, divider_rms);
    CHECK(p_status == 0.0f, "Custom circuit status should be Ok");
    CHECK(p_nodes == 3.0f, "Custom divider should have 3 nodes (VCC, IN, OUT), got %.0f", p_nodes);
    CHECK(divider_rms > 0.12 && divider_rms < 0.22, "Custom divider RMS unexpected: %.4f", divider_rms);

    // Save LV2 State -> destroy -> fresh instance -> Restore LV2 State
    StateStore store;
    LV2_State_Status st_save = state_iface->save(handle, StateStore::store_cb, &store, 0, nullptr);
    CHECK(st_save == LV2_STATE_SUCCESS, "state:save failed");

    lilv_instance_deactivate(inst);
    lilv_instance_free(inst);

    LilvInstance* inst2 = lilv_plugin_instantiate(plugin, 48000.0, features);
    CHECK(inst2 != nullptr, "Failed to create second instance");
    LV2_Handle handle2 = lilv_instance_get_handle(inst2);
    worker.plugin_handle = handle2;
    connectAll(inst2);

    LV2_State_Status st_rest = state_iface->restore(handle2, StateStore::retrieve_cb, &store, 0, nullptr);
    CHECK(st_rest == LV2_STATE_SUCCESS, "state:restore failed");
    lilv_instance_activate(inst2);

    clearSeq(ctrl_buf);
    resetNotifyCap();
    lilv_instance_run(inst2, N);
    std::printf("  Restored State: status=%.0f, nodes=%.0f\n", p_status, p_nodes);
    CHECK(p_nodes == 3.0f, "Restored custom circuit should still have 3 nodes, got %.0f", p_nodes);

    // Verify shorted-rail safety via Patch Set
    const char* short_dsl = "W:W1:VP1,GN1:red";
    {
        LV2_Atom_Forge_Frame seq_frame, obj_frame;
        lv2_atom_forge_set_buffer(&forge, ctrl_buf.data(), static_cast<uint32_t>(ctrl_buf.size()));
        lv2_atom_forge_sequence_head(&forge, &seq_frame, 0);
        lv2_atom_forge_frame_time(&forge, 0);
        lv2_atom_forge_object(&forge, &obj_frame, 0, urid_map.map(LV2_PATCH__Set));
        lv2_atom_forge_key(&forge, urid_map.map(LV2_PATCH__property));
        lv2_atom_forge_urid(&forge, urid_map.map(BREADBOARD_CIRCUIT_URI));
        lv2_atom_forge_key(&forge, urid_map.map(LV2_PATCH__value));
        lv2_atom_forge_string(&forge, short_dsl, static_cast<uint32_t>(std::strlen(short_dsl)));
        lv2_atom_forge_pop(&forge, &obj_frame);
        lv2_atom_forge_pop(&forge, &seq_frame);

        resetNotifyCap();
        lilv_instance_run(inst2, N);
        worker.flush();
        clearSeq(ctrl_buf);
        resetNotifyCap();
        lilv_instance_run(inst2, N);
    }
    std::printf("  Shorted Rail Safety: status=%.0f (expect 2)\n", p_status);
    CHECK(p_status == 2.0f, "Shorted rail must report status=2");

    lilv_instance_deactivate(inst2);
    lilv_instance_free(inst2);
    lilv_node_free(plugin_uri);
    lilv_node_free(bundle_uri);
    lilv_world_free(world);

    if (g_failures == 0) {
        std::printf("\nALL LV2 HOST INTEGRATION TESTS PASSED!\n");
        return 0;
    }
    std::fprintf(stderr, "\nFAILED with %d errors.\n", g_failures);
    return 1;
}
