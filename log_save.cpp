//Save log to file
//Writes history to thermostat_log.csv
// log_save.cpp - T10 Save log to file (owner: Chloe McCarrick)
#include <fstream>
#include <iomanip>
#include <iostream>
#include "tasks.h"

using namespace std;

// T10 Chloe
Logger::Logger(const string &file) : filename(file) {}

// T10 Chloe: overwrites the file each time
bool Logger::writeCsv(const vector<LogEntry> &history) const {
    ofstream out(filename);
    if (!out)
        return false;
    
    out << "step, temperature_F, target_F, mode, hvac_state \n" << fixed << setprecision(2);
    for(const LogEntry &e : history) {
        out << e.step << e.temperature << ',' << e.target << ',' << ThermostatController::modeToString(e.mode) << ',' << HVACSystem::toString(e.state) << '\n';
    } 
    return static_cast<bool>(out);
}
 
// T10 Chloe
string Logger::getFilename() const { 
    return filename; 
}

// T10 Chloe
void taskSaveLog(const ThermostatController &ctrl, const Logger &log) { 
    const vector<LogEntry> &h = ctrl.getHistory();
    if (h.empty()) {
        cout << "No history to save. Run the simulation first (option 4). \n";
        return;
    }
    if(log.writeCsv(h)) 
        cout << "Saved " << h.size() << " entries to " << log.getFilename() << "\n";
    else 
        cout << "Error: could not write" << log.getFilename() << "\n";
    
}