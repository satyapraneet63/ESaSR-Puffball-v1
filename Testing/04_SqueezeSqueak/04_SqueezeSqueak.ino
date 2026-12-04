// Squeeze the fabric -> the piezo squeaks.
//
// Wiring:
//   Fabric sensor (unchanged): 5V ── fabric ── A0 ── 1.5M ── GND   (+ optional 47–100nF A0 to GND)
//   Piezo:  pin 9 ── 100Ω ── piezo red      piezo black ── GND
//   (pin 9 is free: pumps are on 5/6, valves on 10–13)
//
// LED matrix (Uno R4 WiFi only): squeeze strength as a bar filling left to right.
//   Thin bar (middle 4 rows) = released, full-height bar = squeezed.
//   The single dot on the top row marks the ON threshold.

#include "Arduino_LED_Matrix.h"

const int SENSOR_PIN = A0;
const int PIEZO_PIN  = 9;

const int ON_THRESHOLD  = 150;   // from the draped-over-fist test
const int OFF_THRESHOLD = 50;

// Squeak: a rising chirp, repeated while squeezed
const int CHIRP_START_HZ = 1800;
const int CHIRP_END_HZ   = 4200;
const int CHIRP_STEP_HZ  = 300;
const unsigned long STEP_MS  = 20;   // one step per loop (each loop is ~20 ms) -> ~160 ms squeak
const unsigned long PAUSE_MS = 120;  // gap between squeaks

// Bar scale: REST reads as empty, FULL as all 12 columns lit
const int BAR_REST = 60;    // resting reading
const int BAR_FULL = 600;   // just above the ~540 over-the-fist squeeze

ArduinoLEDMatrix matrix;
uint8_t frame[8][12];
int lastCols = -1;
bool lastSqueezed = false;

bool squeezed = false;
int  chirpHz = 0;                    // 0 = paused between squeaks
unsigned long lastStep = 0;

// Average over exactly one 50 Hz mains cycle (20 ms) so the hum cancels out
int readSensor() {
  const int N = 20;
  long sum = 0;
  analogRead(SENSOR_PIN);            // throwaway read for the high-impedance input
  for (int i = 0; i < N; i++) {
    sum += analogRead(SENSOR_PIN);
    delayMicroseconds(1000 - 100);   // ~1 ms per sample incl. conversion time
  }
  return sum / N;
}

void updateSqueak(unsigned long now) {
  if (!squeezed) {
    noTone(PIEZO_PIN);
    chirpHz = 0;
    return;
  }
  if (chirpHz == 0) {                              // paused: wait, then start a new chirp
    if (now - lastStep >= PAUSE_MS) {
      chirpHz = CHIRP_START_HZ;
      tone(PIEZO_PIN, chirpHz);
      lastStep = now;
    }
  } else if (now - lastStep >= STEP_MS) {          // chirping: step the pitch up
    chirpHz += CHIRP_STEP_HZ;
    if (chirpHz > CHIRP_END_HZ) {
      noTone(PIEZO_PIN);
      chirpHz = 0;
    } else {
      tone(PIEZO_PIN, chirpHz);
    }
    lastStep = now;
  }
}

int toCols(int value) {
  return constrain((int)map(value, BAR_REST, BAR_FULL, 0, 12), 0, 12);
}

void updateMatrix(int value) {
  int cols = toCols(value);
  if (cols == lastCols && squeezed == lastSqueezed) return;   // redraw only on change
  lastCols = cols;
  lastSqueezed = squeezed;

  int top    = squeezed ? 0 : 2;
  int bottom = squeezed ? 7 : 5;
  for (int r = 0; r < 8; r++)
    for (int c = 0; c < 12; c++)
      frame[r][c] = (c < cols && r >= top && r <= bottom) ? 1 : 0;

  int marker = constrain(toCols(ON_THRESHOLD), 1, 12) - 1;    // ON threshold dot
  frame[0][marker] = 1;

  matrix.renderBitmap(frame, 8, 12);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIEZO_PIN, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  matrix.begin();
}

void loop() {
  int value = readSensor();          // takes ~20 ms
  unsigned long now = millis();

  if (!squeezed && value > ON_THRESHOLD)  squeezed = true;
  if (squeezed  && value < OFF_THRESHOLD) squeezed = false;

  digitalWrite(LED_BUILTIN, squeezed);
  updateSqueak(now);
  updateMatrix(value);

  // Same format as before, so squeeze_logger.py still works
  Serial.print("raw:");      Serial.print(value);
  Serial.print(" smooth:");  Serial.print(value);
  Serial.print(" on:");      Serial.print(ON_THRESHOLD);
  Serial.print(" off:");     Serial.print(OFF_THRESHOLD);
  Serial.print(" state:");   Serial.println(squeezed ? 900 : 100);
}
