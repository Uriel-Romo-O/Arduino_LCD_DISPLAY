#include "msgPrint.hpp"
#include "FuncAnt.hpp"
#include <LiquidCrystal.h>
#include <Arduino.h>

void printVolts(LiquidCrystal lcd,float temp){
        //Volts
      lcd.setCursor(0, 0);
      lcd.print("Captura datos");
      lcd.setCursor(0, 1);
      lcd.print("Voltaje=");
      lcd.setCursor(10, 1);
      lcd.print(map2(analogRead(VOLTIMETRO),0,1023,0,5));
}
void printT(LiquidCrystal lcd,float t){
      lcd.setCursor(0, 2);
      lcd.print("Temp=");
      lcd.setCursor(10, 2);
      lcd.print(t);
}
void printH(LiquidCrystal lcd,float h){
      lcd.setCursor(0, 3);
      lcd.print("Humedad=");
      lcd.setCursor(10, 3);
      lcd.print(h);
}
//Esta funcion la ocupa la funcion men2 para dibujar la primera parte del menu

void minimenu1(LiquidCrystal lcd){
  lcd.setCursor(0, 0);
  lcd.print("Listas enlazadas");
  lcd.setCursor(0, 1);
  lcd.print("Pilas");
  lcd.setCursor(0, 2);
  lcd.print("Colas");
  lcd.setCursor(0, 3);
  lcd.print("Capturar");
}
void minimenu2(LiquidCrystal lcd){
  lcd.setCursor(0, 0);
  lcd.print("Guardar");
  lcd.setCursor(0, 1);
  lcd.print("Salir");
}
void salMsg(LiquidCrystal lcd){
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Se limpio la memoria");
  delay(2000);
  minimenu1(lcd);
}