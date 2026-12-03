#ifndef SENSOR_H
#define SENSOR_H

const double MIN_TEMP_F = 32.0;
const double MAX_TEMP_F = 110.0;

class Sensor{
    private:
    double currentTemp;

    public:
    Sensor(double startTemp);
    double readTemperature();
    bool setTemperature(double newTemp);
    void applyDisturbance(double change);
};

#endif