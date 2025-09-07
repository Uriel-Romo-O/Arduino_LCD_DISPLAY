#include "FuncAnt.hpp"
#include "msgPrint.hpp"
#include <Arduino.h>
#include <LiquidCrystal.h>
#include <Keypad.h>
#include <EEPROM.h>
#include <DHT.h>

void salir();
void puntero(short contadora);
//Funciones del DHt
DHT dht(DHT11_S,DHT11);
//Funciones del mutikey
unsigned long loopCount;
unsigned long startTime;
String msg;
const byte ROWS = 4; //four rows
const byte COLS = 4; //three columns
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'},
};
byte rowPins[ROWS] = {9, 8, 7, 6}; //connect to the row pinouts of the keypad
byte colPins[COLS] = {5, 4, 3, 2}; //connect to the column pinouts of the keypad

Keypad keypad = Keypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS );
//
const int rs=A3,en=11,d4=12,d5=13,d6=14,d7=15;
LiquidCrystal lcd(rs,en,d4,d5,d6,d7);
//Funcion map para los sensores
float map2(float x, float in_min, float in_max, float out_min, float out_max)
{
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}  
//Datos para las pilas
float t=0,h=0,vv=1;
struct Elemento{
  float temperatura;
  //Paso por referencia *&
  //* direccion
  //& indireccion
  Elemento *next;
};
int An0 = A0;
float Temp = 0;
Elemento *pila = NULL;
int i3=0,e=0;
void Push(Elemento *&pila,float n){
  Elemento *Elemento_nuevo = new Elemento();
  Elemento_nuevo->temperatura = n;
  Elemento_nuevo->next = pila;
  pila= Elemento_nuevo;
}
//Funciones para las pilas
void Pop(Elemento *&pila,float &n){
  Elemento *aux = pila;
  n = aux->temperatura;
  pila = aux->next;
  delete aux;
}
void loopPila(float Temp) {
    Push(pila,Temp);
    i3++;
}
void showPila(float Temp){
 if(i3>=8){
    lcd.clear();
    lcd.setCursor(0, 0);
    i3=0;
    while(pila != NULL){
      Pop(pila,Temp);
      if(pila != NULL){
        if(i3 == 2){
          e++;
          i3=0;
          lcd.setCursor(0,e);
        }
      lcd.print(Temp);
      lcd.print("-");
      i3++;
      }
      else{
        delay(1000);
        i3=1;
        e=0;
      }    
    }
    lcd.clear();
  }
}
//
//Datos para las listas enlazadas
typedef struct Nodo{
    float valor;
    struct Nodo* sig;
}Nodo;
Nodo* p=NULL;
void agregar(Nodo **p,float v){
    Nodo *nuevo = (Nodo *)malloc(sizeof(Nodo));
    nuevo ->valor = v;
    nuevo->sig=NULL;

    if(*p==NULL){
        *p=nuevo;
    }
    else{
        Nodo * aux=*p;
        while(aux ->sig != NULL){
            aux=aux->sig;
        }
        aux->sig=nuevo;
    }
}
//Borrar memoria dinaica de la lista

void liberar(Nodo ** p){
    while(*p != NULL){
        Nodo * prox = (*p)->sig;
        free(*p);
        *p=prox;
    }
}

//Buscar un elemento en la lista

Nodo* buscar(Nodo* p, float v){
    Nodo* aux =p;
    while((aux!=NULL)&&(aux->valor!=v)){
        aux = aux->sig;
    }
    return aux;
}

//Eliminar elementos de una lista

