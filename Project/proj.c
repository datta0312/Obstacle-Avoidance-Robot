// Obstacle Avoidance Robot with Ultrasonic Sensor, Motors, Buzzer, and LEDs
// Concepts used: loops, functions, arrays, pointers, structures, unions, and files

// Pin definitions
const int echoPin = 7;
const int trigPin = 6;
const int buzzerPin = 8;  // Buzzer pin
const int ledPin = 9;     // LED for visual feedback

// Motor pins stored in arrays
const int motorPins[4] = {2, 3, 4, 5};  // {lm1, lm2, rm1, rm2}

// Structure to store sensor and motor states
struct RobotState {
  long distance;       // Distance to obstacle (in cm)
  bool alarmActive;    // State of the alarm (true = active, false = inactive)
};

// Union to store distance data in different forms (raw and calculated)
union SensorData {
  long raw;            // Raw data from the sensor
  float distance_cm;   // Calculated distance in cm
};

RobotState robot;        // Create a robot state instance
SensorData sensorData;   // Create a sensor data instance

// Setup function - Initialize all necessary pins
void setup() {
  // Set motor pins as output
  for (int i = 0; i < 4; i++) {
    pinMode(motorPins[i], OUTPUT);
  }

  // Set sensor, buzzer, and LED pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);  // Buzzer pin as output
  pinMode(ledPin, OUTPUT);     // LED pin as output

  // Initialize robot state
  robot.alarmActive = false;

  Serial.begin(9600);  // Initialize serial communication for debugging
}1

// Main loop function - Continuously checks distance and responds
void loop() {
  // Measure distance using ultrasonic sensor and store in structure
  robot.distance = getDistance();

  // Check distance and control robot movement
  if (robot.distance < 20) {  // If obstacle is closer than 20 cm
    stopBot();
    goBack();
    turnLeft();

    // Activate alarm if not already active
    if (!robot.alarmActive) {
      activateAlarm();
      robot.alarmActive = true;  // Mark alarm as active
      digitalWrite(ledPin, HIGH);  // Turn LED on for visual warning
    }
  } else {
    goStraight();

    // Deactivate alarm if currently active
    if (robot.alarmActive) {
      deactivateAlarm();
      robot.alarmActive = false;  // Mark alarm as inactive
      digitalWrite(ledPin, LOW);  // Turn LED off when no obstacle
    }
  }

  // Display distance on the Serial Monitor
  Serial.print("Distance: ");
  Serial.print(robot.distance);
  Serial.println(" cm");
}

// Function to measure distance in cm using the ultrasonic sensor
long getDistance() {
  // Trigger the ultrasonic sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read raw sensor data (pulse duration) and store in union
  sensorData.raw = pulseIn(echoPin, HIGH);

  // Convert pulse duration to distance in cm and return
  sensorData.distance_cm = (sensorData.raw * 0.034) / 2;
  return sensorData.distance_cm;
}

// Function to move the robot forward
void goStraight() {
  Serial.println("MOVING FORWARD: NOTHING AHEAD");
  driveMotors(HIGH, LOW, HIGH, LOW);  // Move forward by driving both motors
}

// Function to move the robot backward for 1 second
void goBack() {
  Serial.print("REVERSING: ");
  Serial.print(robot.distance);
  Serial.println(" cm");
  driveMotors(LOW, HIGH, LOW, HIGH);  // Move backward
  delay(1000);  // Reverse for 1 second
  stopBot();  // Stop after reversing
}

// Function to stop the robot
void stopBot() {
  Serial.println("STOPPED: OBSTACLE AHEAD");
  driveMotors(LOW, LOW, LOW, LOW);  // Stop both motors
}

// Function to turn the robot left
void turnLeft() {
  Serial.print("TURNING LEFT: ");
  Serial.print(robot.distance);
  Serial.println(" cm");
  driveMotors(LOW, LOW, HIGH, LOW);  // Stop left motor, move right motor
  delay(1000);  // Turn for 1 second
  stopBot();  // Stop after turning
}

// Helper function to control motors using arrays and pointers
void driveMotors(int lm1State, int lm2State, int rm1State, int rm2State) {
  int motorStates[4] = {lm1State, lm2State, rm1State, rm2State};  // Store motor states in array
  for (int i = 0; i < 4; i++) {
    digitalWrite(motorPins[i], motorStates[i]);  // Set motor pins based on state
  }
}

// Function to activate the alarm (buzzer)
void activateAlarm() {
  Serial.println("ALARM ACTIVATED: OBSTACLE TOO CLOSE");
  // Generate a "beep beep" sound with the buzzer
  for (int i = 0; i < 5; i++) {  // Repeat 5 times
    tone(buzzerPin, 1000);  // Frequency in Hertz (1000 Hz)
    delay(200);  // Sound duration
    noTone(buzzerPin);  // Stop sound
    delay(200);  // Silence duration
  }
}

// Function to deactivate the alarm (buzzer)
void deactivateAlarm() {
  noTone(buzzerPin);  // Turn off the buzzer
  Serial.println("ALARM DEACTIVATED: CLEAR PATH");
}

