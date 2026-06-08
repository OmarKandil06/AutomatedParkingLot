#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// Initialize LCD and Servo
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo myservo;

// Pin Definitions
const int IR1 = 2;      
const int IR2 = 3;      
const int servoPin = 4; 

// Variables
int Slot = 4;           
int flag1 = 0;          
int flag2 = 0;          

void setup() {
  Serial.begin(9600);
  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);
  myservo.attach(servoPin);
  
  lcd.init();
  lcd.backlight();
  
  // Start CLOSED (90)
  myservo.write(90);
  
  lcd.setCursor(0, 0);
  lcd.print("  PARKING SYSTEM ");
  lcd.setCursor(0, 1);
  lcd.print("  SLOTS: 4/4    ");
  delay(2000);
  lcd.clear();
}

void loop() {
  // 1. CAR ENTRANCE
  if (digitalRead(IR1) == LOW && flag1 == 0) {
    if (Slot > 0) {
      flag1 = 1;
      if (flag2 == 0) {
        myservo.write(170); // OPEN
        Slot = Slot - 1;   
      }
    } else {
      lcd.setCursor(0, 0);
      lcd.print(" SORRY! PARKING ");
      lcd.setCursor(0, 1);
      lcd.print("      FULL      ");
      delay(1500);
      lcd.clear();
    }
  }

  // 2. CAR EXIT (The Fix is here!)
  if (digitalRead(IR2) == LOW && flag2 == 0) {
    flag2 = 1;
    if (flag1 == 0) {
      myservo.write(170); // OPEN
      
      // ONLY increase if we are below the max capacity of 4
      if (Slot < 4) {
        Slot = Slot + 1;
      }
    }
  }

  // 3. RESET AND CLOSE
  if (flag1 == 1 && flag2 == 1) {
    delay(1000);        
    myservo.write(90); // CLOSE
    
    if (digitalRead(IR1) == HIGH && digitalRead(IR2) == HIGH) {
      flag1 = 0;
      flag2 = 0;
    }
  }

  // 4. DISPLAY
  lcd.setCursor(0, 0);
  lcd.print("    WELCOME!    ");
  lcd.setCursor(0, 1);
  lcd.print("Available: ");
  lcd.print(Slot);
  lcd.print("   "); 
}