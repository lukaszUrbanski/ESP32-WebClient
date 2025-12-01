
#include "main.h"

void setup() {
  Serial.begin(115200); 
  DHTInit(); 
  WebInit(); 
 

}

void loop() {

  WebUpdateTemp(getTempInC()); 

  
}
