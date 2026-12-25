// Arduino Nano 19-LED Heart
// Direct pin-to-LED wiring with mode switch on A5
// Short press: cycle lighting modes | 10-second hold: turn OFF / wake up

const int NUM_LEDS = 19;
const int ledPins[NUM_LEDS] = {
  2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13,
  A1, A2, A3, A4, A0, A6, A7
};

const int BUTTON_PIN = A5;

int currentMode = 0;
const int TOTAL_MODES = 5;
bool isOff = false;

bool lastButtonState = HIGH;
unsigned long buttonPressStart = 0;
bool longPressHandled = false;

unsigned long lastUpdate = 0;
int animStep = 0;
int fadeDir = 1;
int brightness = 0;

void setup() {
  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  handleButton();

  if (isOff) {
    setAll(LOW);
    return;
  }

  switch (currentMode) {
    case 0:
      modeAllOn();
      break;
    case 1:
      modeChase();
      break;
    case 2:
      modeHeartbeat();
      break;
    case 3:
      modeAlternate();
      break;
    case 4:
      modeSparkle();
      break;
  }
}

void handleButton() {
  bool reading = digitalRead(BUTTON_PIN);

  if (reading == LOW && lastButtonState == HIGH) {
    buttonPressStart = millis();
    longPressHandled = false;
  }

  // Long press (~10 seconds) to toggle power OFF / ON
  if (reading == LOW && !longPressHandled && (millis() - buttonPressStart >= 10000)) {
    isOff = !isOff;
    longPressHandled = true;
    animStep = 0;
  }

  // Short press to change mode
  if (reading == HIGH && lastButtonState == LOW && !longPressHandled) {
    if (millis() - buttonPressStart > 50) { // simple debounce
      if (isOff) {
        isOff = false;
      } else {
        currentMode = (currentMode + 1) % TOTAL_MODES;
        animStep = 0;
        setAll(LOW);
      }
    }
  }

  lastButtonState = reading;
}

void setAll(int state) {
  for (int i = 0; i < NUM_LEDS; i++) {
    digitalWrite(ledPins[i], state);
  }
}

// Mode 0: All LEDs steadily ON
void modeAllOn() {
  setAll(HIGH);
}

// Mode 1: Sequential chase around the heart
void modeChase() {
  if (millis() - lastUpdate >= 70) {
    lastUpdate = millis();
    setAll(LOW);
    digitalWrite(ledPins[animStep], HIGH);
    animStep = (animStep + 1) % NUM_LEDS;
  }
}

// Mode 2: Double-pulse heartbeat effect
void modeHeartbeat() {
  static const int intervals[] = {120, 120, 120, 600};
  static const bool states[]   = {HIGH, LOW, HIGH, LOW};

  if (millis() - lastUpdate >= intervals[animStep]) {
    lastUpdate = millis();
    setAll(states[animStep]);
    animStep = (animStep + 1) % 4;
  }
}

// Mode 3: Even / Odd alternating blink
void modeAlternate() {
  if (millis() - lastUpdate >= 250) {
    lastUpdate = millis();
    for (int i = 0; i < NUM_LEDS; i++) {
      digitalWrite(ledPins[i], ((i % 2) == animStep) ? HIGH : LOW);
    }
    animStep = 1 - animStep;
  }
}

// Mode 4: Random sparkle
void modeSparkle() {
  if (millis() - lastUpdate >= 100) {
    lastUpdate = millis();
    int idx = random(NUM_LEDS);
    digitalWrite(ledPins[idx], !digitalRead(ledPins[idx]));
  }
}
