# ESP32 CAN Logger — UDS Experiment Platform

Este repositório reúne dois projetos independentes que trabalham em conjunto para realizar experimentos de comunicação CAN e UDS:

- **ESP32 Firmware:** responsável pela comunicação com o barramento CAN, execução das operações UDS e gerenciamento dos experimentos.
- **Flutter Application:** interface gráfica responsável por configurar e controlar os experimentos através de requisições HTTP.

Embora os dois projetos estejam no mesmo repositório, eles possuem ambientes, dependências e processos de execução distintos.

## 1. Repository Structure

```text
repository/
│
├── esp32/
│   ├── include/
│   ├── lib/
│   ├── src/
│   ├── platformio.ini
│   └── ...
│
├── flutter/
│   ├── lib/
│   │   ├── models/
│   │   ├── services/
│   │   ├── widgets/
│   │   └── main.dart
│   ├── android/
│   ├── pubspec.yaml
│   └── ...
│
└── README.md
```

> Os diretórios `esp32/` e `flutter/` representam projetos separados. Cada um deve ser aberto e executado a partir de sua própria raiz.

## 2. Development Environments

### 2.1 ESP32 Firmware

O firmware é desenvolvido em C++ utilizando o framework Arduino e o PlatformIO.

**Tecnologias principais:**
- ESP32
- Arduino Framework
- PlatformIO
- FreeRTOS
- MCP_CAN
- ArduinoJson
- SPIFFS
- WebServer (HTTP)

**Como executar:**

1. Abra a pasta `esp32/` separadamente no VS Code.
2. Certifique-se de que a extensão PlatformIO está instalada.
3. Conecte a ESP32 ao computador.
4. Configure as credenciais Wi-Fi e os parâmetros necessários no firmware.
5. Compile e envie o firmware para a placa.

Comandos alternativos pelo terminal:

```bash
pio run
pio run --target upload
pio device monitor
```

No Windows, caso o comando `pio` não esteja disponível no PATH, é possível utilizar o executável do ambiente PlatformIO:

```powershell
& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" run

& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" run --target upload

& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" device monitor
```

O monitor serial permite acompanhar as mensagens e os eventos registrados pelo firmware.

### 2.2 Flutter Application

O aplicativo é desenvolvido utilizando Flutter e Dart.

**Tecnologias principais:**
- Flutter
- Dart
- HTTP

**Como executar:**

1. Abra a pasta `flutter/` separadamente no VS Code ou Android Studio.
2. Certifique-se de que o Flutter SDK está instalado e configurado.
3. Instale as dependências:

```bash
flutter pub get
```

4. Execute o aplicativo:

```bash
flutter run
```

O aplicativo precisa estar conectado à mesma rede que a ESP32 para realizar as requisições HTTP.

### 2.3 Why are the projects executed separately?

Apesar de compartilharem o mesmo repositório, os projetos não devem ser tratados como uma única aplicação.

O firmware utiliza o ambiente de desenvolvimento do PlatformIO, com suas próprias configurações de compilação, bibliotecas e ferramentas para comunicação com o hardware.

Já o Flutter utiliza o seu próprio sistema de gerenciamento de dependências, configuração de execução e ferramentas de compilação para dispositivos móveis.

Abrir a pasta raiz do repositório como se fosse a raiz de um único projeto pode fazer com que as ferramentas de desenvolvimento identifiquem incorretamente os arquivos de configuração e o ambiente de execução.

**Portanto, a recomendação é abrir cada diretório individualmente:**

- `esp32/` para desenvolvimento e execução do firmware.
- `flutter/` para desenvolvimento e execução do aplicativo.

Os dois projetos podem permanecer no mesmo repositório Git, sem compartilhar o ambiente de compilação.

## 3. System Overview

A arquitetura do sistema é baseada na comunicação HTTP entre o aplicativo Flutter e o firmware da ESP32.

A ESP32 atua como o componente responsável pela interação com o barramento CAN, enquanto o aplicativo fornece uma interface para configurar e controlar os experimentos.

```text
┌──────────────────────────────┐
│       Flutter Application    │
│                              │
│  - Experiment Configuration  │
│  - UDS Controls              │
│  - Experiment Controls       │
└──────────────┬───────────────┘
               │
               │ HTTP / Wi-Fi
               │
┌──────────────▼───────────────┐
│          ESP32               │
│                              │
│  - HTTP Server               │
│  - Configuration Validation │
│  - Experiment Management    │
│  - FreeRTOS Tasks            │
│  - CAN Communication         │
│                              │
└──────────────┬───────────────┘
               │
               │ CAN Bus
               │
┌──────────────▼───────────────┐
│       CAN / UDS Bench        │
│                              │
│  - ECU Communication         │
│  - UDS Requests              │
│  - Firmware Update Process   │
└──────────────────────────────┘
```

## 4. Experiment Pipeline

O fluxo de um experimento é dividido em etapas.

### Step 1 — Connection

O aplicativo Flutter estabelece a comunicação com a ESP32 através do endereço IP informado na interface.

As requisições são enviadas utilizando HTTP pela rede Wi-Fi.

### Step 2 — Experiment Configuration

O usuário configura os parâmetros do experimento no aplicativo.

Atualmente, a estrutura de configuração contempla:

| Parameter | Description |
|---|---|
| `experimentId` | Identificador do experimento |
| `run` | Número da repetição |
| `randomSeed` | Semente para reprodutibilidade |
| `attackType` | Tipo de experimento |
| `scenario` | Cenário selecionado |
| `duration` | Duração do experimento |
| `interval` | Intervalo configurado |
| `reproducible` | Indica se o experimento utiliza configuração reproduzível |

Após a configuração, o Flutter envia os parâmetros para a ESP32 através de:

```http
POST /experiment/configure
```

A ESP32 recebe o JSON, valida os parâmetros e armazena a configuração.

Uma resposta HTTP de sucesso indica que a configuração foi aceita, não que o experimento já foi executado.

### Step 3 — Experiment Execution

Após configurar o experimento, o usuário pode iniciar sua execução:

```http
POST /experiment/start
```

A ESP32 deverá utilizar a configuração armazenada para iniciar o cenário correspondente.

A execução e o gerenciamento das tarefas são responsabilidades do firmware.

### Step 4 — Experiment Stop

O experimento pode ser interrompido através da requisição:

```http
POST /experiment/stop
```

A ESP32 deve interromper a execução e atualizar o estado do experimento.

### Step 5 — CAN Communication and Logging

Durante os experimentos, a ESP32 é responsável pela comunicação CAN e pelo registro dos eventos relevantes.

As mensagens e informações de execução podem ser acompanhadas pelo monitor serial.

## 5. Available HTTP Endpoints

Os endpoints são divididos entre controles UDS e gerenciamento de experimentos.

| Method | Endpoint | Description |
|---|---|---|
| GET | `/start` | Inicia as requisições UDS |
| GET | `/stop` | Interrompe as requisições UDS |
| GET | `/start_flash` | Inicia o processo de flash |
| GET | `/ota_update` | Inicia o processo de atualização OTA |
| POST | `/experiment/configure` | Configura um experimento |
| POST | `/experiment/start` | Inicia um experimento configurado |
| POST | `/experiment/stop` | Interrompe o experimento |

Os controles UDS e os controles de experimentos possuem responsabilidades distintas.

## 6. Sequence Perturbation

O primeiro grupo de cenários experimentais é denominado **Sequence Perturbation**.

A estrutura atual contempla quatro cenários:

| ID | Scenario |
|---|---|
| 0 | Service Insertion |
| 1 | Service Repetition |
| 2 | Service Variation |
| 3 | Temporal Disruption |

Cada cenário possui parâmetros próprios, enquanto os metadados do experimento são compartilhados através da estrutura geral de configuração.

A arquitetura foi organizada para permitir a inclusão de novos tipos de experimentos futuramente, sem misturar as configurações específicas de cada cenário.

## 7. Current Development Status

O projeto está sendo desenvolvido incrementalmente.

| Component | Status |
|---|---|
| Flutter application structure | Implemented |
| ESP32 HTTP server | Implemented |
| Flutter–ESP32 communication | Implemented |
| Experiment configuration request | Implemented |
| ESP32 configuration validation | Implemented |
| Experiment execution lifecycle | In development |
| Sequence Perturbation scenarios | In development |
| Experiment logging and evaluation pipeline | In development |

**Note:** A configuração do experimento já pode ser enviada pelo Flutter e recebida pela ESP32. Entretanto, a aceitação da configuração não significa que os cenários experimentais estejam sendo executados. A lógica de execução ainda precisa ser integrada ao firmware.

## 8. Development Workflow

Para trabalhar com o projeto:

1. Abra o diretório `esp32/` e desenvolva, compile e envie o firmware.
2. Abra o diretório `flutter/` e execute o aplicativo.
3. Conecte ambos à mesma rede Wi-Fi.
4. Informe no aplicativo o endereço IP da ESP32.
5. Configure e controle os experimentos pela interface Flutter.
6. Acompanhe a execução e os registros pelo monitor serial da ESP32.

---

**Important:** This repository contains two independent applications that communicate through HTTP. They share version control, but not their build or execution environments.
