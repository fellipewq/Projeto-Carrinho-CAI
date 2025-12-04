// #include <Arduino.h>
// #include <ezTime.h>
// #include <WiFi.h>
// #include <WiFiUdp.h>
// #include <Wire.h>
// #include <NTPClient.h>
// #include <VL53L0X.h>
// #include <PubSubClient.h>
// #include <Adafruit_MCP23X17.h>
// #include <ArduinoJson.h>
// #include <WiFiClientSecure.h>
// #include <TFT_eSPI.h>
// #include <Adafruit_ADS1X15.h>
// #include <Adafruit_MCP23X17.h>
// #include "imagem.h"
// #include "internet.h"
// #include "certificados.h"
// #include "motores.h"
// #include "temperatura.h"
// // #include "leds.h"

// //*-------Definicoes dos pinos--------
// //! Leds
// #define PISCA_DIR 10
// #define FAROL_DIR 11
// #define FAROL_ESQ 12
// #define PISCA_ESQ 13
// #define LANT_ESQ 14
// #define LANT_DIR 15

// // bool piscaAlertaAtivo = false;
// // bool piscaDirAtivo = false;
// // bool piscaEsqAtivo = false;

// //! Encoder
// #define rotacaoA 37
// #define rotacaoB 38
// #define botao 19

// //* ---------- VARIÁVEIS DE ESTADO GLOBAL -----------
// //! Encoder
// int estadoAnteriorEnconder = 3;
// int acumuladorMovimento = 0;
// int imagemAtual = 0;
// const int totalImagens = 3; // Quantas imagens você tem
// static int PINO_BOTAO_ENCODER = 19;

// JsonDocument doc;
// JsonDocument docSensor;
// JsonDocument docCont;
// JsonDocument docLeds;

// //*--------Tabelas---------
// //! Display
// // Tabela de transição (detecção de direção)
// const int8_t tabelaTransicao[4][4] = {
//     {0, 1, -1, 0},
//     {-1, 0, 0, 1},
//     {1, 0, 0, -1},
//     {1, -1, 1, 0}};

// //*-------Topico AWS---------
// //! Controle
// const int mqtt_portCont = 8883;
// const char *mqtt_idCont = "Fellipe ";
// const char *mqtt_SUBCont = "mesa02/cont";
// const char *mqtt_PUBCont = "mesa02/cont";


// //! Leds
// const int mqtt_portLed = 8883;
// const char *mqtt_idLed = "mariane";
// const char *mqtt_SUBLed = "mesa02/led";
// const char *mqtt_PUBLed = "mesa02/led";

// // Adafruit_MCP23X17 mcp;
// WiFiClientSecure espClientLed;
// PubSubClient mqttLed(espClientLed);

// //! Display
// TFT_eSPI tft;

// //! Controle
// WiFiClientSecure espClientCont;
// PubSubClient mqttCont(espClientCont);
// String msg;

// //*--------Funcoes---------

// //! Temperatura
// void ConectaMQTTtemp();
// void enviarTempMotores();
// //! Motores
// uint8_t velocidade(uint8_t valor);
// void parado();
// void frente();
// void traz();
// void andandoDireita();
// void andandoEsquerda();
// void viraDireita();
// void viraEsquerda();
// void reDireita();
// void reEsquerda();
// void viraEsquerda();
// void girandoDireita();
// void girandoEsquerda();
// void curvaDireita();
// void enviarStatusMovimento(const char *movimento, int distancia);
// void ConectaMQTT();
// void Callback(char *topic, byte *payload, unsigned int length);
// //! Leds
// void publicaEstadoAWS(), ConectaMQTT(), aplicarPisca();
// void atualizarPiscas();
// void farolLigado();
// void carroDesligado();
// void desligarPiscas();
// void dslgBCD();
// void dslgACD();
// void dlsgABC();
// void dslgABD();
// void desligarPiscaDireita();
// void desligarPiscaEsquerda();
// void enviarStatusLeds(const char *leds);
// // void setLuz();
// void ConectaMQTTLed();
// // void analisarLeds();
// //! Display
// void mostrarImagem(int);
// //! Controle
// void ConectaMQTTCont();

