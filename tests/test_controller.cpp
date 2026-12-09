// test_controller.cpp - Unit tests for ThermostatController and HVACSystem (owner: Chloe)
// Covers normal, boundary and invalid cases for the control rule, modes and limits.
// Run from the tests folder (see README for the full compile command).

#include <iostream>
#include <string>
#include "../src/controller.h"
using namespace std;

int passed= 0;
int failed = 0;

// Prints PASS or FAIL for one test and keeps count.
void check(bool condition, string testName) {
    if (condition) {
        cout << "PASS: " << testName << "\n";
        passed++;
    } else {
        cout << "FAIL: " << testName << "\n";
        failed++;
    }
}

int main() {
    Sensor sensor(70.0);
    HVACSystem hvac;
    ThermostatController controller(&sensor, &hvac);

    // Target limits: boundary and invalid cases
    check(controller.getTarget() == 70.0, "default target is 70 F");
    check(controller.setTarget(50.0) == true, "accepts minimum target 50 F");
    check(controller.setTarget(90.0) == true, "accepts maximum target 90 F");
    check(controller.setTarget(120.0) == false, "rejects target 120 F");
    check(controller.getTarget() == 90.0, "target unchanged after rejected value");
    check(controller.setDeadband(0.1) == false, "rejects deadband 0.1 F");

    // Deadband rule in AUTO (target 70, deadband 1)
    controller.reset();
    check(controller.evaluate(65.0) == HVACState::HEATING, "heats below 69 F");
    check(controller.evaluate(76.0) == HVACState::COOLING, "cools above 71 F (AUTO cooling bug)");
    check(controller.evaluate(69.5) == HVACState::STANDBY, "standby inside the band");

    // Hysteresis: once heating, keep going until the target
    hvac.setState(HVACState::HEATING);
    check(controller.evaluate(69.5) == HVACState::HEATING, "keeps heating inside band");
    check(controller.evaluate(70.0) == HVACState::STANDBY, "stops heating at target");

    // Modes
    controller.reset();
    controller.setMode(Mode::OFF);
    check(controller.evaluate(50.0) == HVACState::STANDBY, "OFF never heats");
    controller.setMode(Mode::HEAT);
    check(controller.evaluate(80.0) == HVACState::STANDBY, "HEAT mode never cools");

    // One simulation step: decide, update sensor, log, count
    controller.reset();
    sensor.setTemperature(65.0);
    controller.step();
    check(sensor.readTemperature() == 65.5, "step heats room by 0.5 F");
    check(controller.getHistory().size() == 1, "step adds one history entry");
    check(hvac.getStepsHeating() == 1, "step counts one heating minute");

    // Reset clears history
    controller.reset();
    check(controller.getHistory().empty(), "reset clears history");

    cout << "\n" << passed << " passed, " << failed << " failed\n";
    return 0;
}
