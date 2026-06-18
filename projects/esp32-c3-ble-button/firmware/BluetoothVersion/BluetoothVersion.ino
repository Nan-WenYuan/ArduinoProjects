#include <Arduino.h>
#include <HijelHID_BLEKeyboard.h>

const char *DEVICE_NAME = "CommandBlock";
const char *MANUFACTURER_NAME = "Local";

const int BUTTON_PIN = 4;
const int RGB_LED_PIN = 8;

const unsigned long DEBOUNCE_MS = 35;
const unsigned long DOUBLE_CLICK_MS = 450;
const unsigned long DOUBLE_CLICK_LED_MS = 350;
const unsigned long STATUS_PRINT_MS = 1000;

HijelHID_BLEKeyboard keyboard(DEVICE_NAME, MANUFACTURER_NAME, 100);

bool lastRawPressed = false;
bool stablePressed = false;
bool lastStablePressed = false;
bool rightAltHeld = false;
bool suppressAltUntilRelease = false;

unsigned long lastDebounceChange = 0;
unsigned long lastReleaseAt = 0;
unsigned long doubleClickLedUntil = 0;
unsigned long lastStatusPrint = 0;

void setLed(uint8_t red, uint8_t green, uint8_t blue) {
  rgbLedWrite(RGB_LED_PIN, red, green, blue);
}

void showInputLed() {
  if (doubleClickLedUntil != 0 && millis() < doubleClickLedUntil) {
    setLed(22, 0, 28);   // double click: purple
    return;
  }

  if (stablePressed) {
    setLed(0, 24, 0);   // pressed: green
  } else if (keyboard.isPaired()) {
    setLed(0, 0, 24);   // paired and released: blue
  } else {
    setLed(24, 0, 0);   // not paired: red
  }
}

void showNotReadyLed() {
  setLed(32, 0, 0);
}

void pressRightAlt() {
  if (!keyboard.isPaired()) {
    Serial.println("Cannot press Right Alt: BLE not paired");
    showNotReadyLed();
    return;
  }

  if (rightAltHeld) {
    return;
  }

  keyboard.press(KEY_RALT);
  rightAltHeld = true;
  Serial.println("Right Alt down");
}

void releaseRightAlt() {
  if (!rightAltHeld) {
    return;
  }

  keyboard.release(KEY_RALT);
  keyboard.releaseAll();
  rightAltHeld = false;
  Serial.println("Right Alt up");
}

void sendEnter() {
  if (!keyboard.isPaired()) {
    Serial.println("Cannot send Enter: BLE not paired");
    showNotReadyLed();
    return;
  }

  releaseRightAlt();
  keyboard.tap(KEY_RETURN);
  keyboard.releaseAll();
  Serial.println("Double click -> Enter");
  setLed(22, 0, 28);
  doubleClickLedUntil = millis() + DOUBLE_CLICK_LED_MS;
}

void handleButtonEdge() {
  showInputLed();

  if (stablePressed && !lastStablePressed) {
    Serial.println("Button pressed");

    unsigned long now = millis();
    if (lastReleaseAt != 0 && now - lastReleaseAt <= DOUBLE_CLICK_MS) {
      suppressAltUntilRelease = true;
      lastReleaseAt = 0;
      sendEnter();
    } else {
      suppressAltUntilRelease = false;
      pressRightAlt();
    }
  }

  if (!stablePressed && lastStablePressed) {
    Serial.println("Button released");
    if (suppressAltUntilRelease) {
      suppressAltUntilRelease = false;
    } else {
      releaseRightAlt();
      lastReleaseAt = millis();
    }
  }

  lastStablePressed = stablePressed;
}

void updateButton() {
  bool rawPressed = digitalRead(BUTTON_PIN) == LOW;
  unsigned long now = millis();

  if (doubleClickLedUntil != 0 && now >= doubleClickLedUntil) {
    doubleClickLedUntil = 0;
    showInputLed();
  }

  if (lastReleaseAt != 0 && now - lastReleaseAt > DOUBLE_CLICK_MS) {
    lastReleaseAt = 0;
  }

  if (rawPressed != lastRawPressed) {
    lastRawPressed = rawPressed;
    lastDebounceChange = now;
  }

  if (now - lastDebounceChange >= DEBOUNCE_MS && stablePressed != rawPressed) {
    stablePressed = rawPressed;
    handleButtonEdge();
  }
}

void printStatus() {
  unsigned long now = millis();
  if (now - lastStatusPrint < STATUS_PRINT_MS) {
    return;
  }

  lastStatusPrint = now;
  Serial.print("BLE: ");
  Serial.print(keyboard.isPaired() ? "paired" : (keyboard.isConnected() ? "connected" : "advertising"));
  Serial.print(" | GPIO4: ");
  Serial.println(digitalRead(BUTTON_PIN) == LOW ? "LOW / pressed" : "HIGH / released");
}

void setup() {
  Serial.begin(115200);
  delay(800);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  lastRawPressed = digitalRead(BUTTON_PIN) == LOW;
  stablePressed = lastRawPressed;
  lastStablePressed = stablePressed;
  showInputLed();

  Serial.println();
  Serial.println("ESP32-C3 BLE Keyboard final mode");
  Serial.println("GPIO4 LOW = pressed");
  Serial.println("Final mode: hold button = hold Right Alt, double click = Enter");

  keyboard.setLogLevel(HIDLogLevel::Normal);
  keyboard.setTapDelay(40);
  keyboard.setKeyGap(40);
  keyboard.begin();
}

void loop() {
  updateButton();
  printStatus();
  delay(2);
}
