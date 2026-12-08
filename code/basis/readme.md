# Basisprogramma

Een Arduino Nano/Uno-template met instelbare cyclustijd, debug aan/uit, start/stop, EEPROM-opslag, een externe interruptknop en seriële communicatie. De ingebouwde LED knippert als voorbeeld; `cycle` bepaalt het interval tussen de LED-wisselingen.

## Benodigdheden en aansluiting

- Arduino Nano of Uno.
- Arduino-bibliotheek **SerialCommands** (Pedro Tiago Pereira), te installeren via Library Manager.
- Optioneel: HC-08 Bluetooth-module voor draadloze seriële communicatie.
- Optioneel: drukknop tussen D2 en GND. De interne pull-up is ingeschakeld; de interrupt reageert op indrukken.

De HC-08 gebruikt op de Nano de hardware-UART: module TXD naar D0/RX en module RXD naar D1/TX. Verlaag het 5V-TX-signaal naar het 3,3V RXD-niveau van de module met een spanningsdeler. De HC-08 en USB-serieelinterface gebruiken dezelfde UART: kies één verbinding tegelijk. Koppel de module zo nodig los tijdens uploaden. De voorbeeldsketch gebruikt 9600 baud.

## Seriële commando's

Verstuur commando's met newline (bijvoorbeeld de instelling `Newline` in de Serial Monitor):

| Commando | Betekenis |
| --- | --- |
| `set cycle 500` | Stel de cyclus in milliseconden in (20–60000); wordt opgeslagen in EEPROM. |
| `set debug on` / `set debug off` | Zet debug-uitvoer aan/uit; wordt opgeslagen in EEPROM. |
| `start` | Start het knipperen. |
| `stop` | Stopt het knipperen en zet de LED uit. |
| `status` | Toon de huidige instellingen en status. |
| `help` | Toon de commando's. |

Na opstarten staat het programma uit. Druk op de knop op D2 om te wisselen tussen starten en stoppen. De interrupt-service-routine registreert alleen het knop-event; de statuswijziging en uitvoer gebeuren veilig in `loop()`.

Instellingen worden bij eerste gebruik of bij ongeldige EEPROM-inhoud op standaardwaarden gezet (cyclus 500 ms, debug uit). De start/stop-status wordt bewust niet opgeslagen, zodat de LED na reset veilig uit blijft.
