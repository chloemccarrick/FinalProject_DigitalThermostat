// sensor.h - Sensor class: room temperature, 
//limits and drift model (owner: Chloe)

#ifndef SENSOR_H
#define SENSOR_H
#include "hvac.h"

const double MIN_TEMP_F = 32.0;
const double MAX_TEMP_F = 110.0;
const double HEAT_RATE_F = 0.5;
const double COOL_RATE_F = 0.75;
const double HEAT_LOSS_F = 0.25;
const double DEFAULT_TEMP_F = 70.0;

class Sensor{
    private:
    double currentTemp;

    public:
    Sensor(double startTemp);
    double readTemperature();
    bool setTemperature(double newTemp);
    void applyDisturbance(double change);
    void update(HVACState state);
    void reset();
};

#endif