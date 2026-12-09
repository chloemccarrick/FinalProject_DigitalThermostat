//Menu & main loop
//Menu displays, each option calls one task function, 0 exits cleanly


// main.cpp - Digital Thermostat Simulation, EECE 2140 final project
// Team: Chloe McCarrick & Riya Virajpet. 
//Creates the sensor, HVAC system, controller and logger, then runs the menu loop
//Each menu option calls exactly one task function. (Menu, T6, T8, T10: Chloe. Input Helpers: Riya)
#include <iostream>
#include "controller.h"
#include "hvac.h"
#include "logger.h"
#include "menu.h"
#include "sensor.h"
#include "tasks.h"
#include <iomanip>

using namespace std;

const int MAX_STEPS = 100; // longest the sim can go for 
const int MINUTES_PER_STEP = 1; // each step represents one minute


/* Chloe's tasks*/
void taskRunSim (ThermostatController& controller, Sensor& sensor, HVACSystem& hvac){
    double startTemp; 
    cout << "Starting room temperature in F (" << MIN_TEMP_F << "-" << MAX_TEMP_F << "): ";
    cin >> startTemp;
    if(cin.fail() || !sensor.setTemperature(startTemp)){
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid temperature. \n";
        return;
    }

    int steps;
    cout << "Number of steps (1-" << MAX_STEPS << "): ";
    cin >> steps;
    if(cin.fail() || steps<1 || steps > MAX_STEPS ){
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid number of steps.\n";
        return;
    }
    cout << fixed << setprecision(2);   // always show 2 decimals, e.g. 69.75
    cout << "Minute Temp (F) State\n";
    for(int i=1; i <= steps; i++){
        controller.step();
        cout << i*MINUTES_PER_STEP << "      " << sensor.readTemperature() << "     " << hvac.stateToString() << "\n";
    }
}

void taskDisturbance (Sensor& sensor) {
    double change;
    cout << "Enter temperature change in F ( e.g. 8 for a heat wave, or -10 for an open window): ";
    cin >> change;
    if (cin.fail()){
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number.\n";
        return;
    }
    sensor.applyDisturbance(change);
    cout << "Disturbance applied. Room is now " << sensor.readTemperature() << "F\n";
}

void taskSaveLog(const ThermostatController& controller, const Logger& logger){
    const vector<LogEntry>& history = controller.getHistory();
    if(history.empty()){
        cout << "No history to save. Run the simulation first (option 4).\n";
        return;
    }
    if(logger.writeCsv(history)){
        cout << "Saved " << history.size() << " minute to " << logger.getFilename() << "\n";
    }else{
        cout << "Error: could not write " << logger.getFilename() << "\n";
    }
    
}


void showMenu(){
    cout << "\n===== Digital Thermostat =====\n";
    cout << "1. Show system status\n";
    cout << "2. Set Target temperature\n";
    cout << "3. Set mode and deadband\n";
    cout << "4. Run simulation\n";
    cout << "5. Inject disturbance\n";
    cout << "6. View history log\n";
    cout << "7. Save log to file\n";
    cout << "8. Reset system\n";
    cout << "0. Exit\n";
    cout << "Choose an option: ";
}

int main(){
    Sensor sensor(DEFAULT_TEMP_F);
    HVACSystem hvac; 
    ThermostatController controller(&sensor, &hvac);
    Logger logger(DEFAULT_LOG_FILE);
    bool running = true;
    while (running)
    {
        showMenu();
        int choice;
        cin >> choice;
        if (cin.eof()) {          // input ended (Ctrl+D or end of a test file)
            cout << "\nInput ended. Goodbye.\n";
            break;
        }
        if (cin.fail()){
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number from 0-8. \n";
            continue;
        }
        cin.ignore(1000, '\n'); // drop the Enter so line-based readers start clean

        switch (choice){
            case 1: taskShowStatus(controller); break;
            case 2: taskSetTarget(controller); break;
            case 3: taskSetMode(controller); break;
            case 4: taskRunSim(controller, sensor, hvac); break;
            case 5: taskDisturbance(sensor); break;
            case 6: taskShowHistory(controller); break;
            case 7: taskSaveLog(controller, logger); break;
            case 8: taskReset(controller); break;
            case 0: running = false; break;
            default: cout << "Invalid input\n"; 
        }
    }

    return 0;
}
