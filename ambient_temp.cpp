//Set ambient start temperature
//User sets starting room temperature; validated against sensor limits
// ambient_temp.cpp - T7 Set ambient start temperature (owner: Chloe McCarrick)
#include <iomanip>
#include <iostream>
#include "menu.h"
#include "tasks.h"

using namespace std;

// T7 Chloe
bool Sensor::setTemperature(double t) { 
   if (t <= kMinTemp || t >= kMaxTemp) {
        return false;
   } else {
     currentTemp = t;
     return true;
   }
   
}

// T7 Chloe
void taskSetAmbient(Sensor &s) { 
    double t;
    if (!readDouble("Ambient temperature (40-100 F): ", Sensor::kMinTemp, Sensor::kMaxTemp, t))
        return;
    s.setTemperature(t);
    cout << fixed << setprecision(1) << "Room temperature set to " << t << "F\n";
}
