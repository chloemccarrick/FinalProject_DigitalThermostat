// controller.h - Thermostat control logic and history 
// Implemented in: main.cpp, target_temp.cpp, mode_deadband.cpp, system_status.cpp, system_reset.cpp, sim_run.cpp, history_log.cpp
#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <string>
#include <vector>
#include "hvac.h"
#include "sensor.h"

using namespace std;

enum class Mode {
    AUTO, 
    HEAT, 
    COOL, 
    OFF
};

struct LogEntry {
    int step; 
    double temperature; 
    double target;
    Mode mode;
    HVACState state;
};

class ThermostatController {
    private: 
        double targetTemp = kDefaultTarget;
        double deadband = kDefaultDeadband;
        Mode mode = Mode::AUTO; 
        Sensor *sensor; 
        HVACSystem *hvac;
        vector<LogEntry> history;
    public: 
        static constexpr double kMinTarget = 50.0;
        static constexpr double kMaxTarget = 90.0;
        static constexpr double kMinDeadband = 0.5; 
        static constexpr double kMaxDeadband = 5.0;
        static constexpr double kDefaultTarget = 70.0;
        static constexpr double kDefaultDeadband = 1.0;

        ThermostatController(Sensor *s, HVACSystem *h);

        bool setTarget(double t);
        bool setDeadband(double d); 
        void setMode(Mode m);
        double getTarget() const; 
        double getDeadband() const; 
        Mode getMode() const; 

        void step();
        HVACState evaluate(double temp) const;
        void printStatus() const; 
        const vector<LogEntry> &getHistory() const;
        void reset();

        static string modeToString(Mode m);

};


#endif //CONTROLLER_H 

