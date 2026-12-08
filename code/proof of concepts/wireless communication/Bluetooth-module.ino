// De HC-08 gebruikt de hardware-UART van de Nano: RX, TX (D0 en D1).
// HC-08 TXD -> D0 (RX); HC-08 RXD <- D1 (TX) via spanningsdeler.
// Gebruik tijdens Bluetooth-tests geen USB-seriële monitor: die deelt deze UART.

const byte led1Pin = 9;  // Led 1: aan/uit
const byte led2Pin = 6;  // Led 2: helderheid via PWM
int led2Value = 128;
bool led1On = false;

void reply(const String &message) {
  // Eén uitvoerpad: de hardware-UART is rechtstreeks verbonden met de HC-08.
  Serial.println(message);
}

void setup() {
  pinMode(led1Pin, OUTPUT);
  pinMode(led2Pin, OUTPUT);
  digitalWrite(led1Pin, LOW);
  analogWrite(led2Pin, led2Value);

  // D0/D1 zijn hardware-Serial op de Nano en zijn hier gereserveerd voor de HC-08.
  Serial.begin(9600);
  reply("HC-08-ledregeling gereed.");
}

void loop() {
  if (!Serial.available()) {
    return;
  }

  String command = Serial.readStringUntil('\n');
  command.trim();

  if (command.equalsIgnoreCase("ON")) {
    led1On = true;
    digitalWrite(led1Pin, HIGH);
    reply("OK: led 1 AAN");
  } else if (command.equalsIgnoreCase("OFF")) {
    led1On = false;
    digitalWrite(led1Pin, LOW);
    reply("OK: led 1 UIT");
  } else if (command.startsWith("PWM ")) {
    String valueText = command.substring(4);
    valueText.trim();

    bool valid = valueText.length() > 0;
    for (unsigned int i = 0; i < valueText.length(); ++i) {
      if (!isDigit(valueText[i])) {
        valid = false;
        break;
      }
    }

    int value = valid ? valueText.toInt() : -1;
    if (valid && value >= 0 && value <= 255) {
      led2Value = value;
      analogWrite(led2Pin, led2Value);
      reply("OK: PWM led 2 = " + String(led2Value));
    } else {
      reply("FOUT: gebruik PWM 0..255");
    }
  } else if (command.equalsIgnoreCase("STATUS")) {
    reply(String("Led 1=") + (led1On ? "AAN" : "UIT") +
          ", PWM led 2=" + String(led2Value));
  } else {
    reply("FOUT: gebruik ON, OFF, PWM 0..255 of STATUS");
  }
}
