// sensor class scenario tests 
// each of these will print PASS or FAIL 


#include <iostream>
#include"../src/sensor.h"
using namespace std;

int passed =0 ;
int failed = 0;

void check(bool condition, string testName){
    if(condition){
        cout << "PASS: " << testName << "\n";
        passed++;
    }else{
        cout<< "FAIL: " << testName << "\n";
        failed++;
    }
}

int main(){
    Sensor s(70.0);
    check(s.readTemperature() == 70.0, "starts at 70F");
    check(s.setTemperature(65.0) == true, "accepts 65F");
    check(s.readTemperature() == 65.0, "reads back 65 F");


    s.setTemperature(70.0);
    check(s.setTemperature(200.0) == false, "rejects 200 F");
    check(s.readTemperature() == 70.0, "temp unchanged after rejected vlaue");


    check(s.setTemperature(MIN_TEMP_F) == true, "accepts miinimum 32 F");
    check(s.setTemperature(MAX_TEMP_F)== true, "accepts maximum 110 F");

    s.setTemperature(70.0);
    s.applyDisturbance(8.0);
    check(s.readTemperature() == 78.0, "heatwave +8 F gives 78 F");
    s.setTemperature(105.0);
    s.applyDisturbance(10.0);
    check(s.readTemperature() == MAX_TEMP_F, "disturbance clamps at 110 F");

    s.setTemperature(70.0);
    s.update(HVACState:: HEATING);
    check(s.readTemperature() == 70.5, "heating raises temp by 0.5 F");
    s.setTemperature(70.0);
    s.update(HVACState:: COOLING);
    check(s.readTemperature() == 69.25, "cooling lowered temp by 0.5 F");
    s.setTemperature(70.0);
    s.update(HVACState:: STANDBY);
    check(s.readTemperature() == 69.75, "standby lowered the temp by 0.25");
    cout << "\n" << passed << " passed, " << failed << " failed\n";
    return 0; 

}