// void setup()
// {
//   Serial.begin(9600);
//   conectaWiFi();
//   tft.init();
//   Wire.begin(8, 9); //* Iniciou a comunicacao I2C (SDA, SCL)

//   mcp.begin_I2C();

//   mcp.pinMode(PISCA_DIR, OUTPUT);
//   mcp.pinMode(PISCA_ESQ, OUTPUT);
//   mcp.pinMode(FAROL_DIR, OUTPUT);
//   mcp.pinMode(FAROL_ESQ, OUTPUT);
//   mcp.pinMode(LANT_ESQ, OUTPUT);
//   mcp.pinMode(LANT_DIR, OUTPUT);

//   sensor.init();
//   //! Sensor de Distancia
//   sensor.startContinuous();

//   //! Motores
//   for (char i = 0; i < 4; i++) // roda 4 vezes
//   {
//     for (char j = 0; j < 2; j++) // e aqui ele roda 8 vezes
//     {
//       pinMode(pinMotor[i][j], OUTPUT);
//       ledcSetup(chMotor[i][j], frequenciaPWM, resolucaoPWM);
//       ledcAttachPin(pinMotor[i][j], chMotor[i][j]);
//     }
//   }

//   espClient.setCACert(AWS_ROOT_CA);
//   espClient.setCertificate(AWS_CERT);
//   espClient.setPrivateKey(AWS_KEY);
//   mqtt.setServer(AWS_BROKER, mqtt_port);
//   mqtt.setCallback(Callback);

//   //! Leds
//   if (!mcp.begin_I2C())
//   {
//     Serial.println("Erro MCP!");
//     while (1)
//       ;
//   }
//   for (int p : {PISCA_DIR, FAROL_DIR, FAROL_ESQ, PISCA_ESQ, LANT_ESQ, LANT_DIR})
//   {
//     mcp.pinMode(p, OUTPUT);
//     mcp.digitalWrite(p, LOW);
//   }
//   Serial.println("A-DIR | B-FarolD | C-FarolE | D-ESQ | E-LantE | F-LantD | H-Alerta");

//   espClientLed.setCACert(AWS_ROOT_CA);
//   espClientLed.setCertificate(AWS_CERT);
//   espClientLed.setPrivateKey(AWS_KEY);
//   mqttLed.setServer(AWS_BROKER, mqtt_portLed);
//   mqttLed.setCallback(Callback);

//   //! Config display, encoder e interface
//   // Inicializa display
//   tft.setRotation(0);
//   mostrarImagem(imagemAtual);
//   // Inicializa pinos do encoder
//   pinMode(rotacaoA, INPUT_PULLUP);
//   pinMode(rotacaoB, INPUT_PULLUP);
//   pinMode(botao, INPUT_PULLUP);
//   //!----------- Config display, encoder e interface ---------
//   bool estadoAtualA = digitalRead(rotacaoA);
//   bool estadoAtualB = digitalRead(rotacaoB);

//   int estadoAtualEnconder = (estadoAtualA << 1) | estadoAtualB;

//   if (estadoAtualEnconder != estadoAnteriorEnconder)
//   {
//     acumuladorMovimento += tabelaTransicao[estadoAtualEnconder][estadoAnteriorEnconder];
//     estadoAnteriorEnconder = estadoAtualEnconder;

//     // Quando completar um movimento completo
//     if (abs(acumuladorMovimento) >= 4)
//     {
//       if (acumuladorMovimento > 0)
//       {
//         imagemAtual++;
//         if (imagemAtual >= totalImagens)
//           imagemAtual = 0;
//       }
//       else
//       {
//         imagemAtual--;
//         if (imagemAtual < 0)
//           imagemAtual = totalImagens - 1;
//       }

