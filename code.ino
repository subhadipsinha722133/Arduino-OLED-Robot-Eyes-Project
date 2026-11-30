#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define i2c_Address 0x3C
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SH1106G display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int TOUCH_PIN  = 2;
const int BUZZER_PIN = 9;

int lastTouchState = LOW;
int currentMood = 1;
const int TOTAL_MOODS = 11; // 1 to 10 Expressive Moods (0 is Default Eyes)

// System Modes & Timers
bool isAnimModeActive = false; // Long press se on hoga
unsigned long touchStartTime = 0;
bool longPressTriggered = false;
const unsigned long LONG_PRESS_TIME = 1200; // 1.2 seconds hold

unsigned long lastAutoMoodTime = 0;
unsigned long autoMoodInterval = 4500; // Har 4.5 sec me auto change

unsigned long lastJiggleTime = 0;
unsigned long jiggleInterval = 1000;
int currentDx = 0;
int currentDy = 0;

unsigned long lastDefaultEyeTime = 0;
unsigned long defaultEyeInterval = 1200;

unsigned long lastRandomBeepTime = 0;
unsigned long randomBeepInterval = 4000;

// ----------------- Loud Resonant Buzzer Effects -----------------
void playChirp(int mood) {
  switch (mood) {
    case 0: // Normal Eye Glance chirp
      tone(BUZZER_PIN, 3200, 35); delay(45);
      tone(BUZZER_PIN, 4200, 45); break;

    case 1: // Happy high chirp
      tone(BUZZER_PIN, 2600, 40); delay(45);
      tone(BUZZER_PIN, 3400, 40); delay(45);
      tone(BUZZER_PIN, 4600, 75); break;

    case 2: // Angry low heavy buzz
      for (int i = 0; i < 3; i++) {
        tone(BUZZER_PIN, 480, 25); delay(30);
        tone(BUZZER_PIN, 340, 25); delay(30);
      }
      break;

    case 3: // Surprise high whistle
      for (int f = 1600; f < 4200; f += 250) {
        tone(BUZZER_PIN, f, 12); delay(12);
      }
      break;

    case 4: // Sleepy tone
      tone(BUZZER_PIN, 1400, 70); delay(80);
      tone(BUZZER_PIN, 850, 130); break;

    case 5: // Heart / Love cute flutter
      tone(BUZZER_PIN, 2800, 50); delay(60);
      tone(BUZZER_PIN, 3800, 60); delay(70);
      tone(BUZZER_PIN, 4500, 90); break;

    case 6: // Wink cute pop
      tone(BUZZER_PIN, 3600, 30); delay(40);
      tone(BUZZER_PIN, 4600, 70); break;

    case 7: // Dizzy / Spiral wobble
      for (int i = 0; i < 3; i++) {
        tone(BUZZER_PIN, 2200, 30); delay(35);
        tone(BUZZER_PIN, 1300, 30); delay(35);
      }
      break;

    case 8: // Scanning sweep
      tone(BUZZER_PIN, 3000, 25); delay(35);
      tone(BUZZER_PIN, 3600, 25); delay(35);
      tone(BUZZER_PIN, 4200, 25); break;

    case 9: // Cry slide
      tone(BUZZER_PIN, 2200, 70); delay(80);
      tone(BUZZER_PIN, 1700, 90); delay(90);
      tone(BUZZER_PIN, 1300, 120); break;

    case 10: // Rage alarm
      for (int i = 0; i < 4; i++) {
        tone(BUZZER_PIN, 4800, 15); delay(20);
        tone(BUZZER_PIN, 2500, 15); delay(20);
      }
      break;
  }
}

// Long Press Activation chime
void playActivationSound(bool activated) {
  if (activated) {
    for (int f = 1500; f < 4800; f += 250) {
      tone(BUZZER_PIN, f, 18); delay(18);
    }
  } else {
    for (int f = 4800; f > 1500; f -= 250) {
      tone(BUZZER_PIN, f, 18); delay(18);
    }
  }
}

// ----------------- Dynamic Eye Routines with Offsets (dx, dy) -----------------

