//Reset System
//All values return to defaults; history cleared
// system_reset.cpp - T5 Reset system (owner: Riya Virajpet)
#include <iostream>
#include "menu.h"
#include "tasks.h"

using namespace std;

// T5 Riya
void HVACSystem::reset() {
    state = HVACState::STANDBY;
    stepsHeating = 0; 
    stepsCooling = 0;
}

// T5 Chloe: reseeding makes a fresh run repeat the same numbers
void Sensor::reset() {
    currentTemp = kStartTemp;
    rng.seed(kSeed);
}

// T5 Riya: one call resets every part, so none can be forgotten
void ThermostatController::reset() {
    targetTemp = kDefaultTarget;
    deadband = kDefaultDeadband; 
    mode = Mode::AUTO; 
    history.clear();
    hvac -> reset(); 
    sensor -> reset();
}

// T5 Riya: asks first
void taskReset(ThermostatController &ctrl) { 
   bool yes; 
   if(!readYesNo("Reset all settings and clear history? (y/n): ", yes)) {
    return;
   }
   if (!yes) {
    cout << "Reset cancelled" << endl; 
    return;
   } else {
    ctrl.reset();
    cout << "System reset to defaults" << endl;
   }
}
