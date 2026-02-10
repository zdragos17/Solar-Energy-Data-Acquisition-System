#include <LiquidCrystal.h>

// LCD Keypad Shield
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

const int ldrPin = A8;
const float rezistenta = 1000.0; // 1k ohm

void setup() {
  lcd.begin(16, 2);
  lcd.print("Pornire...");
  delay(1000);
  lcd.clear();

  Serial.begin(9600);
}

void loop() {
  int valoare = analogRead(ldrPin);
  float tensiune = valoare * (5.0 / 1023.0);      
  float curent = tensiune / rezistenta;           
  float putere = tensiune * curent;               

  int luminaProcent = map(valoare, 0, 1023, 0, 100); 
  float curent_mA = curent * 1000;                   
  float putere_mW = putere * 1000;                   

  lcd.setCursor(0, 0);
  lcd.print("L:");
  lcd.print(luminaProcent);
  lcd.print("% ");

  lcd.print("V:");
  lcd.print(tensiune, 1);

  
  lcd.setCursor(0, 1);
  lcd.print("I:");
  lcd.print(curent_mA, 0);
  lcd.print("mA ");

  lcd.print("P:");
  lcd.print(putere_mW, 0);
  lcd.print("mW");
//pt debugging
  Serial.print("Val brut: ");
  Serial.print(valoare);
  Serial.print(" | Lumin: ");
  Serial.print(luminaProcent);
  Serial.print("% | V: ");
  Serial.print(tensiune, 2);
  Serial.print("V | I: ");
  Serial.print(curent_mA, 2);
  Serial.print("mA | P: ");
  Serial.print(putere_mW, 2);
  Serial.println("mW");

  delay(5000);
}
