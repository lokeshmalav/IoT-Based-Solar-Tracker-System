#include <Servo.h>
#include <ESP8266WiFi.h>
#include <ThingSpeak.h>

Servo sg90;

// ================= PIN CONFIGURATION =================
// Current wiring setup
const int PIN_LEFT_EYE_POWER = D1;
const int PIN_RIGHT_EYE_POWER = D2;
const int PIN_SENSOR_READ = A0;
const int PIN_SERVO = D4;

// ================= GLOBAL VARIABLES =================
int position = 90; // Default starting position (center)

// Deadband to prevent the motor from shaking (jitter)
// If it shakes too much, increase this. If it's too sluggish, decrease it.
int error_margin = 20;

int Left_Value = 0;
int Right_Value = 0;

// --------- WiFi & ThingSpeak Credentials ----------
const char* ssid = "Hello...";          // Router SSID
const char* pass = "1234554321";        // Router Password

unsigned long myChannelNumber = 3181119;      // Channel ID
const char *myWriteAPIKey = "AL9ENA83TPRCHSYU"; // Write Key

WiFiClient client;

// We use this function to read two LDRs using only one Analog pin (A0)
// by switching power to them one at a time.
void readSensors() {
  // --- Check Left LDR ---
  pinMode(PIN_RIGHT_EYE_POWER, INPUT); // Disable Right
  pinMode(PIN_LEFT_EYE_POWER, OUTPUT); // Enable Left
  digitalWrite(PIN_LEFT_EYE_POWER, HIGH);
  
  delay(2); // Short wait for the sensor to stabilize
  Left_Value = analogRead(PIN_SENSOR_READ);

  // --- Check Right LDR ---
  pinMode(PIN_LEFT_EYE_POWER, INPUT); // Disable Left
  pinMode(PIN_RIGHT_EYE_POWER, OUTPUT); // Enable Right
  digitalWrite(PIN_RIGHT_EYE_POWER, HIGH);
  
  delay(2); // Short wait for stability
  Right_Value = analogRead(PIN_SENSOR_READ);
}

void setup() {
  // Start with WiFi off to avoid power spikes during boot
  WiFi.mode(WIFI_OFF);

  // Initialize Servo
  sg90.attach(PIN_SERVO);
  sg90.write(position); // Set to center
  delay(1000); 

  // ---- Connect to WiFi for Cloud Logging ----
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pass);

  unsigned long start = millis();
  // Try connecting for 10 seconds, but don't block forever if it fails
  while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
    delay(200);
  }

  Serial.begin(115200);
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    ThingSpeak.begin(client); 
    Serial.print("Connected! IP: ");
    Serial.println(WiFi.localIP());
  } else {
    // Continue even if WiFi fails (tracker will still work offline)
    Serial.println("No WiFi. Running in offline mode.");
  }
}

// Helper to push data to ThingSpeak without blocking the main loop
void uploadDataToThingSpeak(int leftLDR, int rightLDR, int servoPos) {
  if (WiFi.status() == WL_CONNECTED) {
    ThingSpeak.setField(1, leftLDR);
    ThingSpeak.setField(2, rightLDR);
    ThingSpeak.setField(3, servoPos);
    
    int code = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
    
    if (code == 200) {
      Serial.println("Data uploaded successfully.");
    } else {
      Serial.print("Upload failed. Error: ");
      Serial.println(code);
    }
  } else {
    // Attempt a quick reconnect if we lost signal
    WiFi.begin(ssid, pass);
    delay(500);
    
    // Retry immediately if reconnection worked
    if (WiFi.status() == WL_CONNECTED) {
      ThingSpeak.begin(client);
      ThingSpeak.setField(1, leftLDR);
      ThingSpeak.setField(2, rightLDR);
      ThingSpeak.setField(3, servoPos);
      ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
    }
  }
}

void loop() {
  readSensors();

  // Check the difference between left and right light levels
  int diff = abs(Left_Value - Right_Value);

  // Only move if the difference exceeds our deadband (saves motor wear)
  if (diff > error_margin) {

    // Compare light levels to decide direction
    if (Left_Value > Right_Value) {
      // Left is brighter -> Move Left
      position = position + 1;
    }
    else {
      // Right is brighter -> Move Right
      position = position - 1;
    }

    // Hard limits to protect the servo mechanism
    if (position > 180) position = 180;
    if (position < 0) position = 0;

    // Apply the new angle
    sg90.write(position);

    // Small delay to let the motor physically move
    delay(30);
  }

  // Stability delay
  delay(2);

  // ---- Cloud Upload (Every 20 seconds) ----
  // Using a timer here instead of delay() so tracking doesn't pause
  static unsigned long lastUpload = 0;
  if (millis() - lastUpload > 20000) { 
    uploadDataToThingSpeak(Left_Value, Right_Value, position);
    lastUpload = millis();
  }
}