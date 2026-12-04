// ---------- Valves ----------
const int valvePins[] = { 13, 12, 11, 10 };
const int NUM_VALVES = 4;
const bool POWERED_IS_INFLATE = true;  // set from the test

// ---------- Pumps (DFRobot dual H-bridge) ----------
const int INFLATE_EN = 5, INFLATE_DIR = 4;  // E1, M1
const int DEFLATE_EN = 6, DEFLATE_DIR = 7;  // E2, M2
const int PUMP_SPEED = 255;

const unsigned long VALVE_SETTLE = 30;

void pumpOn(int en) {
  analogWrite(en, PUMP_SPEED);
}
void pumpOff(int en) {
  analogWrite(en, 0);
}

void setLeg(int leg, bool inflate) {
  digitalWrite(valvePins[leg], (inflate == POWERED_IS_INFLATE) ? HIGH : LOW);
}

// Put each leg on the inflate or deflate side, run the needed pumps, then stop.
void move(const bool inflate[], unsigned long duration) {
  bool anyIn = false, anyOut = false;
  for (int i = 0; i < NUM_VALVES; i++) {
    setLeg(i, inflate[i]);
    if (inflate[i]) anyIn = true;
    else anyOut = true;
  }
  delay(VALVE_SETTLE);
  if (anyIn) pumpOn(INFLATE_EN);  // never dead-head a pump
  if (anyOut) pumpOn(DEFLATE_EN);
  delay(duration);
  pumpOff(INFLATE_EN);
  pumpOff(DEFLATE_EN);
}

void setup() {
  for (int i = 0; i < NUM_VALVES; i++) pinMode(valvePins[i], OUTPUT);
  pinMode(INFLATE_EN, OUTPUT);
  pinMode(INFLATE_DIR, OUTPUT);
  pinMode(DEFLATE_EN, OUTPUT);
  pinMode(DEFLATE_DIR, OUTPUT);
  pumpOff(INFLATE_EN);
  pumpOff(DEFLATE_EN);
  digitalWrite(INFLATE_DIR, HIGH);
  digitalWrite(DEFLATE_DIR, HIGH);

  const bool allDeflate[NUM_VALVES] = { false, false, false, false };
  move(allDeflate, 2000);  // start from a known, empty state
}

void loop() {
  // Alternating diagonal pairs; edit the patterns to change the gait
  const bool phaseA[NUM_VALVES] = { true, false, true, false };
  const bool phaseB[NUM_VALVES] = { false, true, false, true };

  move(phaseA, 2000);
  delay(500);
  move(phaseB, 2000);
  delay(500);
}