void eliminar(Nodo** p, float v){
    Nodo* aux=*p;
    Nodo* ant=NULL;

    while((aux!=NULL)&&(aux->valor!=v)){
        ant=aux;
        aux = aux->sig;
    }

    if(aux != NULL){
        if(ant!=NULL){
            ant->sig=aux->sig;
        }
        else{
            *p=aux->sig;
        }
        free(aux);
    }
}
void mostrar(Nodo *p){
  short iterador=0;
  float aux;
  lcd.clear();
    if(p==NULL){
        lcd.print("La lista enlazada esta vacia\n");
        delay(2000);
    }
    while(p!=NULL){
      aux=p->valor;
        //lcd.setCursor(0,0);
        lcd.print(aux);
        lcd.print(" ");
        p=p->sig;
        iterador++;
        //Delay con funcion millis
        while(1){
          startTime=millis();
          if(startTime -loopCount>= 1000){
          loopCount=startTime;
          break;
        }
      }
    }
    lcd.clear();
    minimenu1(lcd);
    puntero(3);
}

//
//Datos para las colas 
struct ElementoC{
  float temperatura;
  //Paso por referencia *&
  //* direccion
  //& indireccion
  ElementoC *next;
};
void pushC(ElementoC *&inicio,ElementoC *&final,float valor){
  ElementoC *Elemento_nuevo = new ElementoC();//reservar memoria
  Elemento_nuevo->temperatura=valor;
  Elemento_nuevo->next=NULL;

  if(inicio == NULL){
    inicio = Elemento_nuevo;
  }
  else{
    final->next = Elemento_nuevo;
  }

  final = Elemento_nuevo;

}
void Pull(ElementoC *&inicio,ElementoC *&final,float &valor){
  valor = inicio->temperatura;
  ElementoC *aux = inicio;
  if(inicio == final){
    inicio = NULL;
    final = NULL;
  }
  else{
    inicio = inicio->next;
  }
  delete aux;
}
int An01 = A0;
float Temp3 = 0;

ElementoC *inicio = NULL;
ElementoC *final = NULL;

int i4=0,e2=0;
void loopColas(float Temp) {
  pushC(inicio,final,Temp);
  i4++;
}
void showCol(float Temp){
 if(i4>=8){
  lcd.clear();
  lcd.setCursor(0, 0);
   i4=0;
   while(inicio != NULL){
       Pull(inicio,final,Temp);
     if(final != NULL){
       if(i4 == 2){
        e2++;
        i4=0;
        lcd.setCursor(0,e2);
       }
     lcd.print(Temp);
     lcd.print("-");
    i4++;
     }
    else{
      delay(1000);
    i4=1;
      e2=0;
     }    
  }
    lcd.clear();
  }
}
//
char key;
//Puntero nulo del MALLOC
void *arrays=NULL;
float *arrays_c=NULL;
float *arrays_T=NULL;
float *arrays_h=NULL;
//Variables para el menu
int i=0;
//Funciones de la memoria dinamica
void mallocc(){
  arrays= malloc(sizeof(float));
  arrays_c=malloc(sizeof(float));
  arrays_T=malloc(sizeof(float));
  arrays_h=malloc(sizeof(float));
}
void lib_mem(){
  free(arrays_c);
  free(arrays_c);
  arrays_c=NULL;
  arrays_c=NULL;
  free(arrays_T);
  arrays_T=NULL;
  free(arrays_h);
  arrays_h=NULL;
  mallocc();
}
void serup(){
  //initDHT();
  Serial.begin(9600);
  dht.begin();
  Push(pila,Temp);
  loopCount = 0;
  startTime = millis();
  msg = "";
  lcd.begin(20,4);
  lcd.setCursor(0,0);
  lcd.print("   Proyecto 6");
  lcd.setCursor(0,1);
  lcd.print("Colas Filas y Listas");
  lcd.setCursor(0,2);
  lcd.print("Integrantes:");
  lcd.setCursor(0,3);
  lcd.print("ALX, OLLI, URI");
  delay(1000);
  lcd.clear();
  mallocc();
  EEPROM.begin();
}

