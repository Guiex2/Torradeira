// Define pins for the stepper motor coils
const int coil_A_1 = 8;
const int coil_A_2 = 9;
const int coil_B_1 = 10;
const int coil_B_2 = 11;

// Define the steps for a full rotation (depends on your stepper motor)
const int stepsPerRevolution = 2048;

// Function to rotate the stepper motor one step clockwise
void step1(int delays) {
  digitalWrite(coil_A_1, HIGH);
  digitalWrite(coil_A_2, LOW);
  digitalWrite(coil_B_1, LOW);
  digitalWrite(coil_B_2, LOW);
  delay(delays); // Adjust this delay as needed to control speed
}

// Function to rotate the stepper motor one step counterclockwise
void step2(int delays) {
  digitalWrite(coil_A_1, LOW);
  digitalWrite(coil_A_2, HIGH);
  digitalWrite(coil_B_1, LOW);
  digitalWrite(coil_B_2, LOW);
  delay(delays); // Adjust this delay as needed to control speed
}
void step3(int delays) {
  digitalWrite(coil_A_1, LOW);
  digitalWrite(coil_A_2, LOW);
  digitalWrite(coil_B_1, HIGH);
  digitalWrite(coil_B_2, LOW);
  delay(delays); // Adjust this delay as needed to control speed
}
void step4(int delays) {
  digitalWrite(coil_A_1, LOW);
  digitalWrite(coil_A_2, LOW);
  digitalWrite(coil_B_1, LOW);
  digitalWrite(coil_B_2, HIGH);
  delay(delays); // Adjust this delay as needed to control speed
}
void setup() {
  // Set pins as outputs
  pinMode(coil_A_1, OUTPUT);
  pinMode(coil_A_2, OUTPUT);
  pinMode(coil_B_1, OUTPUT);
  pinMode(coil_B_2, OUTPUT);

  // Initialize serial communication
  Serial.begin(9600);
  Serial.println("Stepper Motor Control");
  Serial.println("Enter 'cw' to rotate clockwise and 'ccw' to rotate counterclockwise.");
}

void loop() {
  // Read serial input
  int delays = 5;
  if (Serial.available() > 0) {
    String input = Serial.readString();
    input.trim(); // Remove any leading or trailing whitespace

    // If input is "cw", rotate the motor clockwise
    if (input == "cw") {
      Serial.println("Rotating clockwise...");
      for (int i = 0; i < stepsPerRevolution; i++) {
        step1(delays);
        step2(delays);
        step3(delays);
        step4(delays);
      }
    }
    // If input is "ccw", rotate the motor counterclockwise
    else if (input == "ccw") {
      Serial.println("Rotating counterclockwise...");
      for (int i = 0; i < stepsPerRevolution; i++) {
        step4(delays);
        step3(delays);
        step2(delays);
        step1(delays);
      }
    }
    // If input is not recognized, print an error message
    else {
      Serial.println("Invalid command. Enter 'cw' or 'ccw'.");
    }
  }
}
