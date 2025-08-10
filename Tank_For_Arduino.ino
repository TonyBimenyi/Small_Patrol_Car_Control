
#include <Adafruit_GFX.h>    // Graphics library for OLED
#include <Adafruit_SSD1306.h> // OLED driver library

#define BUTTON_PIN 18 // Pin for the pushbutton
#define AIN1 11       // Motor A direction
#define AIN2 5        // Motor A speed (PWM)
#define BIN1 6        // Motor B direction
#define BIN2 3        // Motor B speed (PWM)
#define OLED_MOSI 13  // SPI MOSI pin for OLED
#define OLED_CLK 19   // SPI CLK pin for OLED
#define OLED_DC 10    // Data/Command pin for OLED
#define OLED_RESET 12 // Reset pin for OLED
#define SCREEN_WIDTH 128 // OLED width in pixels
#define SCREEN_HEIGHT 64 // OLED height in pixels

// Initialize OLED display (SPI)
Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, OLED_MOSI, OLED_CLK, OLED_DC, OLED_RESET, 0);

bool motorsRunning = false; // Track if motors are running
bool lastButtonState = HIGH; // Track the last button state for edge detection
int speedA = 0; // PWM speed for Motor A
int speedB = 0; // PWM speed for Motor B

void setup() {
  pinMode(AIN1, OUTPUT);    // Set Motor A direction pin as output
  pinMode(AIN2, OUTPUT);    // Set Motor A speed pin as output
  pinMode(BIN1, OUTPUT);    // Set Motor B direction pin as output
  pinMode(BIN2, OUTPUT);    // Set Motor B speed pin as output
  pinMode(BUTTON_PIN, INPUT_PULLUP); // Set button pin as input with pull-up

  // Initialize OLED
  if (!oled.begin(SSD1306_SWITCHCAPVCC)) {
    while (1); // Stop if OLED initialization fails
  }
  oled.clearDisplay(); // Clear the display
  oled.setTextSize(1); // Set text size to 1x (smaller font)
  oled.setTextColor(WHITE); // Set text color to white
  oled.setCursor(0, 0); // Start at top-left
  oled.println("Stopped");
  oled.print("A: ");
  oled.print(speedA);
  oled.print(" B: ");
  oled.println(speedB);
  oled.display(); // Update the display
}

void loop() {
  bool currentButtonState = digitalRead(BUTTON_PIN); // Read current button state
  
  // Detect button press (HIGH to LOW transition)
  if (currentButtonState == LOW && lastButtonState == HIGH) {
    delay(50); // Debounce delay to avoid false triggers
    if (digitalRead(BUTTON_PIN) == LOW) { // Confirm button is still pressed
      motorsRunning = !motorsRunning; // Toggle motor state
      oled.clearDisplay(); // Clear the display
      oled.setCursor(0, 0); // Reset cursor to top-left
      if (motorsRunning) {
        // Start motors
        digitalWrite(AIN1, LOW);  // Motor A forward
        analogWrite(AIN2, 64);    // Motor A at 25% speed
        digitalWrite(BIN1, LOW);  // Motor B forward
        analogWrite(BIN2, 64);    // Motor B at 25% speed
        speedA = 64; // Update Motor A speed
        speedB = 64; // Update Motor B speed
        oled.println("hello");
        oled.print("A: ");
        oled.print(speedA);
        oled.print(" B: ");
        oled.println(speedB);
      } else {
        // Stop motors (reset to stopped state)
        digitalWrite(AIN1, LOW);  // Motor A off
        analogWrite(AIN2, 0);     // No speed
        digitalWrite(BIN1, LOW);  // Motor B off
        analogWrite(BIN2, 0);     // No speed
        speedA = 0; // Update Motor A speed
        speedB = 0; // Update Motor B speed
        oled.println("Stopped");
        oled.print("A: ");
        oled.print(speedA);
        oled.print(" B: ");
        oled.println(speedB);
      }
      oled.display(); // Update the display
      while (digitalRead(BUTTON_PIN) == LOW) {} // Wait for button release
    }
  }
  lastButtonState = currentButtonState; // Update last button state
}
