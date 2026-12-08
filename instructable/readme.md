Instructable LineFollower
Stap 1: bestel de componenten
1.  Bestel alle componenten uit de bill of materials.
2.  Voorzie in totaal 2 × 18650-cel.
3.  Voorzie in totaal 2 × weerstand 10 kΩ, 1 × 1 kΩ en 1 × 2 kΩ.
4.  Voorzie montagedraad, soldeertin en een USB-kabel voor de Arduino Nano.
5.  Neem het elektrisch schema (blad Final) bij de hand.
Stap 2: monteer het chassis
1.  Schroef de motoren met de motorhouders onder het protobord (8 × 12 cm).
2.  Duw de wielen op de motorassen.
3.  Monteer het steunwiel onder het protobord.
4.  Monteer de lijnsensor vooraan, met de sensoren naar de grond en D1 aan de linkerkant.
5.  Monteer de batterijhouder, zonder cellen.
Stap 3: plaats de elektronica
1.  Soldeer de Arduino Nano, DRV8833 en HC-08 op het protobord.
2.  Monteer de aan/uit-schakelaar en de start/stop-knop.
Stap 4: sluit de voeding aan
1.  Verbind de twee cellen van de batterijhouder in serie.
2.  Verbind de min van de batterij via de aan/uit-schakelaar met GND.
3.  Verbind de plus van de batterij met VIN van de Nano en VCC van de DRV8833.
4.  Verbind alle GND-punten met elkaar.
Stap 5: sluit de motordriver en motoren aan
DRV8833
Aansluiten op
IN1
Nano D5
IN2
Nano D6
IN3
Nano D10
IN4
Nano D11
EEP
Nano 5V
ULT
Nano D4, en via 10 kΩ naar 5V
OUT1
Rechtermotor +
OUT2
Rechtermotor −
OUT3
Linkermotor +
OUT4
Linkermotor −
Stap 6: sluit de lijnsensor aan
Lijnsensor
Aansluiten op
VCC
Nano 5V
GND
GND
IR
Nano D7
D1 t/m D8
Nano A0 t/m A7, in dezelfde volgorde
Stap 7: sluit de Bluetoothmodule aan
HC-08
Aansluiten op
VCC
Nano 3V3
GND
GND
TXD
Nano D0 (RX)
RXD
Knooppunt van de spanningsdeler: Nano D1 → 1 kΩ → knooppunt → 2 kΩ → GND
Stap 8: sluit de start/stop-knop aan
1.  Verbind de ene kant van de knop met 5V.
2.  Verbind de andere kant met D2.
3.  Verbind D2 via 10 kΩ met GND.
Stap 9: controleer de voeding
1.  Controleer alle verbindingen op kortsluiting met een multimeter.
2.  Plaats de opgeladen cellen met de juiste polariteit.
3.  Zet de schakelaar aan en meet 6,0 tot 8,4 V tussen VIN en GND.
4.  Zet de schakelaar uit.
Stap 10: compileer de code
1.  Installeer de Arduino IDE.
2.  Download de repository via Code → Download ZIP en pak het bestand uit.
3.  Maak een map Linefollower_aangepast.
4.  Kopieer Linefollower_aangepast.ino en EEPROMAnything.h uit code/finaal naar die map.
5.  Open Linefollower_aangepast.ino in de Arduino IDE.
6.  Kies Tools → Board → Arduino AVR Boards → Arduino Nano.
7.  Kies Tools → Processor → ATmega328P.
8.  Klik op Verify.
Stap 11: upload de code
1.  Zet de aan/uit-schakelaar uit.
2.  Koppel de draden op D0 en D1 los.
3.  Sluit de Nano met de USB-kabel aan op de computer.
4.  Kies de juiste poort via Tools → Port.
5.  Klik op Upload.
6.  Mislukt het uploaden, kies dan Processor → ATmega328P (Old Bootloader) en upload opnieuw. Verschijnt er geen poort, installeer dan de CH340-driver.
7.  Koppel de USB-kabel los en sluit D0 en D1 weer aan.
Stap 12: stel de parameters in
1.  Zet de robot aan en wacht op 3 korte flitsen van de led.
2.  Installeer de app Serial Bluetooth Terminal.
3.  Verbind in de app met de HC-08 (Bluetooth LE) en stel Newline in als regeleinde.
4.  Stuur deze commando's een voor een, in deze volgorde:
set cycle 400
set kp 1.5
set ki 0.1
set kd 0.5
set power 100
set diff 0.2
Stap 13: kalibreer en test
1.  Zet de volledige sensorbalk boven wit en stuur calibrate white.
2.  Zet de volledige sensorbalk boven zwart en stuur calibrate black.
3.  Hou de robot met de wielen vrij boven de lijn en stuur run on.
4.  Draait een wiel achteruit bij een gecentreerde lijn, wissel dan de twee draden van die motor.
5.  Stuur run off.
6.  Zet de robot op de lijn en stuur run on.