//variable contadora del menu
short qs=1,estadoA=0,estadoP;
//Funcion que controla al punto
void puntero(short contadora){
  switch(contadora){
    case 1: if(estadoP != estadoA)lcd.clear();estadoP=estadoA;minimenu1(lcd);lcd.setCursor(18,0);lcd.print("<");lcd.setCursor(18,1);lcd.print(" ");lcd.setCursor(18,2);lcd.print(" ");break;
    case 2: lcd.setCursor(18,1);lcd.print("<");lcd.setCursor(18,2);lcd.print(" ");lcd.setCursor(18,0);lcd.print(" ");break;
    case 3: lcd.setCursor(18,2);lcd.print("<");lcd.setCursor(18,3);lcd.print(" ");lcd.setCursor(18,1);lcd.print(" ");break;
    case 4: lcd.setCursor(18,3);lcd.print("<");lcd.setCursor(18,0);lcd.print(" ");lcd.setCursor(18,2);lcd.print(" ");break;
    case 5: if(estadoP != estadoA)lcd.clear();estadoP=estadoA;minimenu2(lcd);lcd.setCursor(18,0);lcd.print("<");lcd.setCursor(18,1);lcd.print(" ");lcd.setCursor(18,3);lcd.print(" ");break;
    case 6: if(estadoP != estadoA)lcd.clear();estadoP=estadoA;minimenu2(lcd);lcd.setCursor(18,1);lcd.print("<");lcd.setCursor(18,0);lcd.print(" ");lcd.setCursor(18,2);lcd.print(" ");break;
  }
}
void guardMemDin(float temp,float humedad,float volts,short k){
  //Mem Dinamica
arrays_c=realloc(arrays_c,k+1*sizeof(float));
arrays_T=realloc(arrays_T,k+1*sizeof(float));
arrays_h=realloc(arrays_T,k+1*sizeof(float));

if(isnan(volts)){arrays_c[k]=0.0;}
else{arrays_c[k]=volts;}
  

if(isnan(temp)){arrays_T[k]=0.0;}
else{arrays_T[k]=temp;}
  

if(isnan(humedad)){arrays_h[k]=0.0;}
else{arrays_h[k]=humedad;}
  
}
void captura(){
  short k=0;
  pinMode(VOLTIMETRO,INPUT);
  dht.begin();
  while(k<8){
  if (keypad.getKeys())
  {
      for (int i=0; i<LIST_MAX; i++)   // Scan the whole key list.
      {
          if ( keypad.key[i].stateChanged )   // Only find keys that have changed state.
          {
              switch (keypad.key[i].kstate) {  // Report active key state : IDLE, PRESSED, HOLD, or RELEASED
                  case PRESSED:
                  msg = " PRESSED";
              break;
                  case HOLD:
                  msg = " HOLD";
              break;
                  case RELEASED:
                  msg = " RELEASED";
              break;
                  case IDLE:
                  msg = " IDLE";
              }
           
            }
            if(keypad.key[i].kchar == 'B' && msg ==" RELEASED"){
              // Funcion lista enlazada
              agregar(&p,map2(analogRead(VOLTIMETRO),0,1023,0,5));
              // Funcion Pila
              loopPila(t);
              // Funcion cola
              loopColas(h);
              //Mem dinamica
              //guardMemDin(t,h,analogRead(VOLTIMETRO),k);
              // Mostar iteraror
              lcd.clear();
              lcd.setCursor(18, 0);
              lcd.print("i");
              lcd.setCursor(18, 1);
              lcd.print(k+1);
              k++;
              Serial.print(k);
            }
          }
      }
      if(keypad.key[i].kchar == 'D' && msg ==" RELEASED"){
        k=8;
        salir();
      }
      startTime=millis();
      if(startTime - loopCount >= 2000 ){
        loopCount = startTime;
        h=dht.readHumidity();
        t=dht.readTemperature();
      }
      //Volts
      printVolts(lcd,Temp);
      //Temp
      printT(lcd,t);
      //Humedad
      printH(lcd, h);
  }
  lcd.clear();
  minimenu1(lcd);
  puntero(qs);
}
void salir(){
  free(inicio);
  free(pila);
  free(p);
  p=NULL;
  inicio=NULL;
  final=NULL;
  pila=NULL;
  i=0;
  t=0;h=0;vv=1;
  An0 = A0;
  Temp=0;
  i3=0;e=0;
  An01 = A0;
  Temp3 = 0;
  i4=0;e2=0;
  salMsg(lcd);
}
void imprimirEEPROM(int c){
  float aux;
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Los valores son");
  for(int ss=0; ss<8; ss++){
    EEPROM.get(c+ss*32, aux);
    lcd.setCursor(0,1);
    lcd.print(aux);
    // startTime=millis();
    // loopCount=0;
    // while(startTime-loopCount>= 1000){
    //   loopCount= startTime;
    // }
    delay(500);
  }
  lcd.clear();
}
void selSubMenu(short i, String msg,char ss){
  short k=1;
  if(ss== 'A' && msg ==" RELEASED"){
    String ms2;
    bool k1=true;
        
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("1 V, 2 H, 3 T");
    short k;
    while(k1){//While que se esta trabajando
        if(keypad.getKeys()){//De aqui
        for (int i=0; i<LIST_MAX; i++)   // Scan the whole key list.
          {
          if ( keypad.key[i].stateChanged )   // Only find keys that have changed state.
          {
          switch (keypad.key[i].kstate) {  // Report active key state : IDLE, PRESSED, HOLD, or RELEASED
              case PRESSED:
              ms2 = " PRESSED";
          break;
              case HOLD:
              ms2 = " HOLD";
          break;
              case RELEASED:
              ms2 = " RELEASED";
          break;
              case IDLE:
              ms2 = " IDLE";
          }
      
        }
        if(keypad.key[i].kchar == '1' && ms2 ==" RELEASED"){
          short iterador=0;
          float aux;
          lcd.clear();
            if(p==NULL){
                lcd.print("La lista enlazada esta vacia\n");
                delay(1000);
            }
            while(p!=NULL){
              aux=p->valor;
                lcd.print(aux);
                EEPROM.put(iterador*32,aux);
                p=p->sig;
                iterador++;
                //Delay con funcion millis
                while(1){
                  startTime=millis();
                  if(startTime -loopCount>= 1000){
                  loopCount=startTime;
                  break;
                }
              }
            }
        k1=false;
        }
        else if(keypad.key[i].kchar == '2' && ms2 ==" RELEASED"){//humedad
          lcd.clear();
          lcd.setCursor(0, 0);
          float h;
          i4=0;
          int iter1=0;
          while(inicio != NULL){
              Pull(inicio,final,h);
            if(final != NULL){
              if(i4 == 2){
                e2++;
                i4=0;
                lcd.setCursor(0,e2);
              }
            EEPROM.put(257+iter1*32,h);
            iter1++;
            lcd.print(h);
            lcd.print("-");
            i4++;
            }
            else{
              delay(1000);
            i4=1;
              e2=0;
            }    
          }
            lcd.clear();
          
        //
          k1=false;
        }
        else if(keypad.key[i].kchar == '3' && ms2 ==" RELEASED"){
          lcd.clear();
          lcd.setCursor(0, 0);
          i3=0;
          int iter2=0;
          while(pila != NULL){
            Pop(pila,Temp);
            if(pila != NULL){
              if(i3 == 2){
                e++;
                i3=0;
                lcd.setCursor(0,e);
              }
            lcd.print(Temp);
            EEPROM.put(514+iter2*32,Temp);
            iter2++;
            lcd.print("-");
            i3++;
            }
            else{
              delay(1000);
              i3=1;
              e=0;
            }    
          }
          lcd.clear();
           
          //break;
          lcd.print("bandera");
          k1=false;
        }   
      }//Fin del for
    }//Fin del if
    }//Fin del while
    lcd.clear();
  }
  else if(ss == '1' && msg ==" RELEASED"){
    imprimirEEPROM(0);
    
  }
  else if(ss == '2' && msg ==" RELEASED"){
    imprimirEEPROM(257);
  }
  else if(ss == '3' && msg ==" RELEASED"){
    imprimirEEPROM(514);
  }
}
void guardar(){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Desea Guardar?");
  lcd.setCursor(0,1);
  lcd.print("A Si, B No");
  lcd.setCursor(0,3);
  lcd.print("Cons? 1T, 2H, 3V");
  short k=1;
  while(k){
    lcd.setCursor(0,0);
    lcd.print("Desea Guardar?");
    lcd.setCursor(0,1);
    lcd.print("A Si, B No");
    lcd.setCursor(0,3);
    lcd.print("Cons? 1V, 2H, 3T");
    if (keypad.getKeys())
    {
        for (int i=0; i<LIST_MAX; i++)   // Scan the whole key list.
        {
            if ( keypad.key[i].stateChanged )   // Only find keys that have changed state.
            {
                switch (keypad.key[i].kstate) {  // Report active key state : IDLE, PRESSED, HOLD, or RELEASED
                    case PRESSED:
                    msg = " PRESSED";
                break;
                    case HOLD:
                    msg = " HOLD";
                break;
                    case RELEASED:
                    msg = " RELEASED";
                break;
                    case IDLE:
                    msg = " IDLE";
                }
            
              }
              //seleccsubmenu(i,msg);
              if(keypad.key[i].kchar == 'D' && msg == " RELEASED"){
                k=0;
              }
              selSubMenu(i,msg,keypad.key[i].kchar);
              lcd.setCursor(0, 18);
              lcd.print("=");
              msg="";
            }
        }
  }
  lcd.clear();
  minimenu2(lcd);
}
void llamaFunc(short c,String mensaje){
  if(c == 1 && mensaje == "HOLD."){
    lcd.clear();
    mostrar(p);
  }
  else if(c == 2 && mensaje == "HOLD."){
    lcd.clear();
    showPila(t);
  }
  else if(c == 3 && mensaje == "HOLD."){
    lcd.clear();
    showCol(h);
  }
  else if(c == 4 && mensaje == "HOLD." ){
    lcd.clear();
    captura();
  }
  else if(c == 5 && mensaje == "HOLD."){
    lcd.clear();
    guardar();
  }
  else if(c == 6 && mensaje == "HOLD."){
    lcd.clear();
    salir();
  }
  //msg="p";
}

