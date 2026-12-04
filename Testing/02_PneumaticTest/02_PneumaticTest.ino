// PneumaticTest.ino — standalone hardware check for 4 valves + 2 pumps
// Runs once after reset (or send 'g' in Serial Monitor to run again).
// Serial Monitor: 115200 baud. Watch the printed instruction for each stage.

const int VALVE_PINS[] = {13, 12, 11, 10};
const int NUM_VALVES = 4;

const int INFLATE_PUMP = 6;   // MOSFET gate, PWM
const int DEFLATE_PUMP = 5;   // MOSFET gate, PWM
const int PUMP_SPEED   = 230; // ~4.5 V average from 5 V

const unsigned long CLICK_MS = 500;   // valve on/off time in stage 1
const unsigned long PUMP_MS  = 2000;  // pump run time in stages 2 and 3

void allOff() {
  analogWrite(INFLATE_PUMP, 0);
  analogWrite(DEFLATE_PUMP, 0);
  for (int i = 0; i < NUM_VALVES; i++) digitalWrite(VALVE_PINS[i], LOW);
}

void runPump(int pin, const char* name) {
  Serial.print("    "); Serial.print(name); Serial.println(" pump ON");
  analogWrite(pin, PUMP_SPEED);
  delay(PUMP_MS);
  analogWrite(pin, 0);
  Serial.print("    "); Serial.print(name); Serial.println(" pump OFF");
  delay(500);
}

void runTest() {
  allOff();
  Serial.println("\n===== PNEUMATIC TEST START =====");

  // Stage 1: valves only, listen for a click from each
  Serial.println("\n[1] Valves only - expect one click per valve, in order 1-4");
  for (int i = 0; i < NUM_VALVES; i++) {
    Serial.print("  Valve "); Serial.print(i + 1);
    Serial.print(" (pin "); Serial.print(VALVE_PINS[i]); Serial.println(") ON");
    digitalWrite(VALVE_PINS[i], HIGH);
    delay(CLICK_MS);
    digitalWrite(VALVE_PINS[i], LOW);
    delay(CLICK_MS);
  }

  // Stage 2: pumps only, short bursts (all valves unpowered)
  Serial.println("\n[2] Pumps only - each should spin for 2 s");
  runPump(INFLATE_PUMP, "Inflate");
  runPump(DEFLATE_PUMP, "Deflate");

  // Stage 3: valve + pump together, finds which valve state = inflate side
  Serial.println("\n[3] Valve + pump - put a finger over each leg port as it runs");
  for (int i = 0; i < NUM_VALVES; i++) {
    Serial.print("\n  Valve "); Serial.print(i + 1); Serial.println(":");

    Serial.println("   a) valve OFF, inflate pump - air OUT of leg port?");
    runPump(INFLATE_PUMP, "Inflate");

    Serial.println("   b) valve ON,  inflate pump - air OUT of leg port?");
    digitalWrite(VALVE_PINS[i], HIGH);
    delay(30);
    runPump(INFLATE_PUMP, "Inflate");
    digitalWrite(VALVE_PINS[i], LOW);

    Serial.println("   c) valve OFF, deflate pump - SUCTION at leg port?");
    runPump(DEFLATE_PUMP, "Deflate");

    Serial.println("   d) valve ON,  deflate pump - SUCTION at leg port?");
    digitalWrite(VALVE_PINS[i], HIGH);
    delay(30);
    runPump(DEFLATE_PUMP, "Deflate");
    digitalWrite(VALVE_PINS[i], LOW);
  }

  allOff();
  Serial.println("\n===== TEST DONE - send 'g' to run again =====");
  Serial.println("If air came out at (b) and suction at (c): POWERED_IS_INFLATE = true");
  Serial.println("If air came out at (a) and suction at (d): POWERED_IS_INFLATE = false");
}

void setup() {
  for (int i = 0; i < NUM_VALVES; i++) pinMode(VALVE_PINS[i], OUTPUT);
  pinMode(INFLATE_PUMP, OUTPUT);
  pinMode(DEFLATE_PUMP, OUTPUT);
  allOff();

  Serial.begin(115200);
  delay(2000);   // time to open the Serial Monitor
  runTest();
}

void loop() {
  if (Serial.available() && Serial.read() == 'g') runTest();
}
