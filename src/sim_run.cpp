// sim_run.cpp - T6 Run simulation: control decision, HVAC state, one time step
#include "controller.h"


// Stores pointers to the shared sensor and HVAC so the controller works on the same objects as main
ThermostatController::ThermostatController(Sensor *s, HVACSystem *h)
    : sensor(s), hvac(h) {}

// Counts each step spent heating or cooling
void HVACSystem::setState(HVACState s) {
    state = s;
    if (s == HVACState::HEATING) {
        stepsHeating++;
    } else if (s == HVACState::COOLING) {
        stepsCooling++;
    }
}

// Decides what the HVAC should do at this temperature.
// Turns on once the room drifts past target +/- deadband, and keeps running
// until the room reaches the target, so it doesn't flick on and off every step.
HVACState ThermostatController::evaluate(double temp) const {
    HVACState current = hvac->getState();
    bool heatAllowed = (mode == Mode::AUTO || mode == Mode::HEAT);
    bool coolAllowed = (mode == Mode::AUTO || mode == Mode::COOL);

    if (heatAllowed) {
        if (temp < targetTemp - deadband) {
            return HVACState::HEATING;
        }
        if (current == HVACState::HEATING && temp < targetTemp) {
            return HVACState::HEATING;
        }
    }
    if (coolAllowed) {
        if (temp > targetTemp + deadband) {
            return HVACState::COOLING;
        }
        if (current == HVACState::COOLING && temp > targetTemp) {
            return HVACState::COOLING;
        }
    }
    return HVACState::STANDBY; // OFF mode, or inside the deadband
}

// One simulated minute: decide, run the HVAC, update the room, log it
void ThermostatController::step() {
    HVACState next = evaluate(sensor->readTemperature());
    hvac->setState(next);
    sensor->update(next);

    LogEntry e;
    e.step = static_cast<int>(history.size()) + 1;
    e.temperature = sensor->readTemperature();
    e.target = targetTemp;
    e.mode = mode;
    e.state = next;
    history.push_back(e);
}
