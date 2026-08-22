/**
 * @file Arm_Decorative_Cyberpunk.ino
 * @author Rez.R
 * @brief Advanced Rhythmic Lighting Controller for Cyberpunk Arm Prop.
 * @version 1.1.2
 * @date 2026-08-19
 * 
 * @channel YouTube: 5M Workshop
 * 
 * ============================================================================
 * PROJECT SPECIFICATIONS
 * ============================================================================
 * @project     Arm Decorative Cyberpunk
 * @description Professional-grade wearable lighting firmware for cyberpunk 
 *              aesthetics, supporting multi-pattern sequences.
 * @platform    Arduino Ecosystem (ATmega328P / Nano / Uno)
 * @hardware    - LED: Blue 1206 SMD LED (connected to Pin 9)
 *              - Input: Tactile Button (Pin 5, Logic: Active-Low)
 * 
 * ============================================================================
 * OPERATIONAL MODES (State Machine)
 * ============================================================================
 * @state OFF        : System standby.
 * @state ON         : Static illumination.
 * @state FADE       : Breathing effect.
 * @state HEARTBEAT  : Dual-pulse rhythm.
 * @state BLINK      : Pulsed flashing.
 * @state LIGHTNING  : Stochastic flickering.
 * @state SPECIAL    : Advanced custom sequence.
 * 
 * ============================================================================
 * CONTROL LOGIC
 * ============================================================================
 * @logic Mode Switching: Single press (momentary).
 * @logic Power Control : Long press (2 seconds) to toggle System Power (ON/OFF).
 * @note  Pin 5 is configured as Active-Low (Internal Pull-Up recommended).
 * 
 * @copyright Copyright (c) 2026 Rez.R (5M Workshop). All rights reserved.
 * ============================================================================
 */

#define ledPin  9
#define buttonPin 5

int currentMode = 0;
bool isSystemOn = true; 


bool lastButtonState = HIGH;
bool buttonWasPressed = false;
unsigned long buttonPressStartTime = 0;
bool isLongPressHandled = false;


unsigned long lastStepTime = 0;
int brightness = 0;
int direction = 1;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  randomSeed(analogRead(0));
  Serial.begin(9600);
  Serial.println("System Ready. Enhanced Rhythms Loaded.");
}

void loop() {
  handleButton();

  if (!isSystemOn) {
    analogWrite(ledPin, 0);
  } else {
    runMode(currentMode);
  }
}

void handleButton() {
  bool reading = digitalRead(buttonPin);

  if (reading == LOW && lastButtonState == HIGH) {
    buttonPressStartTime = millis();
    isLongPressHandled = false;
    buttonWasPressed = true;
  }

  if (reading == LOW && buttonWasPressed && !isLongPressHandled) {
    if (millis() - buttonPressStartTime >= 2000) {
      isSystemOn = !isSystemOn;
      isLongPressHandled = true;
      Serial.print("System: "); Serial.println(isSystemOn ? "ON" : "OFF");
      resetMode();
    }
  }

  if (reading == HIGH && lastButtonState == LOW) {
    if (millis() - buttonPressStartTime < 2000) {
      currentMode = (currentMode + 1) % 7;
      Serial.print("Mode: "); Serial.println(currentMode);
      resetMode();
    }
    buttonWasPressed = false;
  }
  lastButtonState = reading;
}

void resetMode() {
  brightness = 0;
  direction = 1;
  lastStepTime = millis();

}

void runMode(int mode) {
  switch (mode) {
    case 0: modeOn(); break;
    case 1: modeHeartbeat(); break; 
    case 2: modeFlicker(); break;
    case 3: modeLightning(); break; 
    case 4: modeFade(); break;
    case 5: modeBlink(); break;
    case 6: modeSpecial(); break;
  }
}


void modeOn() {
  analogWrite(ledPin, 240);
}

void modeFade() {
  if (millis() - lastStepTime > 15) {
    lastStepTime = millis();
    brightness += direction;
    if (brightness >= 240 || brightness <= 0) direction *= -1;
    analogWrite(ledPin, brightness);
  }
}


void modeHeartbeat() {
  static unsigned long lastBeatTime = 0;
  static int beatStep = 0; // 0: idle, 1: fast tap 1, 2: fast tap 2, 3: pause
  
  unsigned long now = millis();

  if (beatStep == 0 && (now - lastBeatTime > 1000)) { 
    beatStep = 1;
    lastBeatTime = now;
  }

  if (beatStep == 1) { 
    analogWrite(ledPin, 240);
    if (now - lastBeatTime > 100) beatStep = 2;
    else lastBeatTime = now; 
  } 
  else if (beatStep == 2) { 
   
    static unsigned long secondTapTime = 0;
    if (secondTapTime == 0) secondTapTime = now;
    
    if (now - secondTapTime > 150) {
       analogWrite(ledPin, 0);
       beatStep = 3;
       secondTapTime = 0;
    } else {
       analogWrite(ledPin, 240);
    }
  }
  else if (beatStep == 3) { 
    analogWrite(ledPin, 0);
    if (now - lastBeatTime > 400) {
       beatStep = 0;
       lastBeatTime = now;
    }
  }

  static float angle = 0;
  if (now - lastStepTime > 20) {
    lastStepTime = now;
    
    float pattern = sin(angle) * sin(angle * 0.5); 
    int b = abs(pattern * 240);
    analogWrite(ledPin, b);
    angle += 0.15;
    if (angle > 6.28) angle = 0;
  }
}

void modeLightning() {
  static int lightningState = 0; // 0: calm, 1: flash, 2: flicker, 3: dark
  static unsigned long stateTimer = 0;

  if (millis() - lastStepTime > 4000) { 
    lastStepTime = millis();
    lightningState = 1;
    stateTimer = millis();
  }

  if (lightningState == 1) { 
    analogWrite(ledPin, 240);
    if (millis() - stateTimer > 50) { lightningState = 2; stateTimer = millis(); }
  } 
  else if (lightningState == 2) { //(Flicker)
    analogWrite(ledPin, random(0, 240));
    if (millis() - stateTimer > 200) { lightningState = 3; stateTimer = millis(); }
  }
  else if (lightningState == 3) { 
    analogWrite(ledPin, 0);
    if (millis() - stateTimer > 500) { lightningState = 0; }
  }
}

void modeFlicker() {
  if (millis() - lastStepTime > 30) {
    lastStepTime = millis();
    analogWrite(ledPin, random(50, 240));
  }
}

void modeBlink() {
  if (millis() - lastStepTime > 500) {
    lastStepTime = millis();
    static bool state = false;
    state = !state;
    analogWrite(ledPin, state ? 240 : 0);
  }
}

void modeSpecial() {
  if (millis() - lastStepTime > 100) {
    lastStepTime = millis();
    static int cycle = 0;
    int vals[] = {240, 120, 0, 120};
    analogWrite(ledPin, vals[cycle]);
    cycle = (cycle + 1) % 4;
  }
}