#include <iostream>
using namespace std;

/* riyas tasks*/

void taskShowStatus(){
    cout << "T4 Show system status: not implemented yet\n";
}

void taskSetTarget(){
    cout << "T2 Set target temperature: not implemented yet\n";
}

void taskSetMode (){
    cout << "T3 Set mode and deadband: not implemented yet\n";
}


/* Chloe's tasks*/
void taskRunSim (){
    cout << "T6 Run simulation: not implemented yet\n";
}

void taskDisturbance () {
    cout << "T8 Inject disturbance: not implemented yet\n";
}

void taskHistory (){
    cout << "T9 View history log: not implemented yet \n";
}

void taskSaveLog(){
    cout << "T10 Save log to file: not implemented yet\n";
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
    cout << "0. Exit\n";
    cout << "Choose an option: ";
}

int main(){
    bool running = true;
    while(running){
        showMenu();
        int choice;
        cin >> choice;
        if (cin.fail()){
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number from 0-7. \n";
            continue;
        }

        switch (choice){
            case 1: taskShowStatus(); break;
            case 2: taskSetTarget(); break;
            case 3: taskSetMode(); break;
            case 4: taskRunSim(); break;
            case 5: taskDisturbance(); break;
            case 6: taskHistory(); break;
            case 7: taskSaveLog(); break;
            case 0: running = false; break;
            default: cout << "Invalid input\n"; 
        }
    }

    return 0;
}
