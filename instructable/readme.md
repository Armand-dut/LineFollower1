# 🤖 Instructable – LineFollower

Bouw de robot na in 13 stappen.

| Fase | Stappen |
| --- | --- |
| 🛒 [Bestellen](#-bestellen) | 1 |
| 🔩 [Mechanische opbouw](#-mechanische-opbouw) | 2 |
| ⚡ [Elektronica](#-elektronica) | 3 – 9 |
| 💻 [Software](#-software) | 10 – 11 |
| 🏁 [Instellen en testen](#-instellen-en-testen) | 12 – 13 |

---

## 🛒 Bestellen

### Stap 1 – Bestel de componenten

- [ ] Alle componenten uit de [bill of materials](../bill%20of%20materials/readme.md)
- [ ] In totaal 2 × 18650-cel
- [ ] In totaal 2 × weerstand 10 kΩ, 1 × 1 kΩ en 1 × 2 kΩ
- [ ] Montagedraad, soldeertin en een USB-kabel voor de Arduino Nano

---

## 🔩 Mechanische opbouw

### Stap 2 – Monteer het chassis

1. Schroef de motoren met de motorhouders onder het protobord (8 × 12 cm).
2. Duw de wielen op de motorassen.
3. Monteer het steunwiel onder het protobord.
4. Monteer de lijnsensor vooraan, met de sensoren naar de grond en D1 aan de linkerkant.
5. Monteer de batterijhouder, zonder cellen.

---

## ⚡ Elektronica

Volg het blad *Final* van het [elektrisch schema](../technische%20tekeningen/elektronisch/readme.md).

<p align="center">
  <img src="https://github.com/user-attachments/assets/d87665f3-6f32-48ce-aba8-8054c6f9d28d" alt="Elektrisch schema van de LineFollower" width="800">
</p>

### Stap 3 – Plaats de elektronica

1. Soldeer de Arduino Nano, DRV8833 en HC-08 op het protobord.
2. Monteer de aan/uit-schakelaar en de start/stop-knop.

### Stap 4 – Sluit de voeding aan

1. Verbind de twee cellen van de batterijhouder in serie.
2. Verbind de min van de batterij via de aan/uit-schakelaar met GND.
3. Verbind de plus van de batterij met VIN van de Nano en VCC van de DRV8833.
4. Verbind alle GND-punten met elkaar.

### Stap 5 – Sluit de motordriver en motoren aan

| DRV8833 | Aansluiten op |
| :---: | --- |
| IN1 | Nano D5 |
| IN2 | Nano D6 |
| IN3 | Nano D10 |
| IN4 | Nano D11 |
| EEP | Nano 5V |
| ULT | Nano D4, en via 10 kΩ naar 5V |
| OUT1 | Rechtermotor + |
| OUT2 | Rechtermotor − |
| OUT3 | Linkermotor + |
| OUT4 | Linkermotor − |

### Stap 6 – Sluit de lijnsensor aan

| Lijnsensor | Aansluiten op |
| :---: | --- |
| VCC | Nano 5V |
| GND | GND |
| IR | Nano D7 |
| D1 – D8 | Nano A0 – A7, in dezelfde volgorde |

### Stap 7 – Sluit de Bluetoothmodule aan

| HC-08 | Aansluiten op |
| :---: | --- |
| VCC | Nano 3V3 |
| GND | GND |
| TXD | Nano D0 (RX) |
| RXD | Knooppunt van de spanningsdeler |

```text
Nano D1 ──[ 1 kΩ ]──┬──[ 2 kΩ ]── GND
                    │
                HC-08 RXD
```

### Stap 8 – Sluit de start/stop-knop aan

1. Verbind de ene kant van de knop met 5V.
2. Verbind de andere kant met D2.
3. Verbind D2 via 10 kΩ met GND.

### Stap 9 – Controleer de voeding

> [!WARNING]
> Let op de polariteit van de Li-ion-cellen.

1. Controleer alle verbindingen op kortsluiting met een multimeter.
2. Plaats de opgeladen cellen.
3. Zet de schakelaar aan en meet 6,0 tot 8,4 V tussen VIN en GND.
4. Zet de schakelaar uit.

---

## 💻 Software

### Stap 10 – Compileer de code

1. Installeer de [Arduino IDE](https://www.arduino.cc/en/software).
2. Download deze repository via **Code → Download ZIP** en pak het bestand uit.
3. Maak een map `Linefollower_aangepast`.
4. Kopieer `Linefollower_aangepast.ino` en `EEPROMAnything.h` uit [`code/finaal`](../code/finaal) naar die map.
5. Open `Linefollower_aangepast.ino` in de Arduino IDE.
6. Kies **Tools → Board → Arduino AVR Boards → Arduino Nano**.
7. Kies **Tools → Processor → ATmega328P**.
8. Klik op **Verify**.

### Stap 11 – Upload de code

> [!IMPORTANT]
> Koppel D0 en D1 los vóór het uploaden.

1. Zet de aan/uit-schakelaar uit.
2. Koppel de draden op D0 en D1 los.
3. Sluit de Nano met de USB-kabel aan op de computer.
4. Kies de juiste poort via **Tools → Port**.
5. Klik op **Upload**.
6. Koppel de USB-kabel los en sluit D0 en D1 weer aan.

> [!TIP]
> Uploaden mislukt? Kies **Processor → ATmega328P (Old Bootloader)**. Geen poort zichtbaar? Installeer de CH340-driver.

---

## 🏁 Instellen en testen

### Stap 12 – Stel de parameters in

1. Zet de robot aan en wacht op 3 korte flitsen van de led.
2. Installeer de app **Serial Bluetooth Terminal**.
3. Verbind met de HC-08 (Bluetooth LE) en stel **Newline** in als regeleinde.
4. Stuur deze commando's een voor een, in deze volgorde:

```text
set cycle 400
set kp 1.5
set ki 0.1
set kd 0.5
set power 100
set diff 0.2
```

### Stap 13 – Kalibreer en test

1. Zet de volledige sensorbalk boven wit en stuur `calibrate white`.
2. Zet de volledige sensorbalk boven zwart en stuur `calibrate black`.
3. Hou de robot met de wielen vrij boven de lijn en stuur `run on`.
4. Draait een wiel achteruit bij een gecentreerde lijn, wissel dan de twee draden van die motor.
5. Stuur `run off`.
6. Zet de robot op de lijn en stuur `run on`.

✅ **Klaar!** Meer over de bediening staat in de [gebruiksaanwijzing](../gebruiksaanwijzing/readme.md).
