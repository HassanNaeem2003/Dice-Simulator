/****************************************************
 * Project: Digital Dice Simulator
 * Description: Press the button to roll a dice.
 *              Potentiometer adjusts roll speed.
 * Components:
 * - Arduino Uno
 * - Push Button
 * - 10k Potentiometer
 * - 16x2 LCD
 ****************************************************/

#include <LiquidCrystal.h>

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

const int buttonPin = 7;
const int potPin = A0;

int buttonState = 0;
bool rolling = false;

void setup() {
  Serial.begin(9600);
  lcd.begin(16,2);
  pinMode(buttonPin, INPUT_PULLUP);
  lcd.print("Digital Dice");
  lcd.setCursor(0,1);
  lcd.print("Press Button...");
}

void loop() {
  buttonState = digitalRead(buttonPin);

  if (buttonState == LOW && !rolling) {
    rolling = true;

    // Read potentiometer to adjust roll speed (10-100ms per change)
    int potValue = analogRead(potPin);
    int rollDelay = map(potValue, 0, 1023, 10, 100);

    int finalNumber = 1;

    // Simulate rolling animation
    for (int i=0; i<15; i++) {
      int number = random(1,7); // Random 1-6
      lcd.setCursor(0,0);
      lcd.print("Rolling...     ");
      lcd.setCursor(0,1);
      lcd.print("Number: ");
      lcd.print(number);
      lcd.print("   "); // Clear extra
      delay(rollDelay);
      finalNumber = number;
    }

    // Show final number
    lcd.setCursor(0,0);
    lcd.print("Final Result!  ");
    lcd.setCursor(0,1);
    lcd.print("Number: ");
    lcd.print(finalNumber);
    lcd.print("       ");

    Serial.print("Dice Rolled: ");
    Serial.println(finalNumber);

    // Wait until button is released to roll again
    while(digitalRead(buttonPin) == LOW) { delay(10); }
    rolling = false;
  }
}
