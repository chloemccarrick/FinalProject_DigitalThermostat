//logger.h - Logger class: saves the simulation history to a csv file(owner: Chloe)
#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <vector>
#include "controller.h" 

using namespace std;

const string DEFAULT_LOG_FILE = "thermostat_log.csv";


class Logger {
private:
    std::string filename; 
public:
    Logger(const std::string& file);
    bool writeCsv(const std::vector<LogEntry>& history) const;
    std::string getFilename() const;
};

#endif