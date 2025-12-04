#include <Arduino.h>
#include <WiFi.h>
#include "internet.h"



//*----- CONFIGURACAO DO WiFi--------------------
const char *SSID = "SENAI Iot";   //* Rede de WiFi/ SENAI IoT
const char *SENHA = "info@IoT"; //* Senha da rede/ info@IoT
const unsigned long tempoEsperaConexao = 15000;
const unsigned long tempoEsperaReconexao = 5000;


void conectaWiFi()
{
  Serial.printf("Conectando ao WiFi: %s", SSID);

  WiFi.begin(SSID, SENHA);

  unsigned long tempoInicialWiFi = millis();

  while (WiFi.status() != WL_CONNECTED && millis() - tempoInicialWiFi < tempoEsperaConexao) //* Enquanto nao conectar ele vai executar esse comando
  {
    Serial.print(".");
    delay(500);
  }
  if (WiFi.status() == WL_CONNECTED) //*Executa o comando caso esteja conecta
  {
    Serial.println("\nWiFi conectado com sucesso! ");
    Serial.print("Endereco IP: ");
    Serial.println(WiFi.localIP());
  }
  else //*Caso contrario, nao conectar enviar essa mensagem
  {
    Serial.println("\nFalha ao conectar no WiFi. Verifique o nome da rede e a senha");
  }
}

void checkWiFi()
{
  unsigned long tempoAtual = millis();
  static unsigned long tempoUltimaConexao = 0;
  if (tempoAtual - tempoUltimaConexao > tempoEsperaReconexao) //*Quando o tempoAtual menos tempoUltimaReconexao for menor que o tempoEsperaReconexao vai executar o comando do checkiWiFi, e faz o tempoUltimaConexao receber o tempoAtual
  {
    if (WiFi.status() != WL_CONNECTED)
    {
      Serial.println("\n Conexao perdida =! tentando reconectar...");
      conectaWiFi();
    }
    tempoUltimaConexao = tempoAtual;
  }
}