#include <Arduino.h>
#include <ArduinoHttpClient.h>
#include <WiFiS3.h>
#include "RTC.h"
#include "arduino_secrets.h"

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;
int status = WL_IDLE_STATUS;

char serverAddress[] = "192.168.178.204";
int port = 8000;

WiFiClient wifi;
HttpClient client = HttpClient(wifi, serverAddress, port);

const int delayTime = 5000;
const int temperatureSensorPin = A0;
const int lightSensorPin = A1;
const int greenPin = 13;
const int redPin = 12;
int pinToTurnOn;

const float voltageAt0 = 0.5;
const float conversionRate = 0.01; //V/C
 

float computeTemperature(int sensorVal){
    float voltage =  (sensorVal / 1024.0) * 5.0;
    float temperature = (voltage - voltageAt0) / conversionRate;
    return temperature;

}

 void setup(){
    Serial.begin(9600);
    
    RTC.begin();

    Serial.println("Trying to connect to WiFi");

    if (WiFi.status() == WL_NO_MODULE) {
        Serial.println("Communication with WiFi module failed");
        while (true);
    }

    String fv = WiFi.firmwareVersion();
    if (fv < WIFI_FIRMWARE_LATEST_VERSION) {
        Serial.println("Please upgrade the firmware");
    }

    while (status != WL_CONNECTED){
        Serial.println("Attempting to connect to WPA SSID: ");
        Serial.println(ssid);

        status = WiFi.begin(ssid, pass);

        delay(10000);
    }

    Serial.print("Connected to the newtwork");
    IPAddress ip = WiFi.localIP();
    Serial.print("IP Address: ");
    Serial.println(ip);
    pinMode(greenPin, OUTPUT);
    pinMode(redPin, OUTPUT);


 }

void loop(){
    int temperatureSensorValue = analogRead(temperatureSensorPin);
    int lightSensorValue = analogRead(lightSensorPin);
    
    float temperature = computeTemperature(temperatureSensorValue);
    
    RTCtime currentTime;
    RTC.getTime(CurrentTime);

    int unixTime = currentTime.getUnixTime();

    String contentType = "application/json";
    String postData = "{\"sensor_id\": \"1\", \"reading\":" + String(temperature) + "\"timestamp\":" + String(timestamp) + "}";
    client.post("/", contentType, postData);

    int statusCode = client.responseStatusCode();
    if (statusCode == 200){
        pinToTurnOn = greenPin;
    } else {
        pinToTurnOn = redPin;
    }
    digitalWrite(pinToTurnOn, HIGH);
    String response = client.responseBody();

    Serial.print("Status code: ");
    Serial.println(statusCode);
    Serial.print("Response: ");
    Serial.println(response);

    delay(delayTime);
    digitalWrite(pinToTurnOn, LOW);
}
