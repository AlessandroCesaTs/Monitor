#include <Arduino.h>

const int delayTime = 5000;
const int temperatureSensorPin = A0;
const int lightSensorPin = A1;

const float voltageAt0 = 0.5;
const float conversionRate = 0.01; //V/C
 

float computeTemperature(int sensorVal){
    float voltage =  (sensorVal / 1024.0) * 5.0;
    float temperature = (voltage - voltageAt0) / conversionRate;
    return temperature;

}

 void setup(){
    Serial.begin(9600);
 }

void loop(){
    int temperatureSensorValue = analogRead(temperatureSensorPin);
    int lightSensorValue = analogRead(lightSensorPin);
    
    float temperature = computeTemperature(temperatureSensorValue);

    Serial.println("Temperature: ");
    Serial.println(temperature);
    Serial.println("Light: ");
    Serial.println(lightSensorValue);
    Serial.println("");
    
    delay(delayTime);
}
