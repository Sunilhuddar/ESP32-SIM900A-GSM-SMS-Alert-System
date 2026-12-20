/*
 *  ESP32 & SIM900A Conditional SMS Program
 * Sends SMS continuously while the button is held down.
 * Blinks an LED during the transmission window.
 */

#define RX2_PIN 16
#define TX2_PIN 17
#define BUTTON_PIN 4  // Push Button connected to GPIO 4 and GND
#define LED_PIN 2    // LED connected to GPIO 2 (Built-in LED on most boards)

const String PHONE_NUMBER = "+91XXXXXXXXXX"; //ADD YOUR MOBILE NUMBER

void setup() {
  Serial.begin(115200);
  
  // Configure pins
  pinMode(BUTTON_PIN, INPUT_PULLUP); 
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);        

  Serial2.begin(38400, SERIAL_8N1, RX2_PIN, TX2_PIN);
  delay(2000);
  Serial.println("System Ready. Waiting for Button Press...");
}

void loop() {
  int buttonState = digitalRead(BUTTON_PIN);

  if (buttonState == LOW) {
    Serial.println("\n[ALERT] Button is being pressed! Initiating SMS...");
    digitalWrite(LED_PIN, HIGH);
    sendSMS();
    digitalWrite(LED_PIN, LOW);
    delay(2000); 
  }
  if (Serial2.available()) {
    Serial.write(Serial2.read());
  }
  if (Serial.available()) {
    Serial2.write(Serial.read());
  }
}

void sendSMS() {

  Serial2.println("AT+CMGF=1"); 
  delay(500);
  printResponse();
  Serial2.println("AT+CMGS=\"" + PHONE_NUMBER + "\"");
  delay(500);
  printResponse();

  Serial2.print("Hello from Electronic Bee");
  delay(100);
  Serial2.write(26); 
  
  Serial.println("SMS command sent to module. Processing network delivery...");
  for(int i = 0; i < 10; i++) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    delay(500);
  }
  
  printResponse();
}

void printResponse() {
  while (Serial2.available()) {
    char c = Serial2.read();
    Serial.write(c);
  }
}