#include <Servo.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>


LiquidCrystal_I2C lcd(0x27,16,2);  // set the LCD address to 0x27 for a 16 chars and 2 line display

const int red = 2;
const int green = 3;
const int buzzer = 4;

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {6,7,8,9};
byte colPins[COLS] = {10,11,12,13};
Keypad keypad = Keypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS );

Servo myservo;

const String Password ="1234";
String inputPin = "";
byte failedPassword = 0;

void resetUI();
void checkPassword();
void lockoutSystem();

void setup() {

  myservo.attach(5);
  myservo.write(0);


  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);
  
  Wire.begin();       
  lcd.begin(16, 2);    
  lcd.backlight();

  resetUI();
}

void loop() {

  char key=keypad.getKey();

  if(key)
  {
    if(key >= '0' && key <= '9')
    {
      if(inputPin.length() < 4)
      {
        inputPin += key;
        lcd.print("*");
      }
    }
    else if (key == '#')
    {
      checkPassword();
    }
    else if (key == '*')
    {
      resetUI();
    } 
  }
}

void resetUI (){

  inputPin = "";
  digitalWrite(red, LOW);
  digitalWrite(green, LOW);
  digitalWrite(buzzer, LOW);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Enter PIN :");
  lcd.setCursor(0,1);

}


void checkPassword(){

  // Correct PIN: open the gate and clear the failed-attempt counter
  if (inputPin == Password)
  {
   failedPassword = 0;

   lcd.clear();
   lcd.setCursor(0,0);
   lcd.print("Access Granted!");

   digitalWrite(green,HIGH);
   myservo.write(90);// Open gate
   
   delay(5000);

   myservo.write(0);// Close gate

   resetUI();// Reset system

  }
  else
  {
   failedPassword++; // Count failed attempts

   lcd.clear();
   lcd.setCursor(0,0);
   lcd.print("Wrong Password!");
   digitalWrite(red,HIGH);

  // Sound the buzzer

   digitalWrite(buzzer,HIGH);
   delay(500);
   digitalWrite(buzzer,LOW);
   delay(1000);

   // Lock the system after 3 failed attempts

   if(failedPassword >= 3)
   {
    lockoutSystem();
   }
   else 
   {
   resetUI();// Reset system
   }
  }
}

void lockoutSystem(){

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("SYSTEM LOCKED!");
  
  // Count down 15 seconds
  for(int i = 15; i >= 0; i--)
  {
    lcd.setCursor(0,1);
    lcd.print("wait: ");
    lcd.print(i);
    lcd.print("s ");

    digitalWrite(red, !digitalRead(red));
    digitalWrite(buzzer, HIGH);
    delay(200);
    digitalWrite(buzzer,LOW);
    delay(800);
  }

  failedPassword = 0;   // Reset failed attempts
  resetUI();// Reset system

}