void drawHeart(int x, int y, int size) {
  display.fillCircle(x - size / 2, y, size / 2, SH110X_WHITE);
  display.fillCircle(x + size / 2, y, size / 2, SH110X_WHITE);
  display.fillTriangle(x - size, y, x + size, y, x, y + size + 4, SH110X_WHITE);
}

// 0. Default Eyeballs with Moving Pupils
void drawPupilEyes(int dx, int dy) {
  display.clearDisplay();
  display.fillRoundRect(22, 14, 34, 40, 10, SH110X_WHITE);
  display.fillRoundRect(74, 14, 34, 40, 10, SH110X_WHITE);

  // Moving pupils
  display.fillRoundRect(33 + dx, 25 + dy, 12, 16, 4, SH110X_BLACK);
  display.fillRoundRect(85 + dx, 25 + dy, 12, 16, 4, SH110X_BLACK);

  // Reflections
  display.fillRect(35 + dx, 27 + dy, 3, 3, SH110X_WHITE);
  display.fillRect(87 + dx, 27 + dy, 3, 3, SH110X_WHITE);
  display.display();
}

void drawBlink() {
  display.clearDisplay();
  display.fillRoundRect(22, 31, 34, 6, 3, SH110X_WHITE);
  display.fillRoundRect(74, 31, 34, 6, 3, SH110X_WHITE);
  display.display();
  delay(60);

  display.clearDisplay();
  display.drawLine(22, 33, 56, 33, SH110X_WHITE);
  display.drawLine(74, 33, 108, 33, SH110X_WHITE);
  display.display();
  delay(80);

  drawPupilEyes(0, 0);
}

// 1. Happy Eyes (Bounce with dx, dy)
void drawHappyEyes(int dx, int dy) {
  display.clearDisplay();
  for (int t = 0; t < 5; t++) {
    display.drawCircle(38 + dx, 42 + dy + t, 16, SH110X_WHITE);
    display.drawCircle(90 + dx, 42 + dy + t, 16, SH110X_WHITE);
  }
  display.fillRect(0, 40 + dy, 128, 24, SH110X_BLACK);
  display.display();
}

// 2. Angry Eyes (Slanted with dx, dy)
void drawAngryEyes(int dx, int dy) {
  display.clearDisplay();
  display.fillRoundRect(24 + dx, 20 + dy, 28, 34, 6, SH110X_WHITE);
  display.fillRoundRect(76 + dx, 20 + dy, 28, 34, 6, SH110X_WHITE);
  display.fillTriangle(20 + dx, 18 + dy, 56 + dx, 18 + dy, 56 + dx, 34 + dy, SH110X_BLACK);
  display.fillTriangle(72 + dx, 18 + dy, 108 + dx, 18 + dy, 72 + dx, 34 + dy, SH110X_BLACK);
  display.display();
}

// 3. Curious Shock (Wide eyes with wandering pupils)
void drawCuriousEyes(int dx, int dy) {
  display.clearDisplay();
  display.fillCircle(38, 32, 22, SH110X_WHITE);
  display.fillCircle(90, 32, 22, SH110X_WHITE);
  display.fillCircle(38 + dx, 32 + dy, 7, SH110X_BLACK);
  display.fillCircle(90 + dx, 32 + dy, 7, SH110X_BLACK);
  display.display();
}

// 4. Sleepy Eyes (Looking around slowly)
void drawSleepyEyes(int dx, int dy) {
  display.clearDisplay();
  display.fillRoundRect(24 + dx, 30 + dy, 28, 16, 5, SH110X_WHITE);
  display.fillRoundRect(76 + dx, 30 + dy, 28, 16, 5, SH110X_WHITE);
  display.fillRect(18 + dx, 18 + dy, 92, 14, SH110X_BLACK);
  display.display();
}

// 5. Love Eyes (Beating & Moving Hearts)
void drawLoveEyes(int dx, int dy) {
  display.clearDisplay();
  drawHeart(38 + dx, 28 + dy, 12);
  drawHeart(90 + dx, 28 + dy, 12);
  display.display();
}

