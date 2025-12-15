📄 README – main.cpp

Descrição
Arquivo principal do projeto. Responsável por inicializar o ESP32, sensores, motores, LEDs, display, RFID e realizar a comunicação com a AWS IoT Core via MQTT com TLS, utilizando mensagens JSON.

Compilação e Gravação

Abrir o projeto no VS Code com a extensão PlatformIO ou Arduino IDE.

Selecionar a placa ESP32 correta.

Conectar o ESP32 ao computador via USB.

Compilar o código.

Gravar no ESP32.

Após gravado, o sistema funciona sem necessidade do cabo USB, apenas com alimentação.

📄 README – internet.h / internet.cpp

Descrição
Biblioteca criada para gerenciar a conexão Wi-Fi do ESP32, incluindo reconexão automática em caso de queda.

Compilação e Gravação

Não é compilado separadamente.

Basta incluir no main.cpp.

A compilação e gravação ocorrem junto com o projeto principal.

📄 README – Motores.h

Descrição
Biblioteca desenvolvida para controle dos motores do carrinho, gerenciamento de PWM, lógica de movimentação, controle de LEDs automotivos (pisca, farol e lanterna) e envio do estado do movimento via MQTT para a AWS IoT Core.

Compilação e Gravação

Arquivo incluído no main.cpp.

Compilado automaticamente junto ao projeto.

Gravado no ESP32 junto com o código principal.

📄 README – temperatura.h

Descrição
Biblioteca criada para leitura da temperatura dos motores utilizando o conversor ADS1115, com envio periódico dos dados para a AWS IoT Core via MQTT em formato JSON.

Compilação e Gravação

Não requer compilação individual.

Incluído no main.cpp.

Gravado automaticamente junto com o projeto principal.

📄 README – imagem.h

Descrição
Arquivo responsável por armazenar imagens exibidas no display TFT, utilizadas na interface visual do carrinho.

Compilação e Gravação

Incluído no main.cpp.

As imagens são gravadas na memória do ESP32 durante a gravação do firmware.

📄 README – certificados.h

Descrição
Arquivo responsável por armazenar os certificados de segurança TLS, necessários para a conexão segura com a AWS IoT Core.

Compilação e Gravação

Incluído automaticamente no projeto.

Os certificados são compilados junto com o firmware e gravados no ESP32.
📄 README – carrinho.h / carrinho.cpp
📌 Descrição

Os arquivos carrinho.h e carrinho.cpp implementam a classe Carrinho, responsável pela lógica de controle autônomo do veículo, incluindo:

Leitura dos sensores de linha via expansor I²C (MCP23017)

Controle dos motores

Implementação de PID (Proporcional, Integral e Derivativo)

Algoritmo de seguimento de linha

Modos de operação: calibração, espera de largada, corrida e parada

Esses arquivos concentram a lógica de alto nível do carrinho, separada do main.cpp, facilitando manutenção, testes e reutilização do código.

📦 Arquivos Relacionados

carrinho.h – Declaração da classe, métodos e variáveis

carrinho.cpp – Implementação das funções de controle e algoritmos

⚙️ Compilação e Gravação

Colocar carrinho.h e carrinho.cpp na mesma pasta do projeto.

Incluir carrinho.h no main.cpp.

Abrir o projeto no VS Code (PlatformIO) ou Arduino IDE.

Selecionar a placa ESP32 correta.

Conectar o ESP32 ao computador via USB.

Compilar o projeto.

Gravar o firmware no ESP32.

Esses arquivos não são compilados isoladamente. Eles fazem parte do firmware principal.
