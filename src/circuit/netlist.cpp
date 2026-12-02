#include "netlist.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <queue>
#include <unordered_map>

namespace breadboard {

namespace {

constexpr int kStripGND = 0;
constexpr int kStripVCC = 1;
constexpr int kStripIN  = 2;
constexpr int kStripOUT = 3;
constexpr int kTopStripBase = 4;     // 4..33 -> columns 1..30 (rows A..E)
constexpr int kBotStripBase = 34;    // 34..63 -> columns 1..30 (rows F..J)
constexpr int kMaxStrips = 64;
constexpr int kMaxActiveNodes = 48;

struct DSU {
    int parent[kMaxStrips];
    DSU() {
        for (int i = 0; i < kMaxStrips; ++i) parent[i] = i;
    }
    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
    void unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return;
        // Always keep GND (0) as root if present, then VCC (1)
        if (rb == kStripGND) std::swap(ra, rb);
        else if (ra != kStripGND && rb == kStripVCC) std::swap(ra, rb);
        parent[rb] = ra;
    }
};

std::string trimUpper(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
    std::string out;
    out.reserve(end - start);
    for (size_t i = start; i < end; ++i) {
        out.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(s[i]))));
    }
    return out;
}

std::string trimRaw(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
    return s.substr(start, end - start);
}

std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> parts;
    size_t start = 0;
    while (start <= s.size()) {
        size_t pos = s.find(delim, start);
        if (pos == std::string::npos) {
            parts.push_back(s.substr(start));
            break;
        }
        parts.push_back(s.substr(start, pos - start));
        start = pos + 1;
    }
    return parts;
}

double siMultiplier(char c) {
    switch (c) {
        case 'p': case 'P': return 1e-12;
        case 'n': case 'N': return 1e-9;
        case 'u': case 'U': return 1e-6;
        case 'm':           return 1e-3;
        case 'r': case 'R': return 1.0;
        case 'k': case 'K': return 1e3;
        case 'M':           return 1e6;
        case 'g': case 'G': return 1e9;
        default:            return 0.0;
    }
}

int parseSmallInt(const char* s) {
    if (!s || !*s) return -1;
    int val = 0;
    for (const char* p = s; *p; ++p) {
        if (*p < '0' || *p > '9') return -1;
        val = val * 10 + (*p - '0');
        if (val > 10000) return -1;
    }
    return val;
}

} // namespace

bool parseEngineeringValue(const std::string& raw, double& out_val) {
    std::string s = trimRaw(raw);
    if (s.empty()) return false;

    // Strip trailing unit letters like "Ohm", "F", "H"
    while (!s.empty() && (s.back() == 'F' || s.back() == 'H' || s.back() == 'f' || s.back() == 'h')) {
        // Keep 'f' only if it isn't part of anything else; none of our SI prefixes are 'f'/'h'
        s.pop_back();
    }
    if (s.empty()) return false;

    // Handle European/schematic shorthand like "4k7", "2u2", "1M5", "4R7"
    size_t suffix_pos = std::string::npos;
    for (size_t i = 0; i < s.size(); ++i) {
        if (std::isalpha(static_cast<unsigned char>(s[i])) && s[i] != 'e' && s[i] != 'E') {
            suffix_pos = i;
            break;
        }
    }

    if (suffix_pos != std::string::npos) {
        double mult = siMultiplier(s[suffix_pos]);
        if (mult <= 0.0) return false;
        std::string num_str = s.substr(0, suffix_pos);
        if (suffix_pos + 1 < s.size()) {
            // e.g. "4k7" -> "4.7" * 1e3
            std::string frac = s.substr(suffix_pos + 1);
            bool all_digits = !frac.empty();
            for (char ch : frac) {
                if (!std::isdigit(static_cast<unsigned char>(ch))) {
                    all_digits = false;
                    break;
                }
            }
            if (all_digits && num_str.find('.') == std::string::npos) {
                num_str += "." + frac;
            }
        }
        char* endptr = nullptr;
        double base = std::strtod(num_str.c_str(), &endptr);
        if (endptr == num_str.c_str() || !std::isfinite(base) || base <= 0.0) return false;
        out_val = base * mult;
        return std::isfinite(out_val) && out_val > 0.0;
    }

    char* endptr = nullptr;
    double val = std::strtod(s.c_str(), &endptr);
    if (endptr == s.c_str() || !std::isfinite(val) || val <= 0.0) return false;
    out_val = val;
    return true;
}

