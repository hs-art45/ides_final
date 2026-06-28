#include <Servo.h>

//Upper servo (port 10)
Servo ServoA;
const int servoPinA = 10;

//Lower servo (port 9)
Servo ServoB;
const int servoPinB = 9;

//Upper IR sensor (port A1)
const int irPinA = A1;
int lastSensorStateA = HIGH; 

//Lower IR sensor(port A0)
const int irPinB = A0; 
int lastSensorStateB = HIGH; 

const byte P_HEADER = 0xAA; // 'AA' in hex representation
const byte P_END    = 0x55; // '55' in hex representation

void setup() {
  Serial.begin(9600);
  pinMode(irPinA, INPUT);
  pinMode(irPinB, INPUT);

  ServoA.attach(servoPinA);
  ServoB.attach(servoPinB);
}

void loop() {
  int currentSensorStateA = digitalRead(irPinA);
  int currentSensorStateB = digitalRead(irPinB);
  // Check if Python sent a command
  if (Serial.available() > 0) {
    char command = Serial.read(); 
    switch (command) {
      case 'A': {
        // Check if upper IR sensor is detected (LOW) before starting the sequence
        if (digitalRead(irPinA) == LOW) {
          bool repeatSequence;
          do {
            // Reset repeat flag at the start of every cycle
            repeatSequence = false;
            
            // PHASE 1: Run Servo A until Lower IR Sensor detects (LOW)
            ServoA.write(0);
            while(digitalRead(irPinB) == HIGH){
              delay(10);
            }
            delay(400);
            ServoA.write(90); // Stop Servo A
            serialsend("11");// Notify Python that Servo A finished its pass
            
            // PHASE 2: Wait for Python to give the green light via "B"
            while(true) {
              if (Serial.available() > 0) {
                char nextCommand = Serial.read();
                if (nextCommand == 'B') {
                  ServoB.write(180);
                  // Loop while Lower Sensor is blocked (LOW)
                  while(digitalRead(irPinB) == LOW) {
                    // Active Monitoring for Upper Sensor Trigger Condition
                    if (digitalRead(irPinA) == LOW) {
                      repeatSequence = true; // repeat the whole sequence
                    }
                    delay(10);
                  }
                  delay(1000);
                  ServoB.write(90); // Stop Servo B (Lower Sensor has cleared / gone HIGH)
                  serialsend("22"); // Notify Python Servo B is done
                  break;
                }
              }
              delay(10);
            }
          // LOOP CONDITION: If repeatSequence is true, jump back to PHASE 1
          } while (repeatSequence == true); 

        } else {          
          serialsend("1");// If upper IR sensor is NOT detected, send "1" to serial monitor
        }
        break;
      }
        
      default:
        Serial.println("Unknown command received.");
        break;
    }
    delay(1000);
  }
  lastSensorStateA = currentSensorStateA;
  lastSensorStateB = currentSensorStateB;
}

void serialsend(String text) {
  int textLength = text.length();
  byte checksum = 0;

  // 1. Calculate checksum by adding up the length byte and all text characters
  checksum += (byte)textLength;
  for (int i = 0; i < textLength; i++) {
    checksum += (byte)text[i];
  }
  checksum = checksum & 0xFF; // Constrain to 8-bit

  // 2. Blast the complete frame down the serial pipe
  Serial.write(P_HEADER); // Header('AA')
  Serial.write(textLength);    // Length of the payload string
  
  for (int i = 0; i < textLength; i++) {
    Serial.write(text[i]);     // The string characters themselves
  }
  
  Serial.write(checksum);      // Checksum
  Serial.write(P_END);    // End ('55')
}