//       mostrarImagem(imagemAtual);
//       Serial.print("Imagem atual: ");
//       Serial.println(imagemAtual);

//       acumuladorMovimento = 0;
//     }
//   }
//   //! Temperatura dos motores
//   ads.begin();

//   espClientTemp.setCACert(AWS_ROOT_CA);
//   espClientTemp.setCertificate(AWS_CERT);
//   espClientTemp.setPrivateKey(AWS_KEY);
//   mqttTemp.setServer(AWS_BROKER, mqtt_portTemp);
//   mqttTemp.setCallback(Callback);

//   //! Controle
//   espClientCont.setCACert(AWS_ROOT_CA);
//   espClientCont.setCertificate(AWS_CERT);
//   espClientCont.setPrivateKey(AWS_KEY);
//   mqttCont.setServer(AWS_BROKER, mqtt_portCont);
//   mqttCont.setCallback(Callback);



//   ConectaMQTT();
//   ConectaMQTTLed();
//   ConectaMQTTtemp();
//   ConectaMQTTCont();
// }

// void loop()
// {
//   checkWiFi();
//   timeClient.update();

//   if (!mqtt.connected())
//   {
//     ConectaMQTT();
//   }
//   if (!mqttTemp.connected())
//   {
//     ConectaMQTTtemp();
//   }
//   if (!mqttLed.connected())
//   {
//     ConectaMQTTLed();
//   }
//   if (!mqttCont.connected())
//   {
//     ConectaMQTTCont();
//   }
//   if(sensor.readRangeContinuousMillimeters() <= 170)
//   {
//     parado();
//   }


//   //! ---- Funcao para os leds psicarem em loop quando receber o comando para piscar via JSON
//   atualizarPiscas();

//   static unsigned long tempo_pub = 0;
//   unsigned long agora = millis();

//   if (agora - tempo_pub > 1000)
//   {

//     // Lê a distância em milímetros e imprime na serial
//     docSensor["distancia"] = sensor.readRangeContinuousMillimeters();

//     // Verifica se houve um timeout (tempo de resposta excedido)
//     if (sensor.timeoutOccurred())
//     {
//       Serial.println(" TIMEOUT"); // Imprime aviso de timeout
//     }

//     unsigned long epochTime = timeClient.getEpochTime();

//     docSensor["timestamp"] = epochTime;

//     // String msg;
//     serializeJson(docSensor, msg);
//     mqtt.publish(mqtt_PUB, msg.c_str());
//     tempo_pub = agora;
//   }
//   enviarTempMotores();

//   mqtt.loop();
//   mqttLed.loop();
//   mqttTemp.loop();
//   mqttCont.loop();
// }

// void Callback(char *topic, byte *payload, unsigned int length)
// {
//   String msg((char *)payload, length);
//   Serial.printf("Mensagem recebida (topico: [%s]): %s \n\r", topic, msg.c_str());

//   deserializeJson(docCont, msg);
//   //! ----------- Joystic ------------
//   if (!docCont["botaoA"].isNull())
//   {
//     if (docCont["botaoA"] == 1)
//     {
//       parado();
//       frente();
//       farolLigado();
//       dslgBCD();
//     }
//     if (docCont["botaoA"] == 0)
//     {
//       parado();
//       carroDesligado();
//     }
//   }

//   if (!docCont["botaoB"].isNull())
//   {
//     if (docCont["botaoB"] == 1)
//     {
//       parado();
//       andandoDireita();
//       piscaDirAtivo = (docCont["botaoB"] == 1);
//       dslgACD();
//     }
//     if (docCont["botaoB"] == 0)
//     {
//       parado();
//       desligarPiscas();
//     }
//   }

//   if (!docCont["botaoD"].isNull())
//   {
//     if (docCont["botaoD"] == 1)
//     {
//       parado();
//       andandoEsquerda();
//       piscaEsqAtivo = (docCont["botaoD"] == 1);
//       dlsgABC();
//     }
//     if (docCont["botaoD"] == 0)
//     {
//       parado();
//       desligarPiscas();
//     }
//   }

