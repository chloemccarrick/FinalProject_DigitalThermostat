//logger.cpp - Logger class code: writes the history log to a CSV file(Owner: Chloe)

#include <fstream>
#include <iomanip>
#include "logger.h"

using namespace std;

Logger::Logger(const string& file){
    filename=file;
}

string Logger::getFilename() const{
    return filename;
}

bool Logger::writeCsv(const vector<LogEntry>& history) const{
    ofstream out(filename);
    if(!out){
        return false;
    }

    out << "minute,temperature_F,target_F,mode,hvac_state\n";
    out << fixed << setprecision(2);

    for (size_t i = 0; i < history.size(); i++){
        const LogEntry& e = history[i];
        out << e.step << "," << e.temperature << "," << e.target << "," << ThermostatController::modeToString(e.mode) << "," << HVACSystem::toString(e.state) << "\n";
    }
    return true;
}

