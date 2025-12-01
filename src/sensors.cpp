#include <stdint.h> 

#include "sensors.h"

float tempInC;
uint32_t lastTempRead; 

 DHT dht(DHTPIN, DHT11);

void DHTInit(){
    dht.begin(); 
    tempInC = dht.readTemperature(); 
    lastTempRead = millis(); 
}

float getTempInC(){
    
    if(millis() - lastTempRead >= TEMP_READ_PERIOD_MS){
        lastTempRead = millis(); 
        tempInC = dht.readTemperature();
        Serial.print("Teperature : "); 
        Serial.println(tempInC);  
    }
    return tempInC; 
}