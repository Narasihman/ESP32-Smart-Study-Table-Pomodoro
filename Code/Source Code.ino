#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// --- Pin Definitions ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define DHTPIN        4
#define DHTTYPE       DHT11
DHT dht(DHTPIN, DHTTYPE);

#define TOUCH_PIN     15
#define TRIG_PIN      5
#define ECHO_PIN      18
#define BUZZER_PIN    19

// --- System State Machine ---
enum SystemState {
  STATE_STANDBY,
  STATE_WELCOME,
  STATE_TEMP_CHECK,
  STATE_HYDRATION_WARN,
  STATE_READY_PROMPT,
  STATE_COUNTDOWN_RUNNING,
  STATE_COUNTDOWN_PAUSED
};

SystemState currentState = STATE_STANDBY;

// --- Timing & Logic Variables ---
unsigned long stateTimer = 0;
unsigned long lastUltrasonicCheck = 0;
unsigned long lastCountdownTick = 0;

int outOfRangeCount = 0; // Tracks consecutive reads outside 5cm - 20cm

// Pomodoro settings (25 minutes)
long remainingSeconds = 25 * 60;

void playBeep() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(60);
  digitalWrite(BUZZER_PIN, LOW);
}

float readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  if (duration == 0) return 999.0;
  return (duration * 0.0343) / 2.0;
}

void displayMessage(const char* line1, const char* line2 = "", const char* line3 = "") {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 8);
  display.println(line1);
  if (strlen(line2) > 0) {
    display.setCursor(0, 28);
    display.println(line2);
  }
  if (strlen(line3) > 0) {
    display.setCursor(0, 48);
    display.println(line3);
  }
  display.display();
}

void displayFocusWarning() {
  display.clearDisplay();
  display.setTextSize(3); // Large text for quick visibility
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(18, 20);
  display.println("FOCUS");
  display.display();
}

void setup() {
  Serial.begin(115200);
  
  pinMode(TOUCH_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for (;;); // Halt if OLED initialization fails
  }

  displayMessage("SMART STUDY DESK", "System Initialized", "Tap Touch Sensor");
}

void loop() {
  bool touchPressed = digitalRead(TOUCH_PIN);

  switch (currentState) {
    
    case STATE_STANDBY:
      if (touchPressed) {
        playBeep();
        currentState = STATE_WELCOME;
        stateTimer = millis();
        displayMessage("WELCOME!", "Study Session", "Starting soon...");
      }
      break;

    case STATE_WELCOME:
      if (millis() - stateTimer >= 3000) { // 3 Seconds Welcome
        playBeep();
        float temp = dht.readTemperature();
        if (isnan(temp)) temp = 30.0; // Fallback temperature if sensor fails

        currentState = STATE_TEMP_CHECK;
        stateTimer = millis();

        char tempBuf[30];
        snprintf(tempBuf, sizeof(tempBuf), "Room Temp: %.1f C", temp);
        
        if (temp > 31.0) {
          displayMessage("ENVIRONMENT CHECK", tempBuf, "Status: HIGH TEMP");
        } else {
          displayMessage("ENVIRONMENT CHECK", tempBuf, "Status: OPTIMAL (29-31C)");
        }
      }
      break;

    case STATE_TEMP_CHECK:
      if (millis() - stateTimer >= 3500) { // 3.5 Seconds display time
        playBeep();
        float temp = dht.readTemperature();
        if (isnan(temp)) temp = 30.0;

        if (temp > 31.0) {
          currentState = STATE_HYDRATION_WARN;
          stateTimer = millis();
          displayMessage("HYDRATION ALERT!", "Be Hydrated!", "Drink 500ml Water");
        } else {
          currentState = STATE_READY_PROMPT;
          displayMessage("ARE YOU READY?", "Tap sensor to start", "25 Min Pomodoro");
        }
      }
      break;

    case STATE_HYDRATION_WARN:
      if (millis() - stateTimer >= 4000) { // 4 Seconds hydration message
        playBeep();
        currentState = STATE_READY_PROMPT;
        displayMessage("ARE YOU READY?", "Tap sensor to start", "25 Min Pomodoro");
      }
      break;

    case STATE_READY_PROMPT:
      if (touchPressed) {
        playBeep();
        remainingSeconds = 25 * 60; // Reset Pomodoro to 25 mins
        outOfRangeCount = 0;
        currentState = STATE_COUNTDOWN_RUNNING;
        lastCountdownTick = millis();
        lastUltrasonicCheck = millis();
      }
      break;

    case STATE_COUNTDOWN_RUNNING:
      // Handle Pause Toggle
      if (touchPressed && (millis() - stateTimer > 1000)) { // 1 sec debounce
        playBeep();
        currentState = STATE_COUNTDOWN_PAUSED;
        stateTimer = millis();
        displayMessage("SESSION PAUSED", "Tap sensor to resume", "Timer stopped");
        digitalWrite(BUZZER_PIN, LOW);
        break;
      }

      // 1-Second Timer Tick (Updates OLED timer screen every second)
      if (millis() - lastCountdownTick >= 1000) {
        lastCountdownTick = millis();
        if (remainingSeconds > 0) {
          remainingSeconds--;
        } else {
          // Timer finished
          playBeep();
          delay(150);
          playBeep();
          displayMessage("GREAT JOB!", "Session Complete", "Take a 5-min break!");
          currentState = STATE_STANDBY;
          break;
        }

        // Refresh timer display every second as long as alarm is NOT active
        if (outOfRangeCount < 2) {
          int mins = remainingSeconds / 60;
          int secs = remainingSeconds % 60;
          char timeStr[20];
          snprintf(timeStr, sizeof(timeStr), "Time Left: %02d:%02d", mins, secs);
          displayMessage("POMODORO RUNNING", timeStr, "Status: Present");
        }
      }

      // Read Ultrasonic Sensor Every 5 Seconds (5000 ms)
      if (millis() - lastUltrasonicCheck >= 5000) {
        lastUltrasonicCheck = millis();
        float dist = readDistanceCM();

        Serial.print("Ultrasonic Sensor Distance: ");
        Serial.print(dist);
        Serial.println(" cm");

        // Check if student is within target desk range (5 cm to 20 cm)
        if (dist >= 5.0 && dist <= 20.0) {
          outOfRangeCount = 0;            // Reset out of range counter
          digitalWrite(BUZZER_PIN, LOW);   // Turn off alert buzzer immediately
          
          // Instantly restore normal timer display
          int mins = remainingSeconds / 60;
          int secs = remainingSeconds % 60;
          char timeStr[20];
          snprintf(timeStr, sizeof(timeStr), "Time Left: %02d:%02d", mins, secs);
          displayMessage("POMODORO RUNNING", timeStr, "Status: Present");
        } else {
          outOfRangeCount++;              // Increment out of range counter
          Serial.print("Out of range count: ");
          Serial.println(outOfRangeCount);
        }

        // Trigger alarm if out of range for 2 consecutive 5-second reads (10s total)
        if (outOfRangeCount >= 2) {
          digitalWrite(BUZZER_PIN, HIGH); // Continuous buzzer
          displayFocusWarning();          // Display "FOCUS" on OLED
        }
      }
      break;

    case STATE_COUNTDOWN_PAUSED:
      if (touchPressed && (millis() - stateTimer > 1000)) {
        playBeep();
        currentState = STATE_COUNTDOWN_RUNNING;
        stateTimer = millis();
      }
      break;
  }

  delay(30); // Loop polling delay
}

