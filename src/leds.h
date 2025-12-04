#include <Arduino.h>
#include <Adafruit_MCP23X17.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>

//! Leds
#define PISCA_DIR 10
#define FAROL_DIR 11
#define FAROL_ESQ 12
#define PISCA_ESQ 13
#define LANT_ESQ 14
#define LANT_DIR 15

//! Leds
bool piscaEsq = 0, piscaDir = 0, estadoPisca = 0;
unsigned long tPisca = 0;
const long intervaloPisca = 500;

JsonDocument docLed;

//! Leds
const int mqtt_portLed = 8883;
const char *mqtt_idLed = "mariane";
const char *mqtt_SUBLed = "mesa02/led";
const char *mqtt_PUBLed = "mesa02/led";

//! Leds
Adafruit_MCP23X17 mcp;
WiFiClientSecure espClientLed;
PubSubClient mqttLed(espClientLed);

//! Leds
void publicaEstadoAWS(), ConectaMQTT(), aplicarPisca();
void setLuz(const String &cmd, bool estado, bool alternar = false);
void ConectaMQTTLed();
void analisarLeds();

void analisarLeds()
{
  if (Serial.available())
  {
    switch (toupper(Serial.read()))
    {
    case 'A':
      setLuz("PISCA_DIR", 1, 1);
      break;
    case 'B':
      setLuz("FAROL_DIR", 1, 1);
      break;
    case 'C':
      setLuz("FAROL_ESQ", 1, 1);
      break;
    case 'D':
      setLuz("PISCA_ESQ", 1, 1);
      break;
    case 'E':
      setLuz("LANT_ESQ", 1, 1);
      break;
    case 'F':
      setLuz("LANT_DIR", 1, 1);
      break;
    case 'H':
      setLuz("PISCA_ALERTA", 1, 1);
      break;
    }

  }
  aplicarPisca();
}

void ConectaMQTTLed()
{
  while (!mqttLed.connected())
  {
    Serial.println("Conectando ao AWS IoT Core topico Led ...");
    if (mqttLed.connect(mqtt_idLed))
    {
      Serial.println("conectado topico Led.");
      mqttLed.subscribe(mqtt_SUBLed);
      Serial.print("conectado");
    }
    else
    {
      Serial.printf("Falhou (%d). Tentando novamente em 5s \n\r", mqttLed.state());
      delay(5000);
    }
  }
}

// === LÓGICA DAS LUZES ===
void setLuz(const String &cmd, bool estado, bool alternar)
{
  uint8_t pino = 0;
  if (cmd == "FAROL_DIR")
    pino = FAROL_DIR;
  else if (cmd == "FAROL_ESQ")
    pino = FAROL_ESQ;
  else if (cmd == "LANT_DIR")
    pino = LANT_DIR;
  else if (cmd == "LANT_ESQ")
    pino = LANT_ESQ;

  if (pino)
    mcp.digitalWrite(pino, alternar ? !mcp.digitalRead(pino) : estado);

  bool alerta = (cmd == "PISCA_ALERTA");
  if (alerta || cmd == "PISCA_DIR" || cmd == "PISCA_ESQ")
  {
    bool anterior = piscaEsq || piscaDir;
    if (alerta)
      piscaEsq = piscaDir = alternar ? !anterior : estado;
    else if (cmd == "PISCA_DIR")
    {
      piscaDir = alternar ? !piscaDir : estado;
      piscaEsq = 0;
    }
    else if (cmd == "PISCA_ESQ")
    {
      piscaEsq = alternar ? !piscaEsq : estado;
      piscaDir = 0;
    }

    if (piscaEsq || piscaDir)
    {
      tPisca = millis();
      estadoPisca = 1;
    }
    else
    {
      tPisca = 0;
      estadoPisca = 0;
      mcp.digitalWrite(PISCA_ESQ, 0);
      mcp.digitalWrite(PISCA_DIR, 0);
    }
  }
  publicaEstadoAWS();
}

void aplicarPisca()
{
  if (piscaEsq || piscaDir)
  {
    if (millis() - tPisca >= intervaloPisca)
    {
      tPisca = millis();
      estadoPisca = !estadoPisca;
    }
  }
  else
    estadoPisca = 0;

  mcp.digitalWrite(PISCA_ESQ, piscaEsq ? estadoPisca : 0);
  mcp.digitalWrite(PISCA_DIR, piscaDir ? estadoPisca : 0);
}
void desaplicaPisca()
{
  
}
void publicaEstadoAWS()
{
  docLed["pisca_esq"] = piscaEsq;
  docLed["pisca_dir"] = piscaDir;
  docLed["farol_esq"] = mcp.digitalRead(FAROL_ESQ);
  docLed["farol_dir"] = mcp.digitalRead(FAROL_DIR);
  docLed["lanterna_esq"] = mcp.digitalRead(LANT_ESQ);
  docLed["lanterna_dir"] = mcp.digitalRead(LANT_DIR);
  docLed["pisca_alerta"] = piscaEsq && piscaDir;

  String json;
  serializeJson(docLed, json);
  mqttLed.publish(mqtt_PUBLed, json.c_str());
}