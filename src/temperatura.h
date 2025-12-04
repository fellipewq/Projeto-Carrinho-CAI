#include <Arduino.h>
#include <ArduinoJson.h>
#include <Adafruit_ADS1X15.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>




JsonDocument docTemp;
//! Temperatura
const int mqtt_portTemp = 8883;
const char *mqtt_idTemp = "saraiva";
const char *mqtt_SUBTemp = "mesa02/temp";
const char *mqtt_PUBTemp = "mesa02/temp";

//! Temperatura
Adafruit_ADS1115 ads;
WiFiClientSecure espClientTemp;
PubSubClient mqttTemp(espClientTemp);

//! Temperatura
void ConectaMQTTtemp();
void enviarTempMotores();

  void enviarTempMotores()
  {

  int leituraA = ads.readADC_SingleEnded(0);
  int leituraB = ads.readADC_SingleEnded(1);
  int leituraC = ads.readADC_SingleEnded(2);
  int leituraD = ads.readADC_SingleEnded(3);
  float tempA = leituraA * 0.01875;
  float tempB = leituraB * 0.01875;
  float tempC = leituraC * 0.01875;
  float tempD = leituraD * 0.01875;
  
  static unsigned long tempo_pubb = 0;
  unsigned long agoraa = millis();
  if (agoraa - tempo_pubb > 5000)
  {
    // Serial.printf("temperatura motor A: %.2f ℃ \n", tempA);
    // Serial.printf("temperatura motor B: %.2f ℃ \n", tempB);
    // Serial.printf("temperatura motor C: %.2f ℃ \n", tempC);
    // Serial.printf("temperatura motor D: %.2f ℃ \n", tempD);
    // apenas arredonda os valores antes de colocar no JSON
    docTemp["temperatura_motor_A"] = round(tempA * 100) / 100.0;
    docTemp["temperatura_motor_B"] = round(tempB * 100) / 100.0;
    docTemp["temperatura_motor_C"] = round(tempC * 100) / 100.0;
    docTemp["temperatura_motor_D"] = round(tempD * 100) / 100.0;

    char buffer[256];
    serializeJson(docTemp, buffer);
    mqttTemp.publish(mqtt_PUBTemp, buffer);
    tempo_pubb = agoraa;
  }
}