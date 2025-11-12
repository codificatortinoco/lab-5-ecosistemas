// ---- Pins configuration ----
// LilyGO T-Display: Simple LEDs connected to D15, D2, D4
const int GREEN_LED_1_PIN = 15;  // D15
const int GREEN_LED_2_PIN = 2;   // D2
const int GREEN_LED_3_PIN = 4;   // D4

const int RGB_RED_PIN   = 9;   // PWM
const int RGB_GREEN_PIN = 10;  // PWM
const int RGB_BLUE_PIN  = 11;  // PWM

const int PHOTORESISTOR_PIN = A0;

// ---- State ----
int currentGreenCount = 0;  // 0..3
int currentR = 0, currentG = 0, currentB = 0;  // 0..255

void setGreenLeds(int count) {
  currentGreenCount = count;
  digitalWrite(GREEN_LED_1_PIN, count >= 1 ? HIGH : LOW);
  digitalWrite(GREEN_LED_2_PIN, count >= 2 ? HIGH : LOW);
  digitalWrite(GREEN_LED_3_PIN, count >= 3 ? HIGH : LOW);
}

void setRgb(int r, int g, int b) {
  currentR = constrain(r, 0, 255);
  currentG = constrain(g, 0, 255);
  currentB = constrain(b, 0, 255);
  analogWrite(RGB_RED_PIN, currentR);
  analogWrite(RGB_GREEN_PIN, currentG);
  analogWrite(RGB_BLUE_PIN, currentB);
}

void setup() {
  pinMode(GREEN_LED_1_PIN, OUTPUT);
  pinMode(GREEN_LED_2_PIN, OUTPUT);
  pinMode(GREEN_LED_3_PIN, OUTPUT);

  pinMode(RGB_RED_PIN, OUTPUT);
  pinMode(RGB_GREEN_PIN, OUTPUT);
  pinMode(RGB_BLUE_PIN, OUTPUT);

  pinMode(PHOTORESISTOR_PIN, INPUT);

  setGreenLeds(0);
  setRgb(0, 0, 0);

  Serial.begin(9600);
}

void handleSerialCommand(String message) {
  message.trim();
  if (message.length() == 0) return;

  // Debug: echo received command
  Serial.print("Received: ");
  Serial.println(message);

  // Format: "GREEN n" where n = 0..3
  if (message.startsWith("GREEN")) {
    int spaceIndex = message.indexOf(' ');
    if (spaceIndex > 0) {
      int n = message.substring(spaceIndex + 1).toInt();
      n = constrain(n, 0, 3);
      setGreenLeds(n);
      Serial.print("Set green LEDs to: ");
      Serial.println(n);
    }
    return;
  }

  // Format: "RGB r,g,b" values 0..255
  if (message.startsWith("RGB")) {
    int spaceIndex = message.indexOf(' ');
    if (spaceIndex > 0) {
      String values = message.substring(spaceIndex + 1);
      int firstComma = values.indexOf(',');
      int secondComma = values.indexOf(',', firstComma + 1);
      if (firstComma > 0 && secondComma > firstComma) {
        int r = values.substring(0, firstComma).toInt();
        int g = values.substring(firstComma + 1, secondComma).toInt();
        int b = values.substring(secondComma + 1).toInt();
        setRgb(r, g, b);
      }
    }
    return;
  }
}

void loop() {
  // --- Read photoresistor and publish JSON over serial ---
  int ldrRaw = analogRead(PHOTORESISTOR_PIN);  // 0..1023
  String jsonString = "{\"ldr\":" + String(ldrRaw) + "}";  // minimal JSON payload
  Serial.println(jsonString);

  // --- Handle incoming commands from server ---
  while (Serial.available() > 0) {
    String message = Serial.readStringUntil('\n');
    handleSerialCommand(message);
  }

  delay(100);
}
