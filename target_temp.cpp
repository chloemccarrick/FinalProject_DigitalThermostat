//Set Target Temperature
// User enters a target; input validated (e.g. 50–90 °F)
// target_temp.cpp - T2 Set target temperature (owner: Riya Virajpet)
#include "menu.h"
#include "tasks.h"
#include <iomanip>
#include <iostream>

using namespace std;

// T2 Riya
bool ThermostatController::setTarget(double t) {
    if ( t <= kMinTarget || t >= kMaxTarget) {
        return false;
    } else {
        targetTemp = t; 
        return true;
    }
}

// T2 Riya
double ThermostatController::getTarget() const { 
    return targetTemp; 
}

// T2 Riya
void taskSetTarget(ThermostatController &ctrl) {
    double t; 
    if(!readDouble("Target temperature (50-90 F): ", ThermostatController::kMinTarget, ThermostatController::kMaxTarget, t)) {
        return; 
    } else {
        ctrl.setTarget(t);
        cout << fixed << setprecision(1) << "Target set to: " << t << " F" << endl;
    }
}