int parseBreadboardHole(const std::string& raw) {
    std::string h = trimUpper(raw);
    if (h.empty()) return -1;

    if (h == "GND" || h == "0") return kStripGND;
    if (h == "VCC" || h == "+9V" || h == "9V" || h == "VP") return kStripVCC;
    if (h == "IN" || h == "INPUT") return kStripIN;
    if (h == "OUT" || h == "OUTPUT") return kStripOUT;

    // Power rails: VP1..VP30, VPB1..VPB30, GN1..GN30, GNB1..GNB30
    if (h.rfind("VPB", 0) == 0 || h.rfind("VP", 0) == 0) {
        size_t off = (h.rfind("VPB", 0) == 0) ? 3 : 2;
        if (off >= h.size()) return kStripVCC;
        int col = parseSmallInt(h.c_str() + off);
        if (col >= 1 && col <= 30) return kStripVCC;
        return -1;
    }
    if (h.rfind("GNB", 0) == 0 || h.rfind("GN", 0) == 0) {
        size_t off = (h.rfind("GNB", 0) == 0) ? 3 : 2;
        if (off >= h.size()) return kStripGND;
        int col = parseSmallInt(h.c_str() + off);
        if (col >= 1 && col <= 30) return kStripGND;
        return -1;
    }

    // Main breadboard matrix (horizontal layout, A at bottom -> J at top):
    // A1..E30 (bottom strips), F1..J30 (top strips)
    char row = h[0];
    if (row >= 'A' && row <= 'J' && h.size() >= 2) {
        int col = parseSmallInt(h.c_str() + 1);
        if (col < 1 || col > 30) return -1;
        if (row >= 'F') return kTopStripBase + (col - 1);
        return kBotStripBase + (col - 1);
    }

    // Direct strip aliases T1..T30, B1..B30
    if ((row == 'T' || row == 'B') && h.size() >= 2) {
        int col = parseSmallInt(h.c_str() + 1);
        if (col < 1 || col > 30) return -1;
        return (row == 'T' ? kTopStripBase : kBotStripBase) + (col - 1);
    }

    return -1;
}

CompiledNetlist compileBreadboardNetlist(const std::string& dsl) {
    CompiledNetlist net;
    DSU dsu;

    auto entries = split(dsl, ';');
    for (const auto& raw_entry : entries) {
        std::string entry = trimRaw(raw_entry);
        if (entry.empty()) continue;

        auto fields = split(entry, ':');
        if (fields.size() < 3) continue;

        std::string type_str = trimUpper(fields[0]);
        std::string id_str   = trimRaw(fields[1]);
        auto pin_strs        = split(fields[2], ',');
        std::string val_str  = (fields.size() >= 4) ? trimRaw(fields[3]) : "";
        std::string extra    = (fields.size() >= 5) ? trimRaw(fields[4]) : "";

        ParsedComponent comp;
        comp.id = id_str;

        bool valid_pins = true;
        for (const auto& ps : pin_strs) {
            std::string pt = trimRaw(ps);
            int sid = parseBreadboardHole(pt);
            if (sid < 0) {
                valid_pins = false;
                break;
            }
            comp.hole_names.push_back(pt);
            comp.strip_ids.push_back(sid);
        }
        if (!valid_pins) continue;

        if (type_str == "W" || type_str == "WIRE") {
            if (comp.strip_ids.size() < 2) continue;
            comp.type = CompType::Wire;
            comp.model = val_str.empty() ? "blue" : val_str;
            dsu.unite(comp.strip_ids[0], comp.strip_ids[1]);
            net.components.push_back(std::move(comp));
        } else if (type_str == "R") {
            if (comp.strip_ids.size() < 2) continue;
            double r = 0.0;
            if (!parseEngineeringValue(val_str, r)) r = 10e3;
            if (r < 1.0) r = 1.0;
            if (r > 1e8) r = 1e8;
            comp.type = CompType::Resistor;
            comp.value = r;
            net.components.push_back(std::move(comp));
        } else if (type_str == "C") {
            if (comp.strip_ids.size() < 2) continue;
            double c = 0.0;
            if (!parseEngineeringValue(val_str, c)) c = 100e-9;
            if (c < 1e-12) c = 1e-12;
            if (c > 1e-2) c = 1e-2;
            comp.type = CompType::Capacitor;
            comp.value = c;
            net.components.push_back(std::move(comp));
        } else if (type_str == "L") {
            if (comp.strip_ids.size() < 2) continue;
            double l = 0.0;
            if (!parseEngineeringValue(val_str, l)) l = 100e-3;
            if (l < 1e-7) l = 1e-7;
            if (l > 100.0) l = 100.0;
            comp.type = CompType::Inductor;
            comp.value = l;
            net.components.push_back(std::move(comp));
        } else if (type_str == "D") {
            if (comp.strip_ids.size() < 2) continue;
            comp.type = CompType::Diode;
            comp.model = val_str.empty() ? "1N4148" : trimUpper(val_str);
            net.components.push_back(std::move(comp));
        } else if (type_str == "Q") {
            if (comp.strip_ids.size() < 3) continue;
            comp.type = CompType::BJT;
            comp.model = val_str.empty() ? "2N3904" : trimUpper(val_str);
            net.components.push_back(std::move(comp));
        } else if (type_str == "P" || type_str == "POT") {
            if (comp.strip_ids.size() < 3) continue;
            double r = 0.0;
            if (!parseEngineeringValue(val_str, r)) r = 100e3;
            if (r < 100.0) r = 100.0;
            if (r > 1e7) r = 1e7;
            comp.type = CompType::Potentiometer;
            comp.value = r;
            comp.pot_index = 0;
            comp.pot_taper = PotTaper::Linear;
            if (!extra.empty()) {
                auto ep = split(extra, ',');
                if (!ep.empty()) {
                    int idx = parseSmallInt(trimRaw(ep[0]).c_str()) - 1;
                    if (idx < 0) idx = 0;
                    if (idx > 3) idx = 3;
                    comp.pot_index = idx;
                }
                if (ep.size() >= 2) {
                    std::string t = trimUpper(ep[1]);
                    if (t == "A" || t == "LOG") comp.pot_taper = PotTaper::AudioLog;
                    else if (t == "C" || t == "RLOG" || t == "REV") comp.pot_taper = PotTaper::ReverseLog;
                    else comp.pot_taper = PotTaper::Linear;
                }
            }
            net.components.push_back(std::move(comp));
        } else if (type_str == "O" || type_str == "OPAMP") {
            if (comp.strip_ids.size() < 3) continue;
            comp.type = CompType::OpAmp;
            comp.model = val_str.empty() ? "TL072" : trimUpper(val_str);
            net.components.push_back(std::move(comp));
        } else if (type_str == "J" || type_str == "JFET") {
            if (comp.strip_ids.size() < 3) continue;
            comp.type = CompType::JFET;
            comp.model = val_str.empty() ? "J201" : trimUpper(val_str);
            net.components.push_back(std::move(comp));
        } else if (type_str == "M" || type_str == "MOSFET") {
            if (comp.strip_ids.size() < 3) continue;
            comp.type = CompType::MOSFET;
            comp.model = val_str.empty() ? "BS170" : trimUpper(val_str);
            net.components.push_back(std::move(comp));
        } else if (type_str == "V" || type_str == "OPTO" || type_str == "VACTROL") {
            std::string mdl = val_str.empty() ? "VTL5C1" : trimUpper(val_str);
            bool is_lfo = (mdl == "OPTO_LFO" || comp.strip_ids.size() == 2);
            if (is_lfo) {
                if (comp.strip_ids.size() < 2) continue;
                mdl = "OPTO_LFO";
            } else {
                if (comp.strip_ids.size() < 4) continue;
            }
            comp.type = CompType::Vactrol;
            comp.model = mdl;
            comp.pot_index = 0;  // Default Rate = Pot 1
            comp.pot_index2 = 2; // Default Depth = Pot 3
            if (!extra.empty()) {
                auto ep = split(extra, ',');
                if (!ep.empty()) {
                    int idx = parseSmallInt(trimRaw(ep[0]).c_str()) - 1;
                    if (idx >= 0 && idx <= 3) comp.pot_index = idx;
                }
                if (ep.size() >= 2) {
                    int idx2 = parseSmallInt(trimRaw(ep[1]).c_str()) - 1;
                    if (idx2 >= 0 && idx2 <= 3) comp.pot_index2 = idx2;
                }
            }
            net.components.push_back(std::move(comp));
        } else if (type_str == "X" || type_str == "JACK") {
            if (comp.strip_ids.empty()) continue;
            std::string role = trimUpper(val_str);
            bool is_out = (role == "OUT" || role == "OUTPUT");
            comp.type = CompType::Jack;
            comp.model = is_out ? "OUT" : "IN";
            // Pin 0 = Tip (Signal), optional Pin 1 = Sleeve (GND)
            dsu.unite(comp.strip_ids[0], is_out ? kStripOUT : kStripIN);
            if (comp.strip_ids.size() >= 2) {
                dsu.unite(comp.strip_ids[1], kStripGND);
            }
            net.components.push_back(std::move(comp));
        } else if (type_str == "S" || type_str == "SW" || type_str == "SWITCH") {
            if (comp.strip_ids.size() < 3) continue;
            comp.type = CompType::Switch;
            std::string pos = trimUpper(val_str);
            comp.model = (pos == "B" || pos == "1") ? "B" : "A";
            comp.pot_index = -1; // static toggle unless extra binds knob 1..4
            if (!extra.empty()) {
                int idx = parseSmallInt(trimRaw(extra).c_str()) - 1;
                if (idx >= 0 && idx <= 3) comp.pot_index = idx;
            }
            net.components.push_back(std::move(comp));
        } else if (type_str == "B" || type_str == "BBD" || type_str == "DELAY") {
            if (comp.strip_ids.size() < 2) continue;
            comp.type = CompType::Delay;
            comp.model = val_str.empty() ? "PT2399" : trimUpper(val_str);
            comp.pot_index = 0;  // Default Time/Rate = Pot 1
            comp.pot_index2 = 2; // Default Depth = Pot 3
            if (!extra.empty()) {
                auto ep = split(extra, ',');
                if (!ep.empty()) {
                    int idx = parseSmallInt(trimRaw(ep[0]).c_str()) - 1;
                    if (idx >= 0 && idx <= 3) comp.pot_index = idx;
                }
                if (ep.size() >= 2) {
                    int idx2 = parseSmallInt(trimRaw(ep[1]).c_str()) - 1;
                    if (idx2 >= 0 && idx2 <= 3) comp.pot_index2 = idx2;
                }
            }
            net.components.push_back(std::move(comp));
        } else if (type_str == "A" || type_str == "OTA") {
            if (comp.strip_ids.size() < 3) continue;
            comp.type = CompType::OTA;
            comp.model = val_str.empty() ? "CA3080" : trimUpper(val_str);
            comp.pot_index = -1; // 4-pin uses real Iabc pin; 3-pin can bind knob 1..4
            if (!extra.empty()) {
                int idx = parseSmallInt(trimRaw(extra).c_str()) - 1;
                if (idx >= 0 && idx <= 3) comp.pot_index = idx;
            }
            net.components.push_back(std::move(comp));
        } else if (type_str == "T" || type_str == "XFMR") {
            std::string mdl = val_str.empty() ? "XFMR_1_1" : trimUpper(val_str);
            bool is_ct = (mdl == "XFMR_CT" || comp.strip_ids.size() >= 5);
            if (is_ct) {
                if (comp.strip_ids.size() < 5) continue;
                mdl = "XFMR_CT";
            } else {
                if (comp.strip_ids.size() < 4) continue;
            }
            comp.type = CompType::Transformer;
            comp.model = mdl;
            net.components.push_back(std::move(comp));
        } else if (type_str == "E" || type_str == "TUBE" || type_str == "VALVE") {
            if (comp.strip_ids.size() < 3) continue;
            comp.type = CompType::Tube;
            comp.model = val_str.empty() ? "12AU7" : trimUpper(val_str);
            net.components.push_back(std::move(comp));
        }
    }

    // Check for VCC-to-GND rail short
    if (dsu.find(kStripVCC) == dsu.find(kStripGND)) {
        net.status = CircuitStatus::ShortedRail;
        net.error_msg = "Power rail short: +9V connected directly to GND";
        return net;
    }

    // Assign compact node IDs (0 is always GND)
    int root_to_node[kMaxStrips];
    std::fill(std::begin(root_to_node), std::end(root_to_node), -1);
    int gnd_root = dsu.find(kStripGND);
    root_to_node[gnd_root] = 0;

    int next_node = 1;
    auto assignNode = [&](int strip_id) -> int {
        int r = dsu.find(strip_id);
        if (root_to_node[r] >= 0) return root_to_node[r];
        if (next_node > kMaxActiveNodes) return -1;
        root_to_node[r] = next_node++;
        return root_to_node[r];
    };

    net.vcc_node = assignNode(kStripVCC);
    net.in_node  = assignNode(kStripIN);
    net.out_node = assignNode(kStripOUT);

    for (auto& comp : net.components) {
        if (comp.type == CompType::Wire || comp.type == CompType::Jack) continue;
        comp.nodes.clear();
        for (int sid : comp.strip_ids) {
            int nid = assignNode(sid);
            if (nid < 0) {
                net.status = CircuitStatus::Error;
                net.error_msg = "Circuit exceeds maximum node limit (48)";
                return net;
            }
            comp.nodes.push_back(nid);
        }
    }

    net.num_nodes = next_node - 1;

    // Check connectivity from IN to OUT via non-ground nodes (detects open circuit)
    if (net.in_node == 0 || net.out_node == 0) {
        net.status = CircuitStatus::OpenPath;
        net.error_msg = (net.in_node == 0) ? "Input shorted to GND" : "Output shorted to GND";
        return net;
    }
    if (net.in_node != net.out_node) {
        std::vector<std::vector<int>> adj(static_cast<size_t>(net.num_nodes + 1));
        auto addEdge = [&](int a, int b) {
            if (a > 0 && b > 0 && a != b) {
                adj[static_cast<size_t>(a)].push_back(b);
                adj[static_cast<size_t>(b)].push_back(a);
            }
        };
        for (const auto& c : net.components) {
            if (c.type == CompType::Wire || c.type == CompType::Jack) continue;
            if (c.type == CompType::Vactrol && c.nodes.size() >= 4) {
                // LDR pins (0,1) are optically coupled but galvanically isolated from LED pins (2,3)
                addEdge(c.nodes[0], c.nodes[1]);
                addEdge(c.nodes[2], c.nodes[3]);
                continue;
            }
            for (size_t i = 0; i < c.nodes.size(); ++i) {
                for (size_t j = i + 1; j < c.nodes.size(); ++j) {
                    addEdge(c.nodes[i], c.nodes[j]);
                }
            }
        }
        std::vector<bool> vis(static_cast<size_t>(net.num_nodes + 1), false);
        std::queue<int> q;
        q.push(net.in_node);
        vis[static_cast<size_t>(net.in_node)] = true;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (u == net.out_node) break;
            for (int v : adj[static_cast<size_t>(u)]) {
                if (!vis[static_cast<size_t>(v)]) {
                    vis[static_cast<size_t>(v)] = true;
                    q.push(v);
                }
            }
        }
        if (!vis[static_cast<size_t>(net.out_node)]) {
            net.status = CircuitStatus::OpenPath;
            net.error_msg = "No electrical path between IN and OUT";
            return net;
        }
    }

    net.status = CircuitStatus::Ok;
    return net;
}

} // namespace breadboard