void men2(){
  if(qs >= 1 && qs <=4){
    minimenu1(lcd);
  }
  else if(qs>=5 && qs <=6){
    minimenu2(lcd);
  }
  if (keypad.getKeys())
  {
      estadoP=1;
      for (int i=0; i<LIST_MAX; i++)   // Scan the whole key list.
      {
          if ( keypad.key[i].stateChanged )   // Only find keys that have changed state.
          {
              switch (keypad.key[i].kstate) {  // Report active key state : IDLE, PRESSED, HOLD, or RELEASED
                  case PRESSED:
                  msg = "PRESSED.";
              break;
                  case HOLD:
                  msg = "HOLD.";
              break;
                  case RELEASED:
                  msg = "RELEASED.";
              break;
                  case IDLE:
                  msg = "IDLE.";
              }
            
            }//Fin del for
              if(keypad.key[i].kchar == 'B' && msg =="RELEASED."){
                if(qs>=6){
                  //estadoA=1;
                  qs=0;
                }
                qs++;
              }
              else if(keypad.key[i].kchar == 'A' && msg =="RELEASED."){
                qs--;
                if(qs<1){
                  estadoP=1;
                  qs=6;
                }
              }
              //Funcion del puntero
              puntero(qs);
              //Funcion que llama a las otras funciones
              llamaFunc(qs,msg);
              msg="";
          }
      }

}