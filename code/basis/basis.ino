#include <Arduino.h>
#include <EEPROM.h>
#include <SerialCommands.h>
#include <stdlib.h>
#include <string.h>

// Basisprogramma voor Arduino Nano/Uno.
// D0/D1 kunnen door de HC-08 of de USB-serieelinterface gebruikt worden.

const uint8_t STATUS_LED_PIN = LED_BUILTIN;
const uint8_t START_STOP_BUTTON_PIN = 2;  // Nano/Uno: externe interrupt INT0
const uint32_t DEFAULT_CYCLE_MS = 500;
const uint32_t MIN_CYCLE_MS = 20;
const uint32_t MAX_CYCLE_MS = 60000;
const uint16_t SETTINGS_MAGIC = 0x4C46;
const uint8_t SETTINGS_VERSION = 1;
const uint16_t BUTTON_DEBOUNCE_MS = 50;

struct PersistentSettings {
  uint16_t magic;
  uint8_t version;
  uint32_t cycleMs;
  uint8_t debugEnabled;
};

PersistentSettings settings;
bool running = false;  // Start veilig uit; run-status wordt niet opgeslagen.
bool ledState = false;
uint32_t lastCycleMs = 0;
volatile bool buttonEvent = false;
uint32_t lastButtonMs = 0;

void commandSet(SerialCommands* sender);
void commandStart(SerialCommands* sender);
void commandStop(SerialCommands* sender);
void commandStatus(SerialCommands* sender);
void commandHelp(SerialCommands* sender);

SerialCommand setCommand("set", commandSet);
SerialCommand startCommand("start", commandStart);
SerialCommand stopCommand("stop", commandStop);
SerialCommand statusCommand("status", commandStatus);
SerialCommand helpCommand("help", commandHelp);
SerialCommand* commandList[] = {
  &setCommand, &startCommand, &stopCommand, &statusCommand, &helpCommand, NULL
};
SerialCommands serialCommands(&Serial, commandList, NULL);

void buttonInterrupt() {
  // Houd de ISR kort: geen Serial, EEPROM of timingfuncties hier.
  buttonEvent = true;
}

void saveSettings() {
  settings.magic = SETTINGS_MAGIC;
  settings.version = SETTINGS_VERSION;
  EEPROM.put(0, settings);
}

void loadSettings() {
  EEPROM.get(0, settings);
  if (settings.magic != SETTINGS_MAGIC ||
      settings.version != SETTINGS_VERSION ||
      settings.cycleMs < MIN_CYCLE_MS ||
      settings.cycleMs > MAX_CYCLE_MS ||
      settings.debugEnabled > 1) {
    settings.magic = SETTINGS_MAGIC;
    settings.version = SETTINGS_VERSION;
    settings.cycleMs = DEFAULT_CYCLE_MS;
    settings.debugEnabled = 0;
    saveSettings();
  }
}

void setRunning(bool shouldRun) {
  running = shouldRun;
  lastCycleMs = millis();
  ledState = false;
  digitalWrite(STATUS_LED_PIN, LOW);
  Serial.println(running ? F("OK: gestart") : F("OK: gestopt"));
}

void commandSet(SerialCommands* sender) {
  char* parameter = sender->Next();
  char* value = sender->Next();
  if (parameter == NULL || value == NULL) {
    sender->GetSerial()->println(F("Gebruik: set <cycle|debug> <waarde>"));
    return;
  }

  if (strcmp(parameter, "cycle") == 0) {
    char* end = NULL;
    unsigned long newCycle = strtoul(value, &end, 10);
    if (value == end || *end != '\0' || newCycle < MIN_CYCLE_MS ||
        newCycle > MAX_CYCLE_MS) {
      sender->GetSerial()->println(F("FOUT: cycle moet 20..60000 ms zijn"));
      return;
    }
    settings.cycleMs = (uint32_t)newCycle;
    saveSettings();
    sender->GetSerial()->print(F("OK: cycle = "));
    sender->GetSerial()->print(settings.cycleMs);
    sender->GetSerial()->println(F(" ms (opgeslagen)"));
  } else if (strcmp(parameter, "debug") == 0) {
    if (strcmp(value, "on") == 0) {
      settings.debugEnabled = 1;
    } else if (strcmp(value, "off") == 0) {
      settings.debugEnabled = 0;
    } else {
      sender->GetSerial()->println(F("FOUT: gebruik set debug on|off"));
      return;
    }
    saveSettings();
    sender->GetSerial()->print(F("OK: debug "));
    sender->print(settings.debugEnabled ? F("aan") : F("uit"));
    sender->println(F(" (opgeslagen)"));
  } else {
    sender->GetSerial()->println(F("Onbekende parameter; gebruik cycle of debug"));
  }
}

void commandStart(SerialCommands* sender) {
  (void)sender;
  setRunning(true);
}

void commandStop(SerialCommands* sender) {
  (void)sender;
  setRunning(false);
}

void commandStatus(SerialCommands* sender) {
  Stream* output = sender->GetSerial();
  output->print(F("run="));
  output->print(running ? F("on") : F("off"));
  output->print(F(" cycle="));
  output->print(settings.cycleMs);
  output->print(F("ms debug="));
  output->println(settings.debugEnabled ? F("on") : F("off"));
}

void commandHelp(SerialCommands* sender) {
  Stream* output = sender->GetSerial();
  output->println(F("Commando's:"));
  output->println(F("  set cycle <20..60000>  cyclusduur in milliseconden"));
  output->println(F("  set debug <on|off>      debug-uitvoer instellen"));
  output->println(F("  start | stop            programma starten/stoppen"));
  output->println(F("  status | help"));
}

void setup() {
  pinMode(STATUS_LED_PIN, OUTPUT);
  digitalWrite(STATUS_LED_PIN, LOW);
  pinMode(START_STOP_BUTTON_PIN, INPUT_PULLUP);

  loadSettings();
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(START_STOP_BUTTON_PIN),
                  buttonInterrupt, FALLING);

  Serial.println(F("Basisprogramma gereed. Typ help."));
  Serial.println(F("Start is uit; druk D2-knop of stuur start."));
}

void loop() {
  serialCommands.ReadSerial();

  bool pressed = false;
  noInterrupts();
  if (buttonEvent) {
    buttonEvent = false;
    pressed = true;
  }
  interrupts();

  uint32_t now = millis();
  if (pressed && (uint32_t)(now - lastButtonMs) >= BUTTON_DEBOUNCE_MS) {
    lastButtonMs = now;
    setRunning(!running);
  }

  if (running && (uint32_t)(now - lastCycleMs) >= settings.cycleMs) {
    lastCycleMs = now;
    ledState = !ledState;
    digitalWrite(STATUS_LED_PIN, ledState ? HIGH : LOW);
    if (settings.debugEnabled) {
      Serial.print(F("cycle: LED "));
      Serial.println(ledState ? F("aan") : F("uit"));
    }
  }
}