//   if (!docCont["botaoC"].isNull())
//   {
//     if (docCont["botaoC"] == 1)
//     {
//       parado();
//       traz();
//       mcp.digitalWrite(14, HIGH);
//       mcp.digitalWrite(15, HIGH);
//       dslgABD();
//     }
//     if (docCont["botaoC"] == 0)
//     {
//       parado();
//       carroDesligado();
//     }
//   }

//   //! ----------- Leds ----------------
//   deserializeJson(docLeds, msg);

//   if (!docLeds["pisca_alerta"].isNull())
//   {
//     piscaAlertaAtivo = (docLeds["pisca_alerta"] == 1);
//   }
  
//   if (!docLeds["pisca_dir"].isNull())
//   {
//     piscaDirAtivo = (docLeds["pisca_dir"] == 1);
//   }

//   if (!docLeds["pisca_esq"].isNull())
//   {
//     piscaEsqAtivo = (docLeds["pisca_esq"] == 1);
//   }

//   if (!docLeds["farol_esq"].isNull())
//   {
//     if (docLeds["farol_esq"] == 1)
//     {
//       mcp.digitalWrite(12, HIGH);
//     }
//     if (docLeds["farol_esq"] == 0)
//     {
//       mcp.digitalWrite(12, LOW);
//     }
//   }

//   if (!docLeds["farol_dir"].isNull())
//   {
//     if (docLeds["farol_dir"] == 1)
//     {
//       mcp.digitalWrite(11, HIGH);
//     }
//     if (docLeds["farol_dir"] == 0)
//     {
//       mcp.digitalWrite(11, LOW);

//     }
//   }

//   if (!docLeds["lanterna_esq"].isNull())
//   {
//     if (docLeds["lanterna_esq"] == 1)
//     {
//       mcp.digitalWrite(14, HIGH);
//     }
//     if (docLeds["lanterna_esq"] == 0)
//     {
//       mcp.digitalWrite(14, LOW);
//     }
//   }

//   if (!docLeds["lanterna_dir"].isNull())
//   {
//     if (docLeds["lanterna_dir"] == 1)
//     {
//       mcp.digitalWrite(15, HIGH);
//     }
//     if (docLeds["lanterna_dir"] == 0)
//     {
//       mcp.digitalWrite(15, LOW);
//     }
//   }

// }

// //*------------------- Prototipo das Funcoes ----------------------
// //! Temperatura
// void ConectaMQTTtemp()
// {
//   while (!mqttTemp.connected())
//   {
//     Serial.println("Conectando ao AWS IoT Core Temp...");
//     if (mqttTemp.connect(mqtt_idTemp))
//     {
//       Serial.println("conectado topico temp.");
//       mqttTemp.subscribe(mqtt_SUBTemp);
//     }
//     else
//     {
//       Serial.printf("Falhou (%d). Tentando novamente em 5s \n\r", mqttTemp.state());
//       delay(5000);
//     }
//   }
// }
// //! Controle
// void ConectaMQTTCont()
// {
//   while (!mqttCont.connected())
//   {
//     Serial.println("Conectando ao AWS IoT Core Temp...");
//     if (mqttCont.connect(mqtt_idCont))
//     {
//       Serial.println("conectado topico temp.");
//       mqttCont.subscribe(mqtt_SUBCont);
//     }
//     else
//     {
//       Serial.printf("Falhou (%d). Tentando novamente em 5s \n\r", mqttCont.state());
//       delay(5000);
//     }
//   }
// }
// void ConectaMQTTLed()
// {
//   while (!mqttLed.connected())
//   {
//     Serial.println("Conectando ao AWS IoT Core topico Led ...");
//     if (mqttLed.connect(mqtt_idLed))
//     {
//       Serial.println("conectado topico Led.");
//       mqttLed.subscribe(mqtt_SUBLed);
//       Serial.print("conectado");
//     }
//     else
//     {
//       Serial.printf("Falhou (%d). Tentando novamente em 5s \n\r", mqttLed.state());
//       delay(5000);
//     }
//   }
// }

