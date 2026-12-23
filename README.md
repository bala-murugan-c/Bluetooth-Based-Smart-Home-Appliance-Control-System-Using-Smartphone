# Bluetooth and Switch Based LED Control using LPC2129

An Embedded C project to control two LEDs using either switches or Bluetooth commands.

## Features
- **Switch mode (default):** SW1 toggles LED1, SW2 toggles LED2
- **Bluetooth mode:** LEDs are controlled from a mobile phone
- SW3 changes the mode, and LED3 turns ON in Bluetooth mode

## Components
- LPC2129 microcontroller
- Bluetooth module (HC-05)
- 3 switches and 3 LEDs (active low)

## Pin Connections
| Device | Pin |
|---|---|
| SW1, SW2, SW3 | P0.14, P0.15, P0.16 |
| LED1, LED2, LED3 | P0.17, P0.18, P0.19 |
| Bluetooth RX | P0.0 (TXD0) |
| Bluetooth TX | P0.1 (RXD0) |

## Bluetooth Commands (9600 baud)
| Command | Action |
|---|---|
| 1 | LED1 ON |
| 2 | LED1 OFF |
| 3 | LED2 ON |
| 4 | LED2 OFF |

## Tools Used
- Keil uVision
- Flash Magic
