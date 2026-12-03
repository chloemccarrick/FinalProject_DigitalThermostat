// sensor.h - Simulated room temperature sensor
// Implemented in: sim_run.cpp, ambient_temp.cpp, disturbance.cpp, system_reset.cpp

#ifndef SENSOR_H
#define SENSOR_H

#include <random>
#include "hvac.h"

using namespace std; 

class Sensor {
    private:
    double currentTemp = kStartTemp;
    mt19937 rng{kSeed}; 

    void clampToLimits();

    public: 
    static constexpr double kMinTemp = 40.0;
    static constexpr double kMaxTemp = 100.0;
    static constexpr double kStartTemp = 68.0;
    static constexpr double kMaxDisturbance = 20.0;
    static constexpr unsigned kSeed = 2140;

    void update(HVACState state);
    double readTemperature() const; 
    bool setTemperature(double t);
    bool applyDisturbance(double dt);
    void reset();
};

#endif //SENSOR_H