// void ConectaMQTT()
// {
//   while (!mqtt.connected())
//   {
//     Serial.println("Conectando ao AWS IoT Core ...");
//     if (mqtt.connect(mqtt_id))
//     {
//       Serial.println("conectado.");
//       mqtt.subscribe(mqtt_SUB);
//     }
//     else
//     {
//       Serial.printf("Falhou (%d). Tentando novamente em 5sbcde \n\r", mqtt.state());
//       delay(5000);
//     }
//   }
// }
// void mostrarImagem(int indice)
// {
//   tft.fillScreen(TFT_BLACK);
//   switch (indice)
//   {
//   case 0:
//     tft.pushImage(0, 0, 240, 240, Gotech);
//     break;
//   case 1:
//     tft.pushImage(0, 0, 240, 240, Objetivo);
//     break;
//   case 2:
//     tft.pushImage(0, 0, 240, 240, Equipe);
//     break;
//   }
// }
// //*Comando para aumentar a velocidade
// // for (char i = 0; i <= 100; i++)
// // {
// //   ledcWrite(chMotor[0][0], velocidade(i));
// //   ledcWrite(chMotor[1][0], velocidade(i));
// //   ledcWrite(chMotor[2][0], velocidade(i));
// //   ledcWrite(chMotor[3][0], velocidade(i));
// //   Serial.printf("Velocidade em %d \n", i);
// //   delay(10);
// // }


















// #include <Arduino.h>
// #include <Wire.h>
// #include <Adafruit_MCP23X17.h>
// #include "carrinho.h"
// #include <PubSubClient.h>
// #include <WiFiClientSecure.h>
// #include "internet.h"
// #include "certificados.h"
// #include <ArduinoJson.h>

// // ----------------- MQTT -----------------
// const int mqtt_port = 8883;
// const char *mqtt_id  = "gabriella";
// const char *mqtt_SUB = "senai134/mesa02";
// const char *mqtt_PUB = "senai134/mesa02";

// WiFiClientSecure espClient;
// PubSubClient mqtt(espClient);

// // ----------------- Hardware -----------------
// static int PINO_BOTAO_ENCODER = 19;

// Adafruit_MCP23X17 mcp;
// Carrinho carrinho(mcp);


// // ----------------- Estado -----------------
// static uint32_t ATRASO_PARTIDA_MS = 300;
// static uint32_t instanteInicioAtraso = 0;
//  JsonDocument doc;


// static bool emCorrida = false;
// static bool emAtrasoPartida = false;
// // float kp = 7.0f; //6.5
// // float ki = 0.1f; //0.2
// // float kd = 0.2f;//0.5
// // float vyPercent = 45.0f;

// // ----------------- Funções -----------------
// void checkWiFi();
// void conectarMQTT();
// void callback(char *topic, byte *payload, unsigned int length);
// void pararCarrinho();
// bool botaoEncoderPressionadoBorda();
// bool lerBotaoEncoderBruto();

// // ----------------- Setup -----------------
// void setup()
// {
//     Serial.begin(115200);
//     pinMode(PINO_BOTAO_ENCODER, INPUT_PULLUP);

//     Wire.begin();
//     mcp.begin_I2C();
//     for (uint8_t i = 0; i < 8; ++i) mcp.pinMode(i, INPUT);

//     carrinho.begin();
//     carrinho.setPID(7.5f, 0.5f, 0.2f);
//     carrinho.setVelocidades(45.0f, 0.0f);
//   //  kp = 6.0f;  ki = 0.3f;  kd = 0.5f;
//     conectaWiFi();


//    // espClient.setCACert(AWS_ROOT_CA);
//     espClient.setCertificate(AWS_CERT);
//     espClient.setPrivateKey(AWS_KEY);

//     mqtt.setServer(AWS_BROKER, mqtt_port);
//     mqtt.setCallback(callback);
// }

// // ----------------- Loop -----------------
// void loop()
// {
//     carrinho.tick(); // continua processando serial normalmente

//     // ----------- Aguardando largada / Corrida -----------
//     const uint8_t mascaraSensores   = carrinho.lerLinhaMascara();
//     const bool faixaCentralDetectada = carrinho.detectaCentro(mascaraSensores);

//     // Aguardando largada pelo botão
//     if (!emCorrida && !emAtrasoPartida)
//     {
//         if (faixaCentralDetectada && botaoEncoderPressionadoBorda())
//         {
//             emAtrasoPartida = true;
//             instanteInicioAtraso = millis();
//             carrinho.controlarRodas(0,0,0);
//             Serial.println(">> LARGADA acionada");
//         }
//         else
//         {
//             carrinho.controlarRodas(0,0,0);
//         }
//     }

//     // Atraso pós-largada
//     if (emAtrasoPartida)
//     {
//         if (botaoEncoderPressionadoBorda())
//         {
//             pararCarrinho();
//         }
//         else if (millis() - instanteInicioAtraso >= ATRASO_PARTIDA_MS)
//         {
//             emAtrasoPartida = false;
//             emCorrida = true;
//             Serial.println(">> INICIOU corrida");
//         }
//         else
//         {
//             carrinho.controlarRodas(0,0,0);
//         }
//     }

//     // Seguimento ativo
//     if (emCorrida)
//     {
//         if (botaoEncoderPressionadoBorda())
//         {
//             pararCarrinho();
//         }
//         else
//         {
//             carrinho.seguirLinhaStep();
//         }
//     }

//     // ----------------- MQTT -----------------
//     checkWiFi();
//     if (!mqtt.connected()) conectarMQTT();
//     mqtt.loop();

// }
// // ================== BOTÃO ==================
// bool lerBotaoEncoderBruto()
// {
//     return digitalRead(PINO_BOTAO_ENCODER) == LOW;
// }

// bool botaoEncoderPressionadoBorda()
// {
//     static bool estadoEstavel = false;
//     static bool ultimoEstavel = false;
//     static uint32_t instanteMudanca = 0;

//     bool agora = lerBotaoEncoderBruto();
//     if (agora != estadoEstavel)
//     {
//         if (millis() - instanteMudanca >= 30)
//         {
//             ultimoEstavel = estadoEstavel;
//             estadoEstavel = agora;
//             instanteMudanca = millis();
//             return (estadoEstavel == true && ultimoEstavel == false);
//         }
//     }
//     else
//     {
//         instanteMudanca = millis();
//     }
//     return false;
// }

// // ================== PARAR ==================
// void pararCarrinho()
// {
//     emCorrida = false;
//     emAtrasoPartida = false;
//     carrinho.controlarRodas(0,0,0);
//     Serial.println(">> PAROU (botao)");
// }
// // bool parseFloatAfter(const char *buf, int startIndex, float &outVal)
// // {
// //     char *endptr;
// //     outVal = strtof(&buf[startIndex], &endptr);
// //     return (endptr != &buf[startIndex]);
// //}
// // ================== CALLBACK MQTT ==================
// void callback(char *topic, byte *payload, unsigned int length)
// {
//     String msg;
//     for (int i = 0; i < length; i++)
//         msg += (char)payload[i];

//   msg.trim(); // remove espaços e quebras
//     Serial.println("MQTT recebeu: " + msg);

//        JsonDocument docIn;
//     String comando = msg;

//     DeserializationError erro = deserializeJson(docIn, msg);
//     if (!erro) {
//         if (docIn.containsKey("msg")) {
//             comando = docIn["msg"].as<String>();
//         }
//     }
//     // ========================================

