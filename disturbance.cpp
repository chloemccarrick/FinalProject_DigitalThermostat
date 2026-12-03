//Inject disturbance
//Simulates a heat wave or cold snap by shifting the temperature
// disturbance.cpp - T8 Inject disturbance (owner: Chloe McCarrick)
#include <iomanip>
#include <iostream>
#include "menu.h"
#include "tasks.h"

using namespace std;

// T8 Chloe: 0 is refused because it would not change anything
bool Sensor::applyDisturbance(double dt) { 
    if( dt == 0.0 || (dt <= -kMaxDisturbance && dt >= kMaxDisturbance))
        return false;
    currentTemp += dt;
    clampToLimits();
    return true;
}

// T8 Chloe: positive = heat wave, negative = cold snap
void taskDisturbance(Sensor &s) { 
    double dt; 
    if (!readDouble("Disturbance in F (-20 to 20): ", -Sensor::kMaxDisturbance, Sensor::kMaxDisturbance, dt))
        return;
    double before = s.readTemperature();
    if (!s.applyDisturbance(dt)) {
        cout << "Disturbance refuse: value must not be 0.\n";
        return;
    }
    double after = s.readTemperature();
    cout << fixed << setprecision(1) << (dt >0 ? "Heat wave" : "Cold snap") << ": " << before << " F -> " << after << " F";
    if (after == Sensor::kMinTemp || after == Sensor::kMaxTemp)
        cout << " (limited by sensor range)";
        cout << "\n";  

}
