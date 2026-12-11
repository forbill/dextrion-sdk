#include "dextrion/services/physical_button_gate.hpp"
#include <cassert>

int main() {
    using dextrion::PhysicalButtonGate;
    using dextrion::PhysicalButtonGateState;

    PhysicalButtonGate gate;
    gate.begin(100, false, 30000, 60);
    assert(gate.state() == PhysicalButtonGateState::WaitingForPress);
    assert(gate.remaining_seconds(100) == 30);
    assert(gate.update(1000, true) == PhysicalButtonGateState::WaitingForPress);
    assert(gate.update(1050, true) == PhysicalButtonGateState::WaitingForPress);
    assert(gate.update(1060, true) == PhysicalButtonGateState::Confirmed);

    // A button already held when the gate opens must be released and pressed again.
    gate.begin(0, true, 30000, 60);
    assert(gate.update(100, true) == PhysicalButtonGateState::WaitingForRelease);
    assert(gate.update(120, false) == PhysicalButtonGateState::WaitingForPress);
    assert(gate.update(200, true) == PhysicalButtonGateState::WaitingForPress);
    assert(gate.update(220, false) == PhysicalButtonGateState::WaitingForPress);
    assert(gate.update(300, true) == PhysicalButtonGateState::WaitingForPress);
    assert(gate.update(360, true) == PhysicalButtonGateState::Confirmed);

    gate.begin(0, false, 30000, 60);
    assert(gate.update(29999, false) == PhysicalButtonGateState::WaitingForPress);
    assert(gate.update(30000, false) == PhysicalButtonGateState::TimedOut);
    assert(gate.remaining_seconds(30000) == 0);
    return 0;
}