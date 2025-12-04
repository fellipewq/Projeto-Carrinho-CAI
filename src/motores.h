#include <Arduino.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#include <VL53L0X.h>
#include <NTPClient.h>
#include <ezTime.h>

JsonDocument docMovimento;

//! Motores
#define m0Dir 18
#define m0Esq 3
#define m1Dir 10
#define m1Esq 46
#define m2Dir 13
#define m2Esq 14
#define m3Dir 12
#define m3Esq 11
#define frequenciaPWM 20000
#define resolucaoPWM 8


//! Leds
#define PISCA_DIR 10
#define FAROL_DIR 11
#define FAROL_ESQ 12
#define PISCA_ESQ 13
#define LANT_ESQ 14
#define LANT_DIR 15

bool piscaAlertaAtivo = false;
bool piscaDirAtivo = false;
bool piscaEsqAtivo = false;


//! Motores
const uint8_t pinMotor[4][2] = {
    {m0Esq, m0Dir},
    {m1Esq, m1Dir},
    {m2Esq, m2Dir},
    {m3Esq, m3Dir}};

const uint8_t chMotor[4][2] = {
    {0, 1},
    {2, 3},
    {4, 5},
    {6, 7}};

//! Motores
const int mqtt_port = 8883;
const char *mqtt_id = "Esp32Fellipe";
const char *mqtt_SUB = "senai134/mesa02";
const char *mqtt_PUB = "senai134/mesa02";

//! Motores
WiFiClientSecure espClient;
PubSubClient mqtt(espClient);

//! Sensor de Distancia
Timezone tempo;
VL53L0X sensor;
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", -10800, 60000);

//! Motores3
Adafruit_MCP23X17 mcp;
uint8_t velocidade(uint8_t valor);
void parado();
void frente();
void traz();
void andandoDireita();
void andandoEsquerda();
void viraDireita();
void viraEsquerda();
void reDireita();
void reEsquerda();
void viraEsquerda();
void girandoDireita();
void girandoEsquerda();
void curvaDireita();
void enviarStatusMovimento(const char *movimento, int distancia);
void ConectaMQTT();
void Callback(char *topic, byte *payload, unsigned int length);
void atualizarPiscas();
void farolLigado();
void carroDesligado();
void desligarPiscas();
void dslgBCD();
void dslgACD();
void dlsgABC();
void dslgABD();
void desligarPiscaDireita();
void desligarPiscaEsquerda();

//! Direcao do carrinho
uint8_t velocidade(uint8_t valor)
{
  return valor != 0
             ? map(valor, 0, 100, 150, 255)
             : 0;
}
void enviarStatusMovimento(const char *movimento)
{
  static unsigned long tempo_pub = 0;
  unsigned long agora = millis();

  if (agora - tempo_pub > 1000)
  {

    docMovimento["movimento"] = movimento;

    String msg;
    serializeJson(docMovimento, msg);
    mqtt.publish(mqtt_PUB, msg.c_str());
    tempo_pub = agora;
  }
}
void parado()
{
  int distancia = sensor.readRangeContinuousMillimeters();
  enviarStatusMovimento("parado");

  ledcWrite(chMotor[0][1], velocidade(0));
  ledcWrite(chMotor[1][1], velocidade(0));
  ledcWrite(chMotor[2][1], velocidade(0));
  ledcWrite(chMotor[3][1], velocidade(0));
  
  ledcWrite(chMotor[0][0], velocidade(0));
  ledcWrite(chMotor[1][0], velocidade(0));
  ledcWrite(chMotor[2][0], velocidade(0));
  ledcWrite(chMotor[3][0], velocidade(0));
}
void frente()
{
  int distancia = sensor.readRangeContinuousMillimeters();
  enviarStatusMovimento("frente");

  ledcWrite(chMotor[0][1], velocidade(20));
  ledcWrite(chMotor[1][1], velocidade(20));
  ledcWrite(chMotor[2][1], velocidade(20));
  ledcWrite(chMotor[3][1], velocidade(20));
}
void traz()
{
  int distancia = sensor.readRangeContinuousMillimeters();
  enviarStatusMovimento("traz");

  ledcWrite(chMotor[0][0], velocidade(20));
  ledcWrite(chMotor[1][0], velocidade(20));
  ledcWrite(chMotor[2][0], velocidade(20));
  ledcWrite(chMotor[3][0], velocidade(20));
}
void andandoDireita()
{
  int distancia = sensor.readRangeContinuousMillimeters();
  enviarStatusMovimento("andando p/ direita");

  ledcWrite(chMotor[0][1], velocidade(20)); // esse motor vai para tras, por isso esta no parametro 0
  ledcWrite(chMotor[1][0], velocidade(20)); // esse motor vai para frente, por isso esta no parametro 1
  ledcWrite(chMotor[2][0], velocidade(20));
  ledcWrite(chMotor[3][1], velocidade(20));
}
void andandoEsquerda()
{
  int distancia = sensor.readRangeContinuousMillimeters();
  enviarStatusMovimento("andando p/ esquerda");

  ledcWrite(chMotor[0][0], velocidade(30)); // M0 para trás
  ledcWrite(chMotor[1][1], velocidade(30)); // M1 para frente
  ledcWrite(chMotor[2][1], velocidade(30)); // M2 para frente
  ledcWrite(chMotor[3][0], velocidade(30)); // M3 para trás
}
void viraDireita()
{
  int distancia = sensor.readRangeContinuousMillimeters();
  enviarStatusMovimento("virando p/ direita");

  ledcWrite(chMotor[1][0], velocidade(20));
  ledcWrite(chMotor[2][0], velocidade(20));
}
void viraEsquerda()
{
  int distancia = sensor.readRangeContinuousMillimeters();
  enviarStatusMovimento("virando p/ esquerda");

  ledcWrite(chMotor[1][0], velocidade(10));
  ledcWrite(chMotor[3][0], velocidade(10));
}
void reDireita()
{
  int distancia = sensor.readRangeContinuousMillimeters();
  enviarStatusMovimento("re p/ direita");

  ledcWrite(chMotor[0][0], velocidade(70));
  ledcWrite(chMotor[3][0], velocidade(70));
}
void reEsquerda()
{
  int distancia = sensor.readRangeContinuousMillimeters();
  enviarStatusMovimento("re p/ esquerda");

  ledcWrite(chMotor[1][0], velocidade(70));
  ledcWrite(chMotor[2][0], velocidade(70));
}
void girandoDireita()
{
  int distancia = sensor.readRangeContinuousMillimeters();
  enviarStatusMovimento("girando p/ direita");

  ledcWrite(chMotor[0][0], velocidade(30));
  ledcWrite(chMotor[1][1], velocidade(30));
  ledcWrite(chMotor[2][0], velocidade(30));
  ledcWrite(chMotor[3][1], velocidade(30));
}
void girandoEsquerda()
{
  int distancia = sensor.readRangeContinuousMillimeters();
  enviarStatusMovimento("girando p/ esquerda");

  ledcWrite(chMotor[0][1], velocidade(10));
  ledcWrite(chMotor[1][0], velocidade(10));
  ledcWrite(chMotor[2][1], velocidade(10));
  ledcWrite(chMotor[3][0], velocidade(10));
}
void curvaDireita()
{
  int distancia = sensor.readRangeContinuousMillimeters();
  enviarStatusMovimento("curva p/ direita");

  ledcWrite(chMotor[0][0], velocidade(30));
  ledcWrite(chMotor[1][0], velocidade(20));
  ledcWrite(chMotor[2][0], velocidade(30));
  ledcWrite(chMotor[3][0], velocidade(20));
}
void arcoLateral()
{
  int distancia = sensor.readRangeContinuousMillimeters();
  enviarStatusMovimento("arco lateral");

  ledcWrite(chMotor[0][0], velocidade(10));
  ledcWrite(chMotor[1][1], velocidade(10));
}
void atualizarPiscas()
{
  static unsigned long ultimoTempo = 0;
  static bool estadoPisca = LOW;

  if (millis() - ultimoTempo >= 500)
  {
    ultimoTempo = millis();
    estadoPisca = !estadoPisca;
  }

  // ------ Pisca ALERTA ------
  if (piscaAlertaAtivo)
  {
    mcp.digitalWrite(PISCA_DIR, estadoPisca);
    mcp.digitalWrite(PISCA_ESQ, estadoPisca);
  }
  else
  {
    // ------ Pisca DIREITA ------
    if (piscaDirAtivo)
      mcp.digitalWrite(PISCA_DIR, estadoPisca);
    else
      mcp.digitalWrite(PISCA_DIR, LOW);

    // ------ Pisca ESQUERDA ------
    if (piscaEsqAtivo)
      mcp.digitalWrite(PISCA_ESQ, estadoPisca);
    else
      mcp.digitalWrite(PISCA_ESQ, LOW);
  }
}
void desligarPiscas()
{
  // Desliga tudo
  piscaAlertaAtivo = false;
  piscaDirAtivo = false;
  piscaEsqAtivo = false;

  // Garante que os LEDs realmente apaguem
  mcp.digitalWrite(PISCA_DIR, LOW);
  mcp.digitalWrite(PISCA_ESQ, LOW);
}
void desligarPiscaDireita()
{
  piscaDirAtivo = false;       // Desativa o pisca
  mcp.digitalWrite(PISCA_DIR, LOW);  // Garante que o LED apague
}
void desligarPiscaEsquerda()
{
  piscaEsqAtivo = false;       // Desativa o pisca
  mcp.digitalWrite(PISCA_ESQ, LOW);  // Garante que o LED apague
}
void farolLigado()
{
  mcp.digitalWrite(11, HIGH);
  mcp.digitalWrite(12, HIGH);
}
void carroDesligado()
{
  mcp.digitalWrite(11, LOW);
  mcp.digitalWrite(12, LOW);
  mcp.digitalWrite(13, LOW);
  mcp.digitalWrite(14, LOW);
  mcp.digitalWrite(15, LOW);

}
void dslgBCD() // esse usa no btn A
{
  desligarPiscas();
  mcp.digitalWrite(14, LOW);
  mcp.digitalWrite(15, LOW);
}
void dslgACD() // esse usa no btn B
{
  farolLigado();
  mcp.digitalWrite(14, LOW);
  mcp.digitalWrite(15, LOW);
  desligarPiscaEsquerda();
  mcp.digitalWrite(11, LOW);
  mcp.digitalWrite(12, LOW);
}
void dlsgABC() // esse usa no bnt D
{
  farolLigado();
  mcp.digitalWrite(14, LOW);
  mcp.digitalWrite(15, LOW);
  desligarPiscaDireita();
  mcp.digitalWrite(11, LOW);
  mcp.digitalWrite(12, LOW);
}
void dslgABD() // esse usa no btn C
{
  farolLigado();
  desligarPiscaDireita();
  desligarPiscaEsquerda();
  mcp.digitalWrite(12, LOW);
  mcp.digitalWrite(11, LOW);
}
