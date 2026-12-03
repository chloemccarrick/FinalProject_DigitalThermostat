// tasks.h - One function per menu task; T1 is main.cpp, T2-T10 each have their own .cpp file
#ifndef TASKS_H
#define TASKS_H

#include "controller.h"
#include "sensor.h"
//#include "logger.h"

void taskSetTarget(ThermostatController &cntrl);
void taskSetMode(ThermostatController &cntrl);
void taskShowStatus(const ThermostatController &cntrl);
void taskReset(ThermostatController &cntrl);
void taskRunSimulation(ThermostatController &cntrl, const Sensor &s);
void taskSetAmbient(Sensor &s);
void taskDisturbance(Sensor &s);
void taskShowHistory(const ThermostatController &cntrl);
//void taskSaveLog(const ThermostatController &cntrl, const Logger &log);

void printHistoryHeader();
void printHistoryRow(const LogEntry &e);

#endif //TASKS_H