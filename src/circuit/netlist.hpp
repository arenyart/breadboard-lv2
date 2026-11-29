#pragma once

#include "components.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace breadboard {

enum class CircuitStatus : int {
    Ok = 0,
    OpenPath = 1,
    ShortedRail = 2,
    Error = 3
};

struct ParsedComponent {
    CompType type = CompType::Wire;
    std::string id;
    std::vector<std::string> hole_names;
    std::vector<int> strip_ids;   // raw breadboard strip IDs
    std::vector<int> nodes;       // compacted electrical node IDs (0 = GND)
    double value = 0.0;           // Ohms, Farads, Henries
    std::string model;            // Diode/BJT/OpAmp/JFET/MOSFET/Vactrol model or wire color
    int pot_index = 0;            // 0..3 for POT1..POT4 (or LFO Rate pot)
    int pot_index2 = 2;           // 0..3 for LFO Depth pot (Vactrol OPTO_LFO)
    PotTaper pot_taper = PotTaper::Linear;
};

struct CompiledNetlist {
    CircuitStatus status = CircuitStatus::Ok;
    std::string error_msg;

    int num_nodes = 0;   // count of non-ground nodes (indices 1..num_nodes; 0 is GND)
    int vcc_node = -1;   // node index of +VCC rail
    int in_node = -1;    // node index of IN jack
    int out_node = -1;   // node index of OUT jack

    std::vector<ParsedComponent> components;
};

// Parse SI-prefixed engineering values like "10k", "4.7u", "220n", "1M", "470", "4k7"
bool parseEngineeringValue(const std::string& s, double& out_val);

// Map a breadboard hole string (e.g. "A12", "F5", "VP4", "GN10", "IN", "OUT") to a strip ID (-1 if invalid)
int parseBreadboardHole(const std::string& hole);

// Compile a semicolon-delimited breadboard circuit DSL string into a compacted electrical netlist
CompiledNetlist compileBreadboardNetlist(const std::string& dsl);

} // namespace breadboard
