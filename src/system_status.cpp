//Show system status
//Prints current temp, target, mode and STANDBY / HEATING / COOLING
#include <iomanip>
#include <iostream>
#include "tasks.h"

using namespace std;

// T4 Riya
HVACState HVACSystem::getState() const {  
  return state; 
}

// T4 Riya
string HVACSystem::stateToString() const { 
    return toString(state); 
}

// T4 Riya
int HVACSystem::getStepsHeating() const { 
    return stepsHeating;
}

// T4 Riya
int HVACSystem::getStepsCooling() const {
    return stepsCooling; 
}

// T4 Riya
void ThermostatController::printStatus() const { 
   cout << fixed << setprecision(1)
         << "----- System status -----\n"
         << "Current temperature : " << sensor -> readTemperature() << " F\n"
         << "Target temperature  : " << targetTemp << " F\n"
         << "Deadband            : +/- " << deadband << " F\n"
         << "Mode                : " << modeToString(mode) << "\n"
         << "HVAC state          : " << hvac -> stateToString() << "\n"
         << "Steps heating/cooling: " << hvac -> getStepsHeating() << " / "
         << hvac -> getStepsCooling() << "\n"
         << "Steps simulated     : " << history.size() << "\n"
         << "-------------------------\n";
}

// T4 Riya
void taskShowStatus(const ThermostatController &ctrl) {
    ctrl.printStatus();
}
    
