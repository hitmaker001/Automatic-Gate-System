#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <Keypad.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo gateServo;

String password = "3456";
String inputPassword = "";

const byte ROWS = 4;
const byte COLS = 4;

char Keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(makeKeymap(Keys), rowPins, colPins, ROWS, COLS);

int buzzer = 11;
int greenLED = 12;
int redLED = 13;

void setup() {
  Serial.begin(9600);

  pinMode(buzzer, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  gateServo.attach(10);
  gateServo.write(0);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Automatic Gate");
  Serial.println("Automatic Gate");

  lcd.setCursor(0,1);
  lcd.print("Enter Password");
  Serial.println("Enter Password");

  delay(2000);
  lcd.clear();
}

void loop() {
  char Key = Keypad.getKey();

  if (Key) {
    lcd.setCursor(0,0);
    lcd.print("Password: ");

    if (Key == '#') {
      checkPassword();
    }
    else if (Key == '*') {
      inputPassword = "";
      lcd.clear();
      lcd.print("Cleared");
      Serial.println("Cleared");
      delay(1000);
      lcd.clear();
    }
    else {
      inputPassword += Key;
      lcd.setCursor(inputPassword.length()-1,1);
      lcd.print("*");
      Serial.println(Key);
    }
  }
}
void checkPassword() {
  lcd.clear();

  if (inputPassword == password) {
    lcd.print("Access Granted");
    Serial.println("Access Granted");

    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);

    gateServo.write(90);  
    delay(3000);

    gateServo.write(0);    
    digitalWrite(greenLED, LOW);
  }
  else {
    lcd.print("Wrong Password");
    Serial.println("Wrong Password");

    digitalWrite(redLED, HIGH);
    digitalWrite(buzzer, HIGH);

    delay(2000);

    digitalWrite(redLED, LOW);
    digitalWrite(buzzer, LOW);
  }

  inputPassword = "";
  delay(1000);
  lcd.clear();
}