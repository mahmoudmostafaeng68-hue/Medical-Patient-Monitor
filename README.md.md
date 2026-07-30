# Medical Patient Monitor

## Project Overview
This project implements a complete medical patient monitor simulation on ATmega32A, featuring five vital signs measurement, a three-tier alarm system with distinct visual and audible indicators, latching, silencing (120s max), escalation (60s medium->high), technical alarms that suppress physiological alarms, trend buffers (60 samples in RAM, 24 compressed records in EEPROM), patient profiles stored in EEPROM, and full UART telemetry and console control.

## Hardware Requirements
- ATmega32A @ 8 MHz
- 4 potentiometers (SpO₂, Temperature, NIBP, Respiration)
- Variable clock for heart rate simulation
- 5 push buttons (Silence, Menu, Up, Down, Standby)
- 1 push button (Code Blue)
- 3 LEDs (Red – High, Yellow – Medium, Cyan – Low)
- 1 LED (Green – Heartbeat)
- Buzzer/Speaker for alarm tones
- 16×2 LCD with I2C (PCF8574)
- 25LC256 SPI EEPROM
- Serial terminal (USART 9600 8N1)

## Pin Map
| Signal          | Pin | Port | Direction |
|-----------------|-----|------|-----------|
| SpO₂            | 40  | PA0  | Analog In |
| Temperature     | 39  | PA1  | Analog In |
| NIBP            | 38  | PA2  | Analog In |
| Respiration     | 37  | PA3  | Analog In |
| High LED (Red)  | 1   | PB0  | Out |
| Medium LED (Yel)| 2   | PB1  | Out |
| Low LED (Cyan)  | 3   | PB2  | Out |
| Heartbeat LED   | 4   | PB3  | Out |
| I2C SCL         | 22  | PC0  | Out |
| I2C SDA         | 23  | PC1  | Bidir |
| Silence Button  | 24  | PC2  | In Pull-up |
| Menu Button     | 25  | PC3  | In Pull-up |
| Up Button       | 26  | PC4  | In Pull-up |
| Down Button     | 27  | PC5  | In Pull-up |
| Standby Button  | 28  | PC6  | In Pull-up |
| UART RXD        | 14  | PD0  | In |
| UART TXD        | 15  | PD1  | Out |
| Code Blue       | 16  | PD2  | In Pull-up |
| Lead Off        | 17  | PD3  | In Pull-up |
| Nurse Call      | 18  | PD4  | Out |
| Probe Off       | 19  | PD5  | In Pull-up |
| Heart Beat Pulse| 20  | PD6  | In (ICP1) |
| Alarm Speaker   | 21  | PD7  | Out (OC2) |

## Alarm Priorities
| Priority | LED    | Flash | Tone | Burst | Repeat |
|----------|--------|-------|------|-------|--------|
| High     | Red    | 2 Hz  | 960Hz| 10 pulses | every 5s |
| Medium   | Yellow | 0.6 Hz| 640Hz| 3 pulses  | every 15s |
| Low      | Cyan   | steady| 480Hz| 2 pulses  | once    |

## Build & Flash
```bash
make          # Build
make flash    # Flash using USBasp
make clean    # Clean build files