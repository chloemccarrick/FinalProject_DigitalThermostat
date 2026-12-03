// hvac.h - HVAC state and run counters 
// Implemented in: sim_run.cpp, system_status.cpp, system_reset.cpp, history_log.cpp
#ifndef HVAC_H
#define HVAC_H

#include <string>

using namespace std;

enum class HVACState { 
    STANDBY, 
    HEATING, 
    COOLING 
};

class HVACSystem {
    private: 
        HVACState state = HVACState::STANDBY;
        int stepsHeating = 0;
        int stepsCooling = 0;
    
    public: 
        void setState(HVACState s);
        HVACState getState() const; 
        string stateToString() const;
        int getStepsHeating() const;
        int getStepsCooling() const; 
        void reset();

        static string toString(HVACState s);
};

#endif //HVAC_H