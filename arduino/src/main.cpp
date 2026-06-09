#include <Arduino.h>


 const int temperatureSensorPin = A0;
 const int lightSensorPin = A1;

const float voltageAt0 = 0.5;
const float conversionRate = 0.0116; //V/C
 

float computeTemperature(int sensorVal){
    float voltage =  (sensorVal / 1024.0) * 5.0;
    float temperature = (voltage - voltageAt0) / conversionRate;
    return temperature;

}

 void setup(){
    Serial.begin(9600);
 }

void loop(){
    int temperatureSensorVal = analogRead(temperatureSensorPin);
    
    float temperature = computeTemperature(temperatureSensorVal);

    Serial.println(temperature);

}
