/*
 * ============================================================
 *  Smart Water Tank Level Controller
 * ------------------------------------------------------------
 *  Target board : Arduino Uno / Nano (ATmega328P)
 *  Display      : 16x2 character LCD driven over I2C (PCF8574)
 *  Sensor       : HC-SR04 ultrasonic ranging module
 *  Actuator     : Single-channel relay -> AC/DC water pump
 *
 *  The controller measures the air gap above the water with the
 *  ultrasonic sensor, converts that distance into a fill level
 *  (0-100 %) and drives the pump automatically. A push button
 *  lets the user calibrate the empty-tank reference (AUTO) or
 *  toggle the pump by hand (MANUAL). The calibration value is
 *  kept in EEPROM so it survives a power cut.
 * ============================================================
 */

#include <Wire.h>
#include <EEPROM.h>
#include <LiquidCrystal_I2C.h>

/* ---------------- Pin assignment ---------------- */
constexpr uint8_t PIN_TRIG  = 2;    // HC-SR04 trigger
constexpr uint8_t PIN_ECHO  = 3;    // HC-SR04 echo
constexpr uint8_t PIN_SET   = 10;   // Set / calibrate / toggle button
constexpr uint8_t PIN_MODE  = 11;   // Mode selector: HIGH = AUTO, LOW = MANUAL
constexpr uint8_t PIN_RELAY = 13;   // Pump relay (active LOW)

/* ---------------- Behaviour tuning -------------- */
constexpr uint8_t  TURN_ON_AT   = 30;    // start pump below this %
constexpr uint8_t  TURN_OFF_AT  = 99;    // stop pump at/above this %
constexpr uint8_t  DEPTH_LIMIT  = 150;   // max sensible tank depth (cm)
constexpr uint8_t  EE_SLOT      = 0;     // EEPROM address for calibration
constexpr uint16_t REFRESH_MS   = 400;   // main loop cadence
constexpr uint32_t ECHO_TIMEOUT = 30000; // pulseIn timeout (~5 m)

/* ---------------- Globals ----------------------- */
LiquidCrystal_I2C screen(0x27, 16, 2);

uint8_t  emptyDistance = DEPTH_LIMIT;  // distance reading for an empty tank
bool     pumpRunning   = false;
bool     buttonHeld    = false;        // simple edge latch for the button
uint32_t lastTick      = 0;

/* ---------------- Prototypes -------------------- */
long    measureDistanceCm();
uint8_t distanceToPercent(long distanceCm);
void    serviceButton(bool autoMode, long distanceCm);
void    applyPumpLogic(bool autoMode, uint8_t level);
void    drawScreen(uint8_t level, bool autoMode);

void setup() {
  screen.begin();
  screen.backlight();

  pinMode(PIN_TRIG,  OUTPUT);
  pinMode(PIN_ECHO,  INPUT);
  pinMode(PIN_SET,   INPUT_PULLUP);
  pinMode(PIN_MODE,  INPUT_PULLUP);
  pinMode(PIN_RELAY, OUTPUT);
  digitalWrite(PIN_RELAY, HIGH);        // relay is active LOW -> pump OFF

  // Restore the last calibration; fall back to the safe limit.
  emptyDistance = EEPROM.read(EE_SLOT);
  if (emptyDistance == 0 || emptyDistance > DEPTH_LIMIT) {
    emptyDistance = DEPTH_LIMIT;
  }

  screen.setCursor(0, 0);
  screen.print(" Water Tank Ctrl");
  delay(1200);
  screen.clear();
}

void loop() {
  // Keep a steady cadence without blocking button reads for too long.
  if (millis() - lastTick < REFRESH_MS) return;
  lastTick = millis();

  long    distance = measureDistanceCm();
  uint8_t level    = distanceToPercent(distance);
  bool    autoMode = digitalRead(PIN_MODE);   // HIGH (pull-up) => AUTO

  applyPumpLogic(autoMode, level);
  serviceButton(autoMode, distance);
  digitalWrite(PIN_RELAY, pumpRunning ? LOW : HIGH);
  drawScreen(level, autoMode);
}

/* Fire a 10 us pulse and time the returning echo, in centimetres. */
long measureDistanceCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long echoUs = pulseIn(PIN_ECHO, HIGH, ECHO_TIMEOUT);
  if (echoUs == 0) return emptyDistance;   // no echo -> treat as empty
  return echoUs / 58;                       // ~29 us per cm, round trip
}

/* Map the air-gap distance onto a 0-100 % fill level. */
uint8_t distanceToPercent(long distanceCm) {
  long filled = (long)(emptyDistance - distanceCm) * 100 / emptyDistance;
  if (filled < 0)   filled = 0;
  if (filled > 100) filled = 100;
  return (uint8_t)filled;
}

/* Automatic ON/OFF with hysteresis so the pump never chatters. */
void applyPumpLogic(bool autoMode, uint8_t level) {
  if (!autoMode) return;                     // MANUAL is button-driven only
  if (level <= TURN_ON_AT)  pumpRunning = true;
  if (level >= TURN_OFF_AT) pumpRunning = false;
}

/*
 * One button, two jobs:
 *   AUTO   -> store the current distance as the empty reference (calibrate)
 *   MANUAL -> toggle the pump on/off
 * The latch guarantees exactly one action per physical press.
 */
void serviceButton(bool autoMode, long distanceCm) {
  bool pressed = (digitalRead(PIN_SET) == LOW);

  if (pressed && !buttonHeld) {
    buttonHeld = true;
    if (autoMode) {
      emptyDistance = constrain(distanceCm, 1, DEPTH_LIMIT);
      EEPROM.update(EE_SLOT, emptyDistance);
    } else {
      pumpRunning = !pumpRunning;
    }
  }
  if (!pressed) buttonHeld = false;
}

/* Redraw both rows; trailing spaces clear any stale characters. */
void drawScreen(uint8_t level, bool autoMode) {
  screen.setCursor(0, 0);
  screen.print("Level: ");
  screen.print(level);
  screen.print("%    ");

  screen.setCursor(0, 1);
  screen.print(pumpRunning ? "Pump:ON  " : "Pump:OFF ");
  screen.print(autoMode ? "AUTO  " : "MANUAL");
}
