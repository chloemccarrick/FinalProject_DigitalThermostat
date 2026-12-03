//Set mode and deadband
//User picks AUTO / HEAT / COOL / OFF and a deadband value
// mode_deadband.cpp - T3 Set mode and deadband (owner: Riya Virajpet)
#include <iomanip>
#include <iostream>
#include "menu.h"
#include "tasks.h"

using namespace std;

// T3 Riya
bool ThermostatController::setDeadband(double d) { 
   if (d <= kMinDeadband || d >= kMaxDeadband) {
        return false;
   } else {
    deadband = d; 
    return true;
   }
}

// T3 Riya: turning the system OFF stops the HVAC now, not at the next step
void ThermostatController::setMode(Mode m) { 
    mode = m;
    if (m == Mode::OFF) {
        hvac -> setState(HVACState::STANDBY);
    }
}

// T3 Riya
double ThermostatController::getDeadband() const { 
    return deadband; 
}

// T3 Riya
Mode ThermostatController::getMode() const { 
    return mode; 
}

// T3 Riya
string ThermostatController::modeToString(Mode m) { 
    switch(m) {
        case Mode::HEAT :
            return "HEAT";
        case Mode::COOL :
            return "COOL";
        case Mode::OFF : 
            return "OFF";
        default: 
            return "AUTO"; 
    }
}

// T3 Riya: nothing changes unless both inputs are valid
void taskSetMode(ThermostatController &ctrl) { 
    static const Mode kModes[] = {Mode::AUTO, Mode::HEAT, Mode::COOL, Mode::OFF};

    cout << "Modes: 1 = AUTO, 2 = HEAT, 3 = COOL, 4 = OFF\n";
    int m; 
    if (!readInt("Mode: ", 1, 4, m)) {
        return;
    }

    double d; 
    if(!readDouble("Deadband (0.5 - 5.0 F): ", ThermostatController::kMinDeadband, ThermostatController::kMaxDeadband, d)) {
        cout << "Mode and deadband unchanged. \n";
        return;
    }

    ctrl.setMode(kModes[m - 1]); 
    ctrl.setDeadband(d); 
    cout << fixed << setprecision(1) << "Mode set to " << ThermostatController::modeToString(kModes[m - 1]) << ", deadband +/- " << d << " F\n";
        
}