//     // --------- COMANDO "1" ----------
//     if (comando == "1") {
//         carrinho.iniciarSeguirLinha();
//         doc["estado"] = "ESPERANDO_LARGADA";

//         String out;
//         serializeJson(doc, out);
//         mqtt.publish(mqtt_PUB, out.c_str());
//         return;
//     }

//     // --------- COMANDO "0" ----------
//     if (comando == "0") {
//         carrinho.entrarCalibracao();
//         doc["estado"] = "CALIBRACAO";

//         String out;
//         serializeJson(doc, out);
//         mqtt.publish(mqtt_PUB, out.c_str());
//         return;
//     }


    // // ------------- "vyXX.X" ------------------
    // if (msg.startsWith("vy")) {
    //     float v = msg.substring(2).toFloat();
    //     if (v >= 0.0f && v <= 100.0f) {
    //         vyPercent = v;
    //         doc["vy"] = vyPercent;
    //     } else {
    //         doc["erro"] = "vy invalido";
    //     }

    //     String out;
    //     serializeJson(doc, out);
    //     mqtt.publish(mqtt_PUB, out.c_str());
    //     return;
    // }

    // // ---------- kp ----------
    // if (msg.length() > 2 && msg[0] == 'k' && msg[1] == 'p') {

    //     char buf[32];
    //     msg.toCharArray(buf, sizeof(buf));

    //     float v;
    //     if (parseFloatAfter(buf, 2, v) && v > 0.0f) {
    //         kp = v;
    //         carrinho.setPID(kp, ki, kd);
    //         doc["kp"] = kp;
    //         doc["kp"] = ("kp = %.3f\n", kp);
    //     } else {
    //         doc["erro"] = "kp invalido";
    //     }

    //     String out;
    //     serializeJson(doc, out);
    //     mqtt.publish(mqtt_PUB, out.c_str());
    //     return;
    // }

    // // ---------- ki ----------
    // if (msg.length() > 2 && msg[0] == 'k' && msg[1] == 'i') {

    //     char buf[32];
    //     msg.toCharArray(buf, sizeof(buf));

    //     float v;
    //     if (parseFloatAfter(buf, 2, v) && v >= 0.0f) {
    //         ki = v;
    //         carrinho.setPID(kp, ki, kd);
    //         doc["ki"] = ki;
    //         doc["ki"] = ("ki = %.3f\n", ki);
    //     } else {
    //         doc["erro"] = "ki invalido";
    //     }

    //     String out;
    //     serializeJson(doc, out);
    //     mqtt.publish(mqtt_PUB, out.c_str());
    //     return;
    // }

    // // ---------- kd ----------
    // if (msg.length() > 2 && msg[0] == 'k' && msg[1] == 'd') {

    //     char buf[32];
    //     msg.toCharArray(buf, sizeof(buf));

    //     float v;
    //     if (parseFloatAfter(buf, 2, v) && v >= 0.0f) {
    //         kd = v;
    //         carrinho.setPID(kp, ki, kd);
    //         doc["kd"] = kd;
    //         doc["kd"] = ("kd = %.3f\n", kd);
    //     } else {
    //         doc["erro"] = "kd invalido";
    //     }

    //     String out;
    //     serializeJson(doc, out);
    //     mqtt.publish(mqtt_PUB, out.c_str());
    //     return;
    // }

    // // ---------------- ELSE ----------------


    // String out;
    // serializeJson(doc, out);
    // mqtt.publish(mqtt_PUB, out.c_str());
//}
// ================== Conectar MQTT ==================
// void conectarMQTT()
// {
//     while (!mqtt.connected())
//     {
//         Serial.print("conectando ao AWS Iot core....");
//         if (mqtt.connect(mqtt_id))
//         {
//             Serial.println("conectado!");
//             mqtt.subscribe(mqtt_SUB);
//         }
//         else
//         {
//             Serial.printf("falhou (%d), Tentando novamente em 5s \n\r", mqtt.state());
//             delay(5000);
//         }
//     }
// }