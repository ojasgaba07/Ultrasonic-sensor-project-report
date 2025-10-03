#include <WiFi.h>
#include <HTTPClient.h>

// WiFi credentials
const char* ssid = "Redmi Note 9 Pro Max";
const char* password = "1234567890";

// ThingSpeak settings
const char* server = "api.thingspeak.com";
String writeAPIKey = "DMZUERONMBFSUQ3F";  // Your Write API Key
const int channelID = 3095453;       // Your Channel ID

// Pin definitions
const int trigPin = 5;
const int echoPin = 18;
const int ledPin = 2;

// Variables
long duration;
int distance;
unsigned long lastTime = 0;
const unsigned long postInterval = 20000;  // Post data every 20 seconds (ThingSpeak min rate)

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Trigger ultrasonic sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Read echo
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;  // Distance in cm (speed of sound / 2)
  
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");
  
  // LED control: Blink if distance < 10 cm
  if (distance < 10) {
    digitalWrite(ledPin, HIGH);
    delay(200);
    digitalWrite(ledPin, LOW);
    delay(200);
  } else {
    digitalWrite(ledPin, LOW);
  }
  
  // Send to ThingSpeak every 20 seconds
  if (millis() - lastTime > postInterval) {
    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;
      String url = "http://" + String(server) + "/update?api_key=" + writeAPIKey + "&field1=" + String(distance);
      http.begin(url);
      int httpCode = http.GET();
      
      if (httpCode > 0) {
        Serial.printf("Data sent. HTTP Code: %d\n", httpCode);
      } else {
        Serial.println("Error sending data");
      }
      http.end();
    }
    lastTime = millis();
  }
  
  delay(500);  // Short delay for stability
}