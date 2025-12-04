//Define pins to control the H bridge
const int H_enable = 2;
const int H_in1 = 3;
const int H_in2 = 4;

//Define pins for the relay
const int relay_sw = 13;

// Define pins for the stepper motor coils
const int coil_A_1 = 9;
const int coil_A_2 = 10;
const int coil_A_3 = 11;
const int coil_A_4 = 12;

const int coil_B_1 = 5;
const int coil_B_2 = 6;
const int coil_B_3 = 7;
const int coil_B_4 = 8;

#define vry A0  // baixo high, cima low
#define vrx A1  // equerda high, direita low
#define sw A2   // 255, 0

// Define the steps for a full rotation (depends on your stepper motor)
const int stepsPerRevolution = 2048;

// Function to rotate the stepper motor one step clockwise
void step1(int delays, char motor) {
  if (motor == 'A') {
    digitalWrite(coil_A_1, HIGH);
    digitalWrite(coil_A_2, LOW);
    digitalWrite(coil_A_3, LOW);
    digitalWrite(coil_A_4, LOW);
  } else if (motor == 'B') {
    digitalWrite(coil_B_1, HIGH);
    digitalWrite(coil_B_2, LOW);
    digitalWrite(coil_B_3, LOW);
    digitalWrite(coil_B_4, LOW);
  }
  delay(delays);  // Adjust this delay as needed to control speed
}

void step2(int delays, char motor) {
  if (motor == 'A') {
    digitalWrite(coil_A_1, LOW);
    digitalWrite(coil_A_2, HIGH);
    digitalWrite(coil_A_3, LOW);
    digitalWrite(coil_A_4, LOW);
  } else if (motor == 'B') {
    digitalWrite(coil_B_1, LOW);
    digitalWrite(coil_B_2, HIGH);
    digitalWrite(coil_B_3, LOW);
    digitalWrite(coil_B_4, LOW);
  }

  delay(delays);  // Adjust this delay as needed to control speed
}
void step3(int delays, char motor) {
  if (motor == 'A') {
    digitalWrite(coil_A_1, LOW);
    digitalWrite(coil_A_2, LOW);
    digitalWrite(coil_A_3, HIGH);
    digitalWrite(coil_A_4, LOW);
  } else if (motor == 'B') {
    digitalWrite(coil_B_1, LOW);
    digitalWrite(coil_B_2, LOW);
    digitalWrite(coil_B_3, HIGH);
    digitalWrite(coil_B_4, LOW);
  }
  delay(delays);  // Adjust this delay as needed to control speed
}
void step4(int delays, char motor) {
  if (motor == 'A') {
    digitalWrite(coil_A_1, LOW);
    digitalWrite(coil_A_2, LOW);
    digitalWrite(coil_A_3, LOW);
    digitalWrite(coil_A_4, HIGH);
  } else if (motor == 'B') {
    //Serial.print("running b");
    digitalWrite(coil_B_1, LOW);
    digitalWrite(coil_B_2, LOW);
    digitalWrite(coil_B_3, LOW);
    digitalWrite(coil_B_4, HIGH);
  }
  delay(delays);  // Adjust this delay as needed to control speed
}

bool blower_on, button_pressed = false;
unsigned long time_0, time_1, hold_ms = 0;
bool fan_on = true;


void setup() {
  // Set pins as outputs
  pinMode(coil_A_1, OUTPUT);
  pinMode(coil_A_2, OUTPUT);
  pinMode(coil_A_3, OUTPUT);
  pinMode(coil_A_4, OUTPUT);

  pinMode(coil_B_1, OUTPUT);
  pinMode(coil_B_2, OUTPUT);
  pinMode(coil_B_3, OUTPUT);
  pinMode(coil_B_4, OUTPUT);

  pinMode(relay_sw, OUTPUT);

  pinMode(H_enable, OUTPUT);
  pinMode(H_in1, OUTPUT);
  pinMode(H_in2, OUTPUT);

  // Initialize serial communication
  Serial.begin(9600);
  Serial.println("Stepper Motor Control");
  Serial.println("Use Joystick to move the motors");
  pinMode(vrx, INPUT);
  pinMode(vry, INPUT);
  pinMode(sw, INPUT);

  digitalWrite(relay_sw, LOW);
  digitalWrite(H_in2, LOW);
  digitalWrite(H_enable, HIGH);

  time_1 = millis();
}

void loop() {
  // Read serial input
  int delays = 5;  // aka motor speed

  int Vrx_int = analogRead(vrx);
  int Vry_int = analogRead(vry);
  int sw_int = analogRead(sw);

  // If input is "cw", rotate the motor clockwise
  //Serial.println("Vrx_int");
  //Serial.println(Vrx_int);
  //Serial.println("Vry_int");
  //Serial.println(Vry_int);

  // Analog watch
  if (Vry_int > 768 + 128) {
    Serial.println("Rotating clockwise motor A");
    Serial.println(Vrx_int);
    step4(delays, 'A');
    step3(delays, 'A');
    step2(delays, 'A');
    step1(delays, 'A');

  } else if (Vry_int < 256 - 128) {
    Serial.println("Rotating counterclockwise motor A");
    Serial.println(Vrx_int);
    step1(delays, 'A');
    step2(delays, 'A');
    step3(delays, 'A');
    step4(delays, 'A');
  }
  // If input is "ccw", rotate the motor counterclockwise

  if (Vrx_int > 768 + 128) {
    Serial.println("Rotating clockwise motor B");
    Serial.println(Vry_int);
    step4(delays, 'B');
    step3(delays, 'B');
    step2(delays, 'B');
    step1(delays, 'B');

  } else if (Vrx_int < 256 - 128) {
    Serial.println("Rotating counterclockwise motor B");
    Serial.println(Vry_int);
    step1(delays, 'B');
    step2(delays, 'B');
    step3(delays, 'B');
    step4(delays, 'B');
  }

  //blower control
  Serial.print("sw_int ");
  Serial.println(sw_int);

  if (sw_int < 10) {

    if (button_pressed = true) {
      time_0 = millis();
      hold_ms += time_0 - time_1;
    }


    button_pressed = true;
  } else if (sw_int > 100) {


    // click and hold to turn on and off the blower
    if (hold_ms > 500) {

      fan_on = true;
      analogWrite(H_in1, 255);

      if (blower_on == true) {  // turning off
        digitalWrite(relay_sw, HIGH);
        delay(1500);
        digitalWrite(relay_sw, LOW);
        blower_on = false;
      } else if (blower_on == false) {  // turning on
        digitalWrite(relay_sw, HIGH);
        delay(300);
        digitalWrite(relay_sw, LOW);
        blower_on = true;
      }
      //just a click to turn on and off the fan
    } else if (hold_ms > 100) {
      if (fan_on) {
        fan_on = false;
      } else {
        fan_on = true;
      }
    }

    button_pressed = false;
    hold_ms = 0;
  }
  time_1 = millis();
  if (fan_on) {
    analogWrite(H_enable, 255);
  } else {
    analogWrite(H_enable, 30);
  }
  Serial.println("hold_ms");
  Serial.println(hold_ms);
}
