# ESP32-Based GSM SMS Alert System

## Project Overview

An embedded SMS alert prototype built using an **ESP32 DevKit V1** and **SIM900A GSM module**. A push button triggers an SMS notification through the cellular network, while an LED provides local transmission status feedback.

The ESP32 communicates with the GSM module through its secondary hardware UART using AT commands. This approach demonstrates cellular communication without relying on a Wi-Fi connection or internet-based messaging platform.

## Hardware Demonstration

https://github.com/user-attachments/assets/a3638b65-cd9f-404a-a038-747904e998f9

## Key Features

- Button-triggered SMS transmission using the SIM900A GSM module.
- Hardware UART communication at 38400 baud with 8N1 framing.
- GSM text-mode SMS control using AT commands.
- Active-low push button with the ESP32 internal pull-up resistor.
- LED blinking during the transmission window.
- Serial monitor debugging and GSM module response monitoring.
- Repeated SMS requests while the button remains pressed.

## System Architecture

```mermaid
flowchart LR
    B[Push Button] --> E[ESP32 DevKit V1]
    E --> L[Status LED]
    E <-->|UART 38400 8N1| G[SIM900A GSM Module]
    G -->|2G GSM SMS| N[Cellular Network]
    N --> P[Mobile Phone]
```

## Hardware Components

| Component | Quantity |
|---|---:|
| ESP32 DevKit V1 | 1 |
| SIM900A GSM module with antenna | 1 |
| Active SIM card supporting 2G GSM SMS | 1 |
| Push button | 1 |
| Status LED and suitable series resistor if external | 1 |
| Suitable regulated power supply | As required |
| Breadboard and jumper wires | As required |

## Working Principle

1. The ESP32 configures the push button, LED and secondary UART.
2. Pressing the button initiates the SMS transmission routine.
3. The ESP32 selects SMS text mode using AT+CMGF=1 and supplies the destination number using AT+CMGS.
4. The message is sent to the GSM module, followed by Ctrl+Z (0x1A).
5. The LED blinks during the transmission window, and module responses are printed to the serial monitor.
6. The loop requests another SMS if the button remains held after the routine finishes.

### Communication Protocol

| Parameter | Value |
|---|---|
| Interface | Hardware UART (Serial2) |
| Baud rate | 38400 |
| Frame configuration | 8N1 |
| ESP32 UART RX / TX | GPIO16 / GPIO17 |
| SMS operating mode | Text mode |
| SMS submission | AT+CMGS followed by Ctrl+Z (0x1A) |

## Firmware and Documentation

| Resource | Link |
|---|---|
| ESP32 firmware | [ESP32WithSim900AModule.ino](Firmware/ESP32WithSim900AModule/ESP32WithSim900AModule.ino) |
| Pin connections, AT commands and working | [System documentation](Documentation/System-Documentation.txt) |

## Repository Structure

```text
Firmware/
  ESP32WithSim900AModule/
    ESP32WithSim900AModule.ino
Documentation/
  System-Documentation.txt
Images/
  Hardware-Prototype.webp
README.md
```

## Project Images

### Hardware Prototype

<p align="center">
  <img src="Images/Hardware-Prototype.webp" alt="ESP32 and SIM900A GSM SMS alert system" width="50%">
</p>

## Development and Setup

1. Install Arduino IDE and the ESP32 board support package.
2. Follow the [pin connections and electrical precautions](Documentation/System-Documentation.txt).
3. Use a suitable regulated power supply for the modem, verify UART logic levels and connect common ground.
4. Insert an active SIM card with compatible 2G GSM SMS service.
5. Replace the placeholder phone number locally, then upload the firmware to the ESP32.
6. Open the serial monitor at 115200 baud and test with a short button press.

**Technologies:** Embedded C/C++, ESP32, hardware UART, GPIO, GSM, AT commands and serial debugging.

Do not publish personal phone numbers. Verify successful SMS receipt on the destination phone.

## Project Scope

This is an educational engineering prototype. SIM900A requires compatible 2G GSM network coverage and an active SIM card. The supplied firmware uses fixed delays and does not validate the SMS prompt, network registration, delivery status or final modem response; the LED indicates the transmission routine, not confirmed delivery. Holding the button may send multiple messages and incur SMS charges. It is not a certified emergency notification system.
