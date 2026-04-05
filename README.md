# 📡 Estação de Monitoramento Interativa ESP32

[![Hardware](https://img.shields.io/badge/Hardware-ESP32-blue.svg)](https://www.espressif.com/en/products/socs/esp32)
[![Framework](https://img.shields.io/badge/Framework-Arduino_IDE-00979D.svg)](https://www.arduino.cc/en/software)
[![Sensor](https://img.shields.io/badge/Sensor-DHT22-brightgreen.svg)]()
[![Sensor](https://img.shields.io/badge/Sensor-HC--SR04-orange.svg)]()

Este projeto apresenta uma estação de monitoramento multitarefa desenvolvida para o **ESP32**. O sistema permite a interação em tempo real via **Terminal Serial**, possibilitando o controle de atuadores e a leitura de sensores ambientais sem interromper a execução do fluxo principal.

---

## 🚀 Funcionalidades Principais

* **Interface CLI (Command Line Interface):** Controle total do hardware via comandos de texto no Serial Monitor.
* **Multitarefa Cooperativa:** Uso estratégico de `millis()` para evitar o bloqueio do processador (`delay-free`).
* **Gestão de WiFi Dinâmica:** Alteração de SSID/Senha em tempo de execução e limpeza profunda de cache de rede.
* **Telemetria em Tempo Real:** Monitoramento de temperatura, umidade e distância ultrassônica.
* **Feedback Visual e Sonoro:** Sistema de LED RGB para status e buzzer para alertas.

---

## 🔌 Mapeamento de Hardware (Pinout)

Para a reprodução deste projeto, utilize a pinagem abaixo configurada no firmware:

| Componente | Pino ESP32 | Função | Tipo de Sinal |
| :--- | :---: | :--- | :--- |
| **LED RGB (Red)** | `GPIO 32` | Canal Vermelho | Saída Digital |
| **LED RGB (Green)** | `GPIO 26` | Canal Verde | Saída Digital |
| **LED RGB (Blue)** | `GPIO 25` | Status WiFi / Canal Azul | Saída Digital |
| **Buzzer** | `GPIO 27` | Alerta Sonoro | Saída Digital |
| **DHT22 (Data)** | `GPIO 13` | Sensor Temp/Umid | Entrada (One-Wire) |
| **HC-SR04 (Trig)** | `GPIO 12` | Gatilho Ultrassom | Saída Digital |
| **HC-SR04 (Echo)** | `GPIO 14` | Eco do Ultrassom | Entrada Digital |

> **Nota:** O LED RGB utilizado possui lógica de **Anodo Comum**, onde o nível `LOW` liga a cor e `HIGH` desliga.

---

## 🛠️ Comandos do Sistema

Ao abrir o Serial Monitor (**115200 baud**), utilize os seguintes comandos:

| Comando | Descrição |
| :--- | :--- |
| `R1` / `R0` | Liga / Desliga LED Vermelho |
| `G1` / `G0` | Liga / Desliga LED Verde |
| `B1` / `B0` | Liga / Desliga LED Azul |
| `S1` / `S0` | Liga / Desliga Buzzer |
| `T1` / `T0` | Ativa / Desativa Monitor de Temperatura |
| `U1` / `U0` | Ativa / Desativa Monitor de Umidade |
| `D1` / `D0` | Ativa / Desativa Monitor de Distância |
| `W1` / `W0` | Conecta / Desconecta WiFi |
| `WW` | Configura novo SSID e Senha via Serial |
| `WC` | Executa limpeza das credenciais de rede (Deep Clean) |
| `MN` | Exibe o Menu de Comandos novamente |

---

## 🧠 Arquitetura de Software

O projeto foi estruturado com foco em conceitos de **Sistemas Operacionais de Tempo Real (RTOS)** simplificados:
1.  **Interpretador de Comandos:** Uma máquina de estados que processa a `String` recebida para disparar funções específicas.
2.  **Temporização Assíncrona:** Diferentes taxas de atualização para sensores (ex: DHT22 a cada 2s, Ultrassom a cada 250ms) sem travar o loop.
3.  **Resiliência de Rede:** O rádio WiFi é gerenciado de forma a permitir tentativas de conexão em background enquanto o usuário opera os outros sensores.

---

## 👨‍🏫 Autor
**prof. Me. Robson Pires Borges** *Técnico em Informática / Professor de TADS (Tecnologia em Análise e Desenvolvimento de Sistemas) - IFPI*

---
