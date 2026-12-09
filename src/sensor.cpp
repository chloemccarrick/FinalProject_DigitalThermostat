// sensor.cpp - Sensor class code (owner: Chloe)
#include "sensor.h"

Sensor::Sensor(double startTemp){
    currentTemp = startTemp;
}

double Sensor::readTemperature(){
    return currentTemp;
}

bool Sensor::setTemperature(double newTemp){
    if(newTemp < MIN_TEMP_F || newTemp > MAX_TEMP_F){
        return false;
    }
    currentTemp= newTemp;
    return true;
}

void Sensor::applyDisturbance(double change){
    currentTemp = currentTemp + change;
    if(currentTemp > MAX_TEMP_F){
        currentTemp = MAX_TEMP_F;
    }
    if(currentTemp < MIN_TEMP_F){
        currentTemp = MIN_TEMP_F;
    }
}

void Sensor::update(HVACState state){
    if(state == HVACState::HEATING){
        currentTemp = currentTemp + HEAT_RATE_F;
    }else if(state == HVACState:: COOLING){
        currentTemp = currentTemp - COOL_RATE_F;
    }else {
        currentTemp = currentTemp - HEAT_LOSS_F;
    }

    if( currentTemp > MAX_TEMP_F){
        currentTemp = MAX_TEMP_F;
    }
    if(currentTemp < MIN_TEMP_F){
        currentTemp = MIN_TEMP_F;
    }
}

void Sensor::reset(){
    currentTemp = DEFAULT_TEMP_F;
}