# 🚀 Jamme Bluetooth com NRF24 + ESP32

Este projeto implementa um **transmissor contínuo com varredura de frequência** usando o módulo **NRF24L01+** conectado a um **ESP32**, com o objetivo de gerar um sinal constante (`startConstCarrier`) em diferentes canais, útil para testes de interferência, alcance e análise de espectro.

---

## 📌 Visão Geral

- O ESP32 envia um sinal contínuo em diferentes canais do módulo **NRF24L01+**.
- O canal é alterado a cada 80ms em um ciclo que sobe e desce entre os canais 2 e 79.
- O Wi-Fi do ESP32 é desativado no início para evitar interferência.
- O LED embutido do ESP32 pisca a cada mudança de canal.
- As informações de canal ativo são exibidas no monitor serial.

---

## 📦 Componentes Utilizados

| Componente        | Descrição                   |
|-------------------|-----------------------------|
| ESP32             | Placa microcontroladora     |
| NRF24L01+         | Módulo de rádio 2.4GHz      |
| Jumpers           | Cabos de conexão            |
| LED (embutido)    | Usado para indicar varredura|

---

## ⚡ Conexões

| NRF24L01 | ESP32 (GPIO) |
|----------|--------------|
| VCC      | 3.3V         |
| GND      | GND          |
| CE       | D4           |
| CSN      | D5           |
| SCK      | S18 (VSPI)   |
| MOSI     | S23 (VSPI)   |
| MISO     | S19 (VSPI)   |

> **Atenção:** Utilize um **regulador de 3.3V** com boa filtragem ou capacitores no VCC do NRF24L01 para evitar instabilidade.

---

## 🧠 Funcionamento

1. **Inicialização:**
   - Desativa Wi-Fi do ESP32.
   - Inicializa a comunicação SPI via `VSPI`.
   - Configura o NRF24L01 para transmitir em modo de portadora contínua.

2. **Loop:**
   - A cada 80ms, muda o canal de transmissão em incrementos/decrementos de 2.
   - O LED pisca brevemente a cada mudança.
   - A frequência usada é impressa via `Serial`.

---

## 📋 Requisitos

- **Placa ESP32** compatível com Arduino IDE
- Biblioteca [RF24 by TMRh20](https://github.com/nRF24/RF24)
- Arduino IDE ou PlatformIO

---

## 🛠️ Como Usar

1. Instale a biblioteca `RF24` pela Library Manager da Arduino IDE.
2. Copie o código para um arquivo `.ino`.
3. Conecte os componentes como descrito.
4. Compile e envie o código para a placa.
5. Abra o monitor serial com **baud 115200** para acompanhar.

---

## 📡 Aplicações

- Testes de alcance do NRF24L01
- Análise de espectro com SDRs (ex: RTL-SDR)
- Avaliação de interferência em canais 2.4GHz
- Experimentos de RF em ambiente controlado

---

## ✍️ Autor

**Matheus Carvalho**

---
