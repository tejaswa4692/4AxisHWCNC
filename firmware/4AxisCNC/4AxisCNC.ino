// THis is just a custom strter firmware, i will be making a custom fork of GRBL for this

const uint8_t STEP_PIN[4] = {2, 3, 4, 12};
const uint8_t DIR_PIN[4]  = {5, 6, 7, 13};
const uint8_t EN_PIN   = 8;
const uint8_t WIRE_PIN = 11;

// 200 steps * 16 microsteps / 8mm lead = 400. Change to match your setup.
float stepsPerMM[4] = {400, 400, 400, 400};

long  posSteps[4] = {0, 0, 0, 0};
float feed = 120.0;          // mm/min, wire speed through the foam
bool  absMode = true;
const unsigned long MIN_INTERVAL_US = 300;  // caps max step rate (~3.3k steps/s)

void setup() {
  Serial.begin(115200);
  for (uint8_t i = 0; i < 4; i++) {
    pinMode(STEP_PIN[i], OUTPUT);
    pinMode(DIR_PIN[i], OUTPUT);
  }
  pinMode(EN_PIN, OUTPUT);
  digitalWrite(EN_PIN, LOW);
  pinMode(WIRE_PIN, OUTPUT);
  analogWrite(WIRE_PIN, 0);
  Serial.println(F("HotWire 4-axis ready"));
}

void moveTo(const float target[4]) {
  long tgt[4], delta[4];
  long maxSteps = 0;
  float mm[4];

  for (uint8_t i = 0; i < 4; i++) {
    tgt[i] = lround(target[i] * stepsPerMM[i]);
    long d = tgt[i] - posSteps[i];
    mm[i] = (float)d / stepsPerMM[i];
    digitalWrite(DIR_PIN[i], d >= 0 ? HIGH : LOW);
    delta[i] = labs(d);
    if (delta[i] > maxSteps) maxSteps = delta[i];
  }
  if (maxSteps == 0) return;

  // Wire speed = speed of the longer tower path
  float leftLen  = hypot(mm[0], mm[1]);
  float rightLen = hypot(mm[2], mm[3]);
  float dist = max(leftLen, rightLen);
  float seconds = dist / (feed / 60.0);
  unsigned long interval = (unsigned long)(seconds * 1e6 / maxSteps);
  if (interval < MIN_INTERVAL_US) interval = MIN_INTERVAL_US;

  long err[4] = {0, 0, 0, 0};
  unsigned long next = micros();

  for (long s = 0; s < maxSteps; s++) {
    uint8_t fire = 0;
    for (uint8_t i = 0; i < 4; i++) {
      err[i] += delta[i];
      if (err[i] >= maxSteps) { err[i] -= maxSteps; fire |= (1 << i); }
    }
    for (uint8_t i = 0; i < 4; i++) if (fire & (1 << i)) digitalWrite(STEP_PIN[i], HIGH);
    delayMicroseconds(3);   // A4988 needs >=1us pulse
    for (uint8_t i = 0; i < 4; i++) if (fire & (1 << i)) digitalWrite(STEP_PIN[i], LOW);

    next += interval;
    while ((long)(micros() - next) < 0) { }  // wait without drift
  }
  for (uint8_t i = 0; i < 4; i++) posSteps[i] = tgt[i];
}

// Pull the number after a letter, e.g. getVal('X', line, &found)
float getVal(char c, const char* line, bool* found) {
  const char* p = strchr(line, c);
  *found = (p != NULL);
  return p ? atof(p + 1) : 0;
}

void handleLine(char* line) {
  for (char* p = line; *p; p++) *p = toupper(*p);
  bool f;

  float g = getVal('G', line, &f);
  if (f) {
    int code = (int)g;
    if (code == 90) absMode = true;
    else if (code == 91) absMode = false;
    else if (code == 92) {            // set current position
      const char ax[4] = {'X', 'Y', 'Z', 'A'};
      for (uint8_t i = 0; i < 4; i++) {
        float v = getVal(ax[i], line, &f);
        if (f) posSteps[i] = lround(v * stepsPerMM[i]);
      }
    } else if (code == 0 || code == 1) {
      float fv = getVal('F', line, &f);
      if (f && fv > 0) feed = fv;
      const char ax[4] = {'X', 'Y', 'Z', 'A'};
      float target[4];
      for (uint8_t i = 0; i < 4; i++) {
        float cur = (float)posSteps[i] / stepsPerMM[i];
        float v = getVal(ax[i], line, &f);
        target[i] = f ? (absMode ? v : cur + v) : cur;
      }
      moveTo(target);
    }
  }

  float m = getVal('M', line, &f);
  if (f) {
    if ((int)m == 3) {
      float s = getVal('S', line, &f);
      analogWrite(WIRE_PIN, constrain((int)s, 0, 255));
    } else if ((int)m == 5) {
      analogWrite(WIRE_PIN, 0);
    }
  }
  Serial.println(F("ok"));
}

void loop() {
  static char buf[64];
  static uint8_t n = 0;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (n) { buf[n] = 0; handleLine(buf); n = 0; }
    } else if (n < sizeof(buf) - 1) {
      buf[n++] = c;
    }
  }
}