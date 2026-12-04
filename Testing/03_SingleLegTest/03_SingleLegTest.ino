// SingleLegTest.ino — inflate/deflate ONE leg, with live timing control
// Serial Monitor: 115200 baud, line ending "No line ending"
//
//   i  inflate burst          d  deflate burst
//   c  auto cycle on/off      s  stop everything
//   +  pump time +100 ms      -  pump time -100 ms
//
// Start short. Silicone can burst if over-inflated.

const int VALVE_PIN    = 13;    // the valve your leg is on
const int INFLATE_PUMP = 6;     // MOSFET gate, PWM
const int DEFLATE_PUMP = 5;     // MOSFET gate, PWM
const int PUMP_SPEED   = 255;   // ~4.5 V average from 5 V

// From the 4-valve test: true if air came out at (b), false if at (a)
const bool POWERED_IS_INFLATE = false;

unsigned long pumpMs = 10000;           // starting burst length
const unsigned long PUMP_MS_MAX = 5000;
const unsigned long HOLD_MS = 1000;   // pause between inflate and deflate in cycle mode

bool cycling = false;

void pumpsOff() {
  analogWrite(INFLATE_PUMP, 0);
  analogWrite(DEFLATE_PUMP, 0);
}

void setInflateSide(bool inflate) {
  digitalWrite(VALVE_PIN, (inflate == POWERED_IS_INFLATE) ? HIGH : LOW);
}

void burst(bool inflate) {
  pumpsOff();
  setInflateSide(inflate);
  delay(30);                                   // let the valve switch
  analogWrite(inflate ? INFLATE_PUMP : DEFLATE_PUMP, PUMP_SPEED);
  Serial.print(inflate ? "Inflating " : "Deflating ");
  Serial.print(pumpMs); Serial.println(" ms");
  delay(pumpMs);
  pumpsOff();                                  // valve stays put: leg holds its state
}

void handleSerial() {
  if (!Serial.available()) return;
  char c = Serial.read();
  switch (c) {
    case 'i': cycling = false; burst(true);  break;
    case 'd': cycling = false; burst(false); break;
    case 'c':
      cycling = !cycling;
      Serial.println(cycling ? "Cycle ON" : "Cycle OFF");
      break;
    case 's':
      cycling = false; pumpsOff();
      Serial.println("Stopped (valve unchanged)");
      break;
    case 'v':
      digitalWrite(VALVE_PIN, LOW);
      Serial.println("valve change");
      break;
    case 'b':
      digitalWrite(VALVE_PIN, HIGH);
      Serial.println("valve change");
      break;
    case '+':
      if (pumpMs + 100 <= PUMP_MS_MAX) pumpMs += 100;
      Serial.print("Pump time: "); Serial.println(pumpMs);
      break;
    case '-':
      if (pumpMs > 100) pumpMs -= 100;
      Serial.print("Pump time: "); Serial.println(pumpMs);
      break;
  }
}

void setup() {
  pinMode(VALVE_PIN, OUTPUT);
  pinMode(INFLATE_PUMP, OUTPUT);
  pinMode(DEFLATE_PUMP, OUTPUT);
  pumpsOff();
  setInflateSide(false);   // start on the deflate side

  Serial.begin(115200);
  delay(1500);
  Serial.println("Single leg test: i/d burst, c cycle, s stop, +/- time");
  Serial.print("Pump time: "); Serial.println(pumpMs);
}

void loop() {
  handleSerial();
  if (cycling) {
    burst(true);
    delay(HOLD_MS);
    handleSerial();             // allow 's' or 'c' between halves
    if (!cycling) return;
    burst(false);
    delay(HOLD_MS);
  }
}