// 6. Wink Eyes (Winking + left eye looking around)
void drawWinkEyes(int dx, int dy) {
  display.clearDisplay();
  display.fillRoundRect(22, 14, 34, 40, 10, SH110X_WHITE);
  display.fillRoundRect(33 + dx, 25 + dy, 12, 16, 4, SH110X_BLACK);
  for (int t = 0; t < 5; t++) {
    display.drawCircle(90, 42 + t, 16, SH110X_WHITE);
  }
  display.fillRect(70, 40, 50, 24, SH110X_BLACK);
  display.display();
}

// 7. Dizzy Eyes (Shaking X X)
void drawDizzyEyes(int dx, int dy) {
  display.clearDisplay();
  for (int w = -2; w <= 2; w++) {
    display.drawLine(24 + dx + w, 18 + dy, 52 + dx + w, 46 + dy, SH110X_WHITE);
    display.drawLine(52 + dx + w, 18 + dy, 24 + dx + w, 46 + dy, SH110X_WHITE);
    display.drawLine(76 + dx + w, 18 + dy, 104 + dx + w, 46 + dy, SH110X_WHITE);
    display.drawLine(104 + dx + w, 18 + dy, 76 + dx + w, 46 + dy, SH110X_WHITE);
  }
  display.display();
}

// 8. Scanning Visor
void drawScanningEyes() {
  for (int x = 20; x <= 80; x += 15) {
    display.clearDisplay();
    display.drawRoundRect(20, 26, 88, 14, 4, SH110X_WHITE);
    display.fillRoundRect(x, 28, 28, 10, 3, SH110X_WHITE);
    display.display();
    delay(30);
  }
}

// 9. Crying Tears
void drawSadTears(int dx, int dy) {
  display.clearDisplay();
  display.fillRoundRect(24 + dx, 20 + dy, 28, 22, 6, SH110X_WHITE);
  display.fillRoundRect(76 + dx, 20 + dy, 28, 22, 6, SH110X_WHITE);
  display.fillCircle(38 + dx, 48 + dy, 4, SH110X_WHITE);
  display.fillTriangle(34 + dx, 48 + dy, 42 + dx, 48 + dy, 38 + dx, 42 + dy, SH110X_WHITE);
  display.fillCircle(90 + dx, 50 + dy, 4, SH110X_WHITE);
  display.fillTriangle(86 + dx, 50 + dy, 94 + dx, 50 + dy, 90 + dx, 44 + dy, SH110X_WHITE);
  display.display();
}

// 10. Rage Slits (Glaring and jittering)
void drawRageEyes(int dx, int dy) {
  display.clearDisplay();
  display.fillTriangle(20 + dx, 36 + dy, 54 + dx, 26 + dy, 54 + dx, 38 + dy, SH110X_WHITE);
  display.fillTriangle(20 + dx, 36 + dy, 20 + dx, 46 + dy, 54 + dx, 38 + dy, SH110X_WHITE);
  display.fillTriangle(108 + dx, 36 + dy, 74 + dx, 26 + dy, 74 + dx, 38 + dy, SH110X_WHITE);
  display.fillTriangle(108 + dx, 36 + dy, 108 + dx, 46 + dy, 74 + dx, 38 + dy, SH110X_WHITE);
  display.display();
}

// Render selected mood with current spatial movement offsets
void renderMood(int mood, int dx, int dy) {
  switch (mood) {
    case 1:  drawHappyEyes(dx, dy); break;
    case 2:  drawAngryEyes(dx, dy); break;
    case 3:  drawCuriousEyes(dx, dy); break;
    case 4:  drawSleepyEyes(dx, dy); break;
    case 5:  drawLoveEyes(dx, dy); break;
    case 6:  drawWinkEyes(dx, dy); break;
    case 7:  drawDizzyEyes(dx, dy); break;
    case 8:  drawScanningEyes(); break;
    case 9:  drawSadTears(dx, dy); break;
    case 10: drawRageEyes(dx, dy); break;
  }
}

void setup() {
  pinMode(TOUCH_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  display.begin(i2c_Address, true);
  display.clearDisplay();

  // Startup chirp
  tone(BUZZER_PIN, 2600, 70); delay(80);
  tone(BUZZER_PIN, 3800, 120);

  drawPupilEyes(0, 0);
  lastDefaultEyeTime = millis();
  lastRandomBeepTime = millis();
}

void loop() {
  int touchState = digitalRead(TOUCH_PIN);

  // 1. TOUCH SENSING (Touch Press Start)
  if (touchState == HIGH && lastTouchState == LOW) {
    touchStartTime = millis();
    longPressTriggered = false;
  }

  // 2. LONG-PRESS DETECTION (Hold for 1.2 seconds)
  if (touchState == HIGH) {
    if (!longPressTriggered && (millis() - touchStartTime >= LONG_PRESS_TIME)) {
      isAnimModeActive = !isAnimModeActive; // Mode Toggle
      playActivationSound(isAnimModeActive);
      longPressTriggered = true;

      if (isAnimModeActive) {
        currentMood = 1; // Start with first animation
        currentDx = 0; currentDy = 0;
        playChirp(currentMood);
        renderMood(currentMood, 0, 0);
        lastAutoMoodTime = millis();
        autoMoodInterval = random(4000, 6500);
      } else {
        drawPupilEyes(0, 0); // Back to Default Mode
      }
    }
  }

  // 3. SHORT TAP / CLICK DETECTION (Fast touch)
  if (touchState == LOW && lastTouchState == HIGH) {
    if (!longPressTriggered) {
      if (isAnimModeActive) {
        // Instant Switch on click
        currentMood = (currentMood % TOTAL_MOODS) + 1;
        currentDx = 0; currentDy = 0;
        playChirp(currentMood);
        renderMood(currentMood, 0, 0);
        lastAutoMoodTime = millis(); // Reset auto timer
        autoMoodInterval = random(4000, 6500);
      } else {
        // Soft click in default mode
        tone(BUZZER_PIN, 4200, 25);
      }
    }
  }
  lastTouchState = touchState;

  // -------------------------------------------------------------
  // ANIMATION MODE: Auto-Change + Wandering / Jiggling Eyes
  // -------------------------------------------------------------
  if (isAnimModeActive) {
    // A. Automatic Mood Switch (Kuch der baad khud badalna)
    if (millis() - lastAutoMoodTime > autoMoodInterval) {
      currentMood = random(1, TOTAL_MOODS + 1);
      currentDx = 0; currentDy = 0;
      playChirp(currentMood);
      renderMood(currentMood, 0, 0);
      lastAutoMoodTime = millis();
      autoMoodInterval = random(4000, 6500); // 4 se 6.5 second me agla mood
    }

    // B. Point / Eyes idhar-udhar hilna (Dynamic Living Jiggle)
    if (millis() - lastJiggleTime > jiggleInterval) {
      int pos = random(0, 5);
      if (pos == 0) { currentDx = 0; currentDy = 0; }        // Center
      else if (pos == 1) { currentDx = -6; currentDy = 0; }  // Left
      else if (pos == 2) { currentDx = 6; currentDy = 0; }   // Right
      else if (pos == 3) { currentDx = 0; currentDy = -4; }  // Up
      else if (pos == 4) { currentDx = 0; currentDy = 3; }   // Down

      renderMood(currentMood, currentDx, currentDy);
      lastJiggleTime = millis();
      jiggleInterval = random(700, 1500); // Roaming speed
    }
  }
  // -------------------------------------------------------------
  // DEFAULT MODE: Natural Eye Tracking + Blinking + Soft Beeps
  // -------------------------------------------------------------
  else {
    if (millis() - lastDefaultEyeTime > defaultEyeInterval) {
      int action = random(0, 7);
      if (action == 0) drawBlink();
      else if (action == 1) drawPupilEyes(-6, 0);
      else if (action == 2) drawPupilEyes(6, 0);
      else if (action == 3) drawPupilEyes(0, -5);
      else if (action == 4) drawPupilEyes(0, 4);
      else drawPupilEyes(0, 0);

      lastDefaultEyeTime = millis();
      defaultEyeInterval = random(800, 1800);
    }

    // Periodic soft robotic chirps
    if (millis() - lastRandomBeepTime > randomBeepInterval) {
      tone(BUZZER_PIN, 3800, 25);
      lastRandomBeepTime = millis();
      randomBeepInterval = random(3500, 7000);
    }
  }
}
