# Bluetooth (HC-08) – proof of concept

## Benodigdheden

- Arduino Nano
- HC-08 Bluetooth Low Energy-module (BLE)
- Twee leds, elk met een stroombegrenzende weerstand (bijvoorbeeld 220–330 Ω)
- Weerstanden van 1 kΩ en 2 kΩ voor de spanningsdeler tussen de Arduino en de HC-08
- Een smartphone met een BLE-UART- of seriële-terminalapp

## Aansluiten

De HC-08 gebruikt de hardware-Serial van de Arduino Nano. De module is aangesloten op D0 en D1, zoals in het schema. Gebruik daarom geen `SoftwareSerial` voor deze verbinding.

| Arduino Nano | Aansluiten op |
| --- | --- |
| D0 (RX, hardware-Serial) | HC-08 TXD |
| D1 (TX, hardware-Serial) | HC-08 RXD via de spanningsdeler van 1 kΩ en 2 kΩ |
| 3V3 | HC-08 VCC |
| GND | HC-08 GND en de onderkant van de spanningsdeler |
| D9 | Anode van led 1; sluit de kathode via een weerstand aan op GND |
| D6 (PWM) | Anode van led 2; sluit de kathode via een weerstand aan op GND |

De spanningsdeler verlaagt het 5V-zendsignaal van de Nano: D1 → 1 kΩ → knooppunt → HC-08 RXD. Sluit vanaf het knooppunt ook een weerstand van 2 kΩ aan op GND. Verbind alle aardpunten met elkaar.

<img width="1169" height="827" alt="Schema HC-08 aangesloten op hardware-Serial van de Nano via D0 en D1" src="https://github.com/user-attachments/assets/e06b03d4-7a90-4606-b6f2-92cd840ec65a" />

## Commando's en duplexcommunicatie testen

Stel de UART-baudrate van de HC-08 in op 9600. Maak verbinding met een BLE-UART-app en verstuur commando's die eindigen op een nieuwe regel:

- `ON` — zet led 1 aan.
- `OFF` — zet led 1 uit.
- `PWM 128` — stel de helderheid van led 2 in op een waarde van 0 tot en met 255.
- `STATUS` — vraag de huidige ledstatus op.

De sketch leest commando's en stuurt antwoorden via dezelfde hardware-Serial; de HC-08 verzorgt de draadloze duplexverbinding. Antwoorden worden niet ook naar een tweede seriële verbinding gestuurd.

**Let op:** D0 en D1 zijn ook gekoppeld aan de USB-serieelinterface van de Nano. Gebruik tijdens Bluetooth-tests geen USB-seriële monitor. Als uploaden met de HC-08 aangesloten problemen geeft, koppel dan tijdelijk de verbindingen met D0 en D1 los en sluit ze na het uploaden weer aan.
