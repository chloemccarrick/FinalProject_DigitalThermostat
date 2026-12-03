// menu.h - Menu and validated input (owner: Riya Virajpet)
// Implemented in: main.cpp
#ifndef MENU_H
#define MENU_H

#include <string>

using namespace std;

void showMenu();
int readMenuChoice();

//Each reads a whole line, incorrect input types not accepted
// False after 3 bad tries 
bool readInt(const string &prompt, int low, int hi, int &out);
bool readDouble(const string &prompt, double low, double high, double &out);
bool readYesNo(const string &prompt, bool &out);

#endif //MENU_H