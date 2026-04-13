#include <Arduino.h>
#include "co2.h"
#include <MHZ19.h>

#define MHZ_RX 16
#define MHZ_TX 17

HardwareSerial mhzSerial(2); 
MHZ19 myMHZ19(&mhzSerial); 

void setupCO2() {
    mhzSerial.begin(9600, SERIAL_8N1, MHZ_RX, MHZ_TX);
    myMHZ19.setAutoCalibration(false);
}
int readCO2() {
    return myMHZ19.getCO2();
}