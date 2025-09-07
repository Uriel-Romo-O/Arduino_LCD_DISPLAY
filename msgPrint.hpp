#ifndef msgPrint_HPP
#define msgPrint_HPP
#include <LiquidCrystal.h>
void printVolts(LiquidCrystal lcd,float temp);
void printT(LiquidCrystal lcd,float t);
void printH(LiquidCrystal lcd,float h);
void minimenu1(LiquidCrystal lcd);
void minimenu2(LiquidCrystal lcd);
void salMsg(LiquidCrystal lcd);
#endif