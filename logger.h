// logger.h - CSV output of the history log 
// Implemented in: log_save.cpp
#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <vector> 
#include "controller.h"

using namespace std;

class Logger {
    private: 
        string filename; 
    public: 
        explicit Logger(const string &file = "thermostat_log.csv" );

        bool writeCsv(const vector<LogEntry> &history) const;
        string getFilename() const; 
};
#endif //LOGGER_H