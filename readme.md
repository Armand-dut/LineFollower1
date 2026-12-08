# LineFollower1

Een autonome Arduino-gebaseerde line follower die een donker lijn­spoor volgt met behulp van acht infraroodsensoren. De robot gebruikt een PID-regelaar om het motorsignaal aan te passen en kan via een draadloze HC-08 Bluetoothverbinding worden bestuurd en ingesteld.

![LineFollower1](images/empty.png)

## Specificaties

| Onderdeel | Specificatie |
|---|---|
| Microcontroller | Arduino Nano |
| Motoren | 2 × Aslong JGA12-N20 DC-transmissiemotoren, 6 V, 500 RPM |
| Motorsturing | DRV8833 H-brug |
| Sensoren | 8 × IR-lijnvolgsensoren |
| Voeding | 2 × 18650 Li-ion-cellen |
| Draadloze communicatie | HC-08 Bluetooth 4.0 BLE-module |
| Programmeertaal | C++ / Arduino |
| Besturingsprincipe | PID-regeling met kalibratie van zwarte en witte oppervlakken |
| Gewicht | Nog in te vullen |
| Snelheid | Afhankelijk van motorvoeding, PID-instellingen en parcours |

## Onderdelen

De volledige onderdelenlijst met aantallen en geschatte kosten staat in [`bill of materials/readme.md`](bill%20of%20materials/readme.md).

Belangrijkste onderdelen:

- Arduino Nano
- DRV8833 motorsturing
- 8-voudige IR-lijnsensor
- 2 × GA12-N20-motoren
- 2 × 18650-batterijen en batterijhouder
- HC-08 Bluetooth-module
- Start-/stopknop, PCB, motorhouders, wielen en bevestigingsmateriaal

## Werking

1. De acht IR-sensoren meten het onderscheid tussen lijn en ondergrond.
2. De firmware normaliseert de meetwaarden met behulp van eerder opgeslagen zwarte en witte kalibratiewaarden.
3. De lijnpositie wordt berekend en wordt gebruikt als foutwaarde voor de PID-regelaar.
4. De motoren krijgen apart een PWM-signaal, zodat de robot richting aanpassingen maakt tijdens het rijden.
5. Parameters kunnen via de Arduino Serial Monitor worden aangepast en worden opgeslagen in het EEPROM.

## Bedienen

Upload [`code/finaal/Linefollower_aangepast.ino`](code/finaal/Linefollower_aangepast.ino) samen met [`EEPROMAnything.h`](code/finaal/EEPROMAnything.h) naar een Arduino Nano.

Open daarna de Serial Monitor met een baudrate van 9600 en gebruik onder andere:

```text
set kp 1.5
set ki 0.1
set kd 0.5
set power 100
set diff 0.2
set cycle 400
calibrate white
calibrate black
debug
run on
run off
```

Meer informatie over LED-indicatie, kalibratie, start/stop, Bluetooth en probleemoplossing staat in [`gebruiksaanwijzing/readme.md`](gebruiksaanwijzing/readme.md).

## Repositorystructuur

- [`code/basis`](code/basis) — basisprogramma voor EEPROM-instellingen, Serial Monitor en LED-indicatie
- [`code/finaal`](code/finaal) — finale line-followercode met PID-regeling
- [`code/proof of concepts`](code/proof%20of%20concepts) — individuele testen van hardware en functies
- [`bill of materials`](bill%20of%20materials) — onderdelenlijst en kosten
- [`datasheets`](datasheets) — datasheets van gebruikte componenten
- [`technische tekeningen`](technische%20tekeningen) — mechanische en elektronische tekeningen
- [`gebruiksaanwijzing`](gebruiksaanwijzing) — montage-, bedienings- en kalibratiehandleiding
- [`parcours`](parcours) — test- en parcoursdocumenten
- [`images`](images) — afbeeldingen van het project

## Voorbeeldparcours

Voorbeeld-, test- en parcoursdocumenten zijn beschikbaar in [`parcours`](parcours).

## Veiligheid

- Test de motoren eerst los van de grond.
- Hou rekening met bewegende delen en draaiende wielen.
- Controleer polariteit en bedrading voor het inschakelen van de voeding.
- Gebruik uitsluitend een geschikte oplader voor 18650 Li-ion-cellen.
- Schakel uit en verwijder de voeding wanneer de robot wordt aangepast.

## Bronnen

Dit project is gebaseerd op het template [`zatalian/LineFollower`](https://github.com/zatalian/LineFollower).
