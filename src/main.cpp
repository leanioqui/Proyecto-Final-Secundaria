// HOLA, SOY UN COMENT PARA PROBAR GIT 
//#include "FS.h"
#include <Arduino.h>
#include "Imagenes.h"
#include <SPI.h>
#include <TFT_eSPI.h>     
#include <RTClib.h>
#include <cstdlib>//libreria que usamos para convertir caracteres a enteros
#include <Preferences.h>//libreria que viene con el esp para escribir en la flash
#include "cancionesBuzzer.h"

#define ATRAS 20
#define Default 90
#define buzzer 12
#define motor1Pin1 32
#define motor1Pin2 26
#define motor2Pin1 25
#define motor2Pin2 33
#define motor3Pin1 3
#define motor3Pin2 5
#define motor4Pin1 17
#define motor4Pin2 0
#define infrarrojo 36
#define bombaAgua 14

bool verificados[4]={false,false,false,false};//son para comprobar si se setearon los valores a configurar
enum{ALARMA,PROGRAMADA,EXISTENTES,CONFIGURACION};
enum{PASTILLA_1, PASTILLA_2, PASTILLA_3, PASTILLA_4};
enum{DURACION,INTERVALO,PASTILLA,CONFIRMADO};
enum{CANCION,AGUA,MANUAL};
enum{CANCION_1, CANCION_2, CANCION_3, CANCION_4};
enum{TECLADO_PASTILLA,TECLADO_DIAS,TECLADO_HORA};
enum{ALARMA_1,ALARMA_2,ALARMA_3,ALARMA_4,BOTON_ATRAS};
enum{PROGRAMADA_1,PROGRAMADA_2,PROGRAMADA_3,PROGRAMADA_4,PROGRAMADA_5,PROGRAMADA_6,BOTON_ATRAS2};

typedef struct {//definicion de la estructura para las alarmas
  DateTime Proxima;
  uint8_t DuracionDias=0;
  uint8_t Pastilla=Default;
  uint8_t Intervalo=0;
  uint8_t CantidadPastillas=0;//sera el resultado de la division de la cantidad de dias entre las horas del intervalo
  bool Activa=false;//cuando la alarma cumpla su ciclo se desactivara
}AlarmaVar;

typedef struct {//definicion de la estructura para las alarmas
  DateTime Hora;
  uint8_t Dias[7]={Default,Default,Default,Default,Default,Default,Default};
  uint8_t Pastilla=Default;
  bool Activa=false;//cuando la alarma cumpla su ciclo se desactivara
}ProgramadaVar;

Preferences memoriaAlarma,memoriaProgramadas;//clase que permite acceder a la memoria nvs
char namespacesAlarmas [4][9]={"ALARMA_1","ALARMA_2","ALARMA_3","ALARMA_4"};
char namespacesProgramadas [6][13]={"PROGRAMADA_1","PROGRAMADA_2","PROGRAMADA_3","PROGRAMADA_4","PROGRAMADA_5","PROGRAMADA_6"};
TFT_eSPI tft = TFT_eSPI();
TaskHandle_t Task_2;
RTC_DS3231 rtc;
AlarmaVar Alarma[4];
ProgramadaVar Programadas[6];
uint8_t cantidadAgua=0,cancionElegida=0,MenuActual=Default,PantallaActual=Default,subMenu,estadoPrevio;
bool mostrarHora=true;

/*void touch_calibrate(){
 
  uint16_t calData[5];
  uint8_t calDataOK = 0;

  // Calibrate
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(20, 0);
  tft.setTextFont(2);
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  tft.println("Touch corners as indicated");

  tft.setTextFont(1);
  tft.println();

  tft.calibrateTouch(calData, TFT_MAGENTA, TFT_BLACK, 15);

  //Serial.println(); //Serial.println();
  //Serial.println("// Use this calibration code in setup():");
  //Serial.print("  uint16_t calData[5] = ");
  //Serial.print("{ ");

  for (uint8_t i = 0; i < 5; i++)
  {
    //Serial.print(calData[i]);
    if (i < 4) //Serial.print(", ");
  }

  //Serial.println(" };");
  //Serial.print("  tft.setTouch(calData);");
  //Serial.println(); //Serial.println();

  tft.fillScreen(TFT_BLACK);
 
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.println("Calibration complete!");
  tft.println("Calibration code sent to //Serial port.");

  delay(4000);
}
*/

void retrasoMillis(unsigned long tiempo) {
  unsigned long tiempoInicio = 0;
  tiempoInicio = millis();

  while (millis() - tiempoInicio < tiempo) {

  }
}

void dispensaAgua(){
  switch (cantidadAgua){

  case 0:  
  digitalWrite(bombaAgua, HIGH);
    break;

  case 50:
  digitalWrite(bombaAgua,LOW);
  retrasoMillis(1500);
  digitalWrite(bombaAgua, HIGH);
  
  case 100:
  digitalWrite(bombaAgua,LOW);
  retrasoMillis(3000);  
  digitalWrite(bombaAgua, HIGH);
    break;

  case 150:
  digitalWrite(bombaAgua, LOW);//logica negativa
  retrasoMillis(5000);
  digitalWrite(bombaAgua, HIGH);
    break;
  }
}

void botonAtras(){
  TFT_eSprite atras = TFT_eSprite(&tft);

  atras.setSwapBytes(true);
  atras.setColorDepth(8);//cantidad de color que va a tener(8 bits vamos a usar nosotros y nos funciona bien)
  atras.createSprite(40,25);//creamos el sprite en memoria especificandole su tamaño(tiene que ser minimo el mismo tamaño que la imagen, sino no la mostrara entera)
  atras.pushImage(0,0,40,25,flecha);// las coordenadas tienen que ser 0,0 porque son las coordenadas del sprite si no son 0,0 se va a dibujar desfasado(cambiarlo para probar y ver que es asi) y el tamaño de la imagen que tiene que ser el mismo que en createSprite y que imagen le vamos a estar asignado al sprite(esta funcion carga la imagen dentro del sprite)
  atras.pushSprite(0,0,TFT_TRANSPARENT);//envia la imagen a la pantalla en las coordenadas que le pasemos y el color de fondo que tendra el sprite
  atras.deleteSprite();
}

void moverMotores(uint8_t pastilla){
bool estadoPrevio;
estadoPrevio=digitalRead(infrarrojo);
  switch (pastilla){
  case 0:
    digitalWrite(motor1Pin1,HIGH);
    digitalWrite(motor1Pin2,LOW);
    retrasoMillis(120);
    while (estadoPrevio!=digitalRead(infrarrojo)){
      digitalWrite(motor1Pin1,HIGH);
      digitalWrite(motor1Pin2,LOW);
    }
    digitalWrite(motor1Pin1,LOW);
    digitalWrite(motor1Pin2,LOW);
    
  break;
  
  case 1:
    digitalWrite(motor2Pin1,HIGH);
    digitalWrite(motor2Pin2,LOW);
    retrasoMillis(120);  
    while (estadoPrevio!=digitalRead(infrarrojo)){
      digitalWrite(motor2Pin1,HIGH);
      digitalWrite(motor2Pin2,LOW);
    }
    digitalWrite(motor2Pin1,LOW);
    digitalWrite(motor2Pin2,LOW);
    
  break;

  case 2:
    digitalWrite(motor3Pin1,HIGH);
    digitalWrite(motor3Pin2,LOW);
    retrasoMillis(120);  
    while (estadoPrevio!=digitalRead(infrarrojo)){
      digitalWrite(motor3Pin1,HIGH);
      digitalWrite(motor3Pin2,LOW);
    }
    digitalWrite(motor3Pin1,LOW);
    digitalWrite(motor3Pin2,LOW);
    
  break;

  case 3:
    digitalWrite(motor4Pin1,HIGH);
    digitalWrite(motor4Pin2,LOW);
    delay(150);
    while (digitalRead(infrarrojo)!=LOW){
      digitalWrite(motor4Pin1,HIGH);
      digitalWrite(motor4Pin2,LOW);      
    }
    digitalWrite(motor4Pin1,LOW);
    digitalWrite(motor4Pin2,LOW);
      
  break;
  }
}

void dibujarRenglon(bool dosPuntos=false){
  TFT_eSprite img = TFT_eSprite(&tft);

  img.setSwapBytes(true);
  img.setColorDepth(8);//cantidad de color que va a tener(8 bits vamos a usar nosotros y nos funciona bien)
  img.createSprite(214,40);//creamos el sprite en memoria especificandole su tamaño(tiene que ser minimo el mismo tamaño que la imagen, sino no la mostrara entera)
  img.pushImage(0,0,214,40,displayBlanco);// las coordenadas tienen que ser 0,0 porque son las coordenadas del sprite si no son 0,0 se va a dibujar desfasado(cambiarlo para probar y ver que es asi) y el tamaño de la imagen que tiene que ser el mismo que en createSprite y que imagen le vamos a estar asignado al sprite(esta funcion carga la imagen dentro del sprite)
  img.pushSprite(13,60,TFT_TRANSPARENT);//envia la imagen a la pantalla en las coordenadas que le pasemos y el color de fondo que tendra el sprite
  if(dosPuntos){
    tft.setTextSize(6);
    tft.setTextColor(TFT_BLACK);
    tft.drawString(":",106,60);
  }
  img.deleteSprite();
  
}

void dibujarON_OFF(bool estado){
  TFT_eSprite img = TFT_eSprite(&tft);
  switch(estado){
  case 1: 
  img.setSwapBytes(true);
  img.setColorDepth(8);//cantidad de color que va a tener(8 bits vamos a usar nosotros y nos funciona bien)
  img.createSprite(55,29);//creamos el sprite en memoria especificandole su tamaño(tiene que ser minimo el mismo tamaño que la imagen, sino no la mostrara entera)
  img.pushImage(0,0,55,29,ON);// las coordenadas tienen que ser 0,0 porque son las coordenadas del sprite si no son 0,0 se va a dibujar desfasado(cambiarlo para probar y ver que es asi) y el tamaño de la imagen que tiene que ser el mismo que en createSprite y que imagen le vamos a estar asignado al sprite(esta funcion carga la imagen dentro del sprite)
  img.pushSprite(170,25,TFT_TRANSPARENT);//envia la imagen a la pantalla en las coordenadas que le pasemos y el color de fondo que tendra el sprite
  img.deleteSprite();
  break;

  case 0:
  img.setSwapBytes(true);
  img.setColorDepth(8);//cantidad de color que va a tener(8 bits vamos a usar nosotros y nos funciona bien)
  img.createSprite(55,29);//creamos el sprite en memoria especificandole su tamaño(tiene que ser minimo el mismo tamaño que la imagen, sino no la mostrara entera)
  img.pushImage(0,0,55,29,OFF);// las coordenadas tienen que ser 0,0 porque son las coordenadas del sprite si no son 0,0 se va a dibujar desfasado(cambiarlo para probar y ver que es asi) y el tamaño de la imagen que tiene que ser el mismo que en createSprite y que imagen le vamos a estar asignado al sprite(esta funcion carga la imagen dentro del sprite)
  img.pushSprite(170,25,TFT_TRANSPARENT);//envia la imagen a la pantalla en las coordenadas que le pasemos y el color de fondo que tendra el sprite
  img.deleteSprite();
  break;
  }
}

void dibujarTick(int fila){
  TFT_eSprite img = TFT_eSprite(&tft);

  img.setSwapBytes(true);
  img.setColorDepth(8);//cantidad de color que va a tener(8 bits vamos a usar nosotros y nos funciona bien)
  img.createSprite(45,45);//creamos el sprite en memoria especificandole su tamaño(tiene que ser minimo el mismo tamaño que la imagen, sino no la mostrara entera)
  img.pushImage(0,0,45,45,tick);// las coordenadas tienen que ser 0,0 porque son las coordenadas del sprite si no son 0,0 se va a dibujar desfasado(cambiarlo para probar y ver que es asi) y el tamaño de la imagen que tiene que ser el mismo que en createSprite y que imagen le vamos a estar asignado al sprite(esta funcion carga la imagen dentro del sprite)
  img.pushSprite(205,70+60*fila,TFT_TRANSPARENT);//envia la imagen a la pantalla en las coordenadas que le pasemos y el color de fondo que tendra el sprite
  img.deleteSprite();
}

void dibujarCalendario(){
  TFT_eSprite img = TFT_eSprite(&tft);

  img.setSwapBytes(true);
  img.setColorDepth(8);//cantidad de color que va a tener(8 bits vamos a usar nosotros y nos funciona bien)
  img.createSprite(90,90);//creamos el sprite en memoria especificandole su tamaño(tiene que ser minimo el mismo tamaño que la imagen, sino no la mostrara entera)
  img.pushImage(0,0,90,90,calendario);// las coordenadas tienen que ser 0,0 porque son las coordenadas del sprite si no son 0,0 se va a dibujar desfasado(cambiarlo para probar y ver que es asi) y el tamaño de la imagen que tiene que ser el mismo que en createSprite y que imagen le vamos a estar asignado al sprite(esta funcion carga la imagen dentro del sprite)
  img.pushSprite(0,0,TFT_TRANSPARENT);//envia la imagen a la pantalla en las coordenadas que le pasemos y el color de fondo que tendra el sprite
  img.deleteSprite();
}

void tocaCancion(){
  switch (cancionElegida){
  case 0:
    estrellita();
  break;

  case 1:
    cancionX();
  break;

  case 2:
    himnoDeLaAlegria();
  break;

  case 3:
    cancionY();
  break;  
  }
}

void loop2 (void *parameter){
  while (1){
    DateTime ahora=rtc.now();
    for(uint8_t posicion=0; posicion<4; posicion++){
      memoriaAlarma.begin(namespacesAlarmas[posicion],false);
      
      if(Alarma[posicion].CantidadPastillas==0){
        Alarma[posicion].Activa=false;
        memoriaAlarma.putBool("activa",false);//si se llega a 0 pastillas por dispensar se desactiva automaticamente la alarma
      }
      
      if(Alarma[posicion].Proxima==rtc.now() && Alarma[posicion].Activa){
        moverMotores(Alarma[posicion].Pastilla);//-> funcion servomotor
        dispensaAgua();//->funcion bomba de agua
        tocaCancion();//->funcion de sonido alarma
        Serial.println("RING RING");
        Alarma[posicion].Proxima = Alarma[posicion].Proxima + TimeSpan(0,Alarma[posicion].Intervalo,0,0);//indicamos que la proxima vez que sonara la alarma sera pasado el intervalo del tiempo
        Alarma[posicion].CantidadPastillas--;
        memoriaAlarma.putUChar("cantidad",Alarma[posicion].CantidadPastillas);
        memoriaAlarma.putUChar("hora",Alarma[posicion].Proxima.hour());
        memoriaAlarma.putUChar("minuto",Alarma[posicion].Proxima.minute());
      }
      memoriaAlarma.end();
    }
    for(uint8_t posicion=0; posicion<6; posicion++){
      for(uint8_t dia=0; dia<7; dia++){
        if(Programadas[posicion].Hora.hour()==ahora.hour() && Programadas[posicion].Hora.minute()==ahora.minute() && Programadas[posicion].Hora.second()==ahora.second() && Programadas[posicion].Dias[dia]==ahora.dayOfTheWeek() && Programadas[posicion].Activa){
        Serial.println("RANG RANG");
        //tocaCancion();
        moverMotores(Programadas[posicion].Pastilla);
        //dispensaAgua();
        //digitalWrite(motor4Pin1,LOW);
        //digitalWrite(motor4Pin2,HIGH);
        //delay(1000);      
        //digitalWrite(motor4Pin1,LOW);
        //digitalWrite(motor4Pin2,LOW);
        
        }
      }
    }
delay(200);
  } 
vTaskDelay(10);
}

uint8_t tecladoSemanal(uint8_t *ptr){
 TFT_eSPI_Button boton[8];                                    
 char letras[8][6]={"D","L","M","X","J","V","S","ENTER"};//texto de los botones
 bool elegidos[7]={false,false,false,false,false,false,false};//Llevan registro de si esta o no activado cada boton individualmente
 tft.fillScreen(TFT_BLACK);//color del fondo
 tft.setTextSize(2);tft.setTextColor(TFT_WHITE,TFT_BLACK);
 botonAtras();//el boton para retroceder
 tft.drawString("Seleccione los dias",5,40);
 uint8_t cord_x=10, cord_y=80, ancho_alto=65, separacion_x=10, separacion_y=10;//una vez hallamos decidido bien estos parametros usamos las variables en la funcion init directamente para mas comodidad y prolijidad
 unsigned short int x=500,y=500,posicion;
 boolean presionado=false, selecciono1=false;

  for(int fila=0; fila<3; fila++){//estos for anidados dibujan el teclado
    for(int columna=0; columna<3; columna++){
     
     posicion= columna + fila*3; //porsicion en el vector, a fila se la multiplica por 2 para que no repita las posiciones anteriores. Ejemplo: posicion 0+0*2 esta en la posicion 0 pero si 0+1*2 ahora va a estar en la 2
                                 //es dificil de explicar pero saca el por 2 proba y te vas a dar cuenta.  
                                     
     boton[posicion].initButtonUL(&tft, cord_x + columna * (ancho_alto+separacion_x), cord_y + fila * (ancho_alto+separacion_y),ancho_alto, ancho_alto,TFT_WHITE, TFT_BLUE, TFT_WHITE,letras[posicion], 4);//esta funcion dibuja los botones desde las esquina superior izq
     //boton[posicion].initButton(&tft, posciion en X ,posicion en Y, ANCHO ,ALTO , color borde,color relleño, color texto,texto, tamaño fuente del texto);
        if(posicion==7){
          boton[posicion].initButtonUL(&tft, 10 + columna * (65+10), 80 + fila * (65 + 10),140, 65,TFT_WHITE, TFT_RED, TFT_WHITE, letras[posicion], 3);//si es el boton de enter letra mas chica y color rojo.
          columna = 4;                          
        }
     boton[posicion].drawButton();//esta funcion dibuja el boton con los parametros dados por la funcion anterior    
     }
  }
  
  for(posicion=0; posicion <=8; posicion++){
    presionado = tft.getTouch(&x,&y);//devuelve true si se apreta la pantalla y guarda las coordenadas en los parametros que le pasamos(tienen que ser unsigned short int si o si porque sino no los toma)
    if(posicion==8)posicion=0;//para que no cuente al infinito reiniciamos posicion, asi siempre esta chequeando los botones
    if(presionado && boton[posicion].contains(x,y)) {boton[posicion].press(true); boton[posicion].drawButton(true);}
    
    else boton[posicion].press(false);
    
    if(boton[posicion].justReleased() && posicion!=7){
      elegidos[posicion]=!elegidos[posicion];//igualamos el estado al inverso del anterior estado
      boton[posicion].drawButton(elegidos[posicion]);//dibujamos el boton segun el estado
      *(ptr+posicion)=posicion;//igualamos el contenido del puntero en la posicion a la posicion
      selecciono1=true;
    }

    if(x<=40 && y<=25) return ATRAS;//si se apretaron las coordenadas que contienen el boton de Atras se rompe el for

    if(boton[posicion].justReleased() && elegidos[posicion]==false && posicion!=7){//si se apreto el boton y estamos en estado negativo significa que se deselecciono
      *(ptr+posicion)=Default;//igualamos a defaul porque deselecciono el boton
    }

    if(boton[7].justReleased() && selecciono1){//si el se apreta el enter se rompe el for y sale del loop
      return TECLADO_HORA;//retorno el siguiente estado del switch
    }
  }
}

uint8_t tecladoTiempo(DateTime *actual){
 start:
 DateTime ahora = rtc.now();
 TFT_eSPI_Button boton[12];
 tft.fillScreen(TFT_BLACK);//color del fondo
 //tft.setTextFont(1); sino se especifica usa la predeterminada
 tft.setTextSize(2);
 tft.setTextColor(TFT_WHITE,TFT_BLACK);
 tft.drawString("Seleccione la hora",13,39);
 dibujarRenglon(true);//mide 214x40px y esta en 13,60
 botonAtras();//mide 40x25px y esta en 0,0
 char letras[12][6] = {"1","2","3","4","5","6","7","8","9","CLR","0","ENTER"};//texto de los botones
 char horas[4]="",minutos[4]="";
 int cord_x=13, cord_y=100, ancho=62, alto=45, separacion_x=13, separacion_y=20;//una vez hallamos decidido bien estos parametros usamos las variables en la funcion init directamente para mas comodidad y prolijidad
 unsigned short int x=500,y=500,posicion,digito=0,limitador;
 boolean presionado=false, apretoEnter=false;
 
 //parte dibujo
  for(int fila=0; fila<4; fila++){//estos for anidados dibujan el teclado
    for(int columna=0; columna<3; columna++){
     
     posicion= columna + fila*3; //porsicion en el vector, a fila se la multiplica por 3 para que no repita las posiciones anteriores.
                                 //es dificil de explicar pero saca el por 3 proba y te vas a dar cuenta.  
                                     
     boton[posicion].initButtonUL(&tft, 13 + columna * (62+13), 112 + fila * (45 + 6),62, 45,TFT_WHITE, TFT_BLUE, TFT_WHITE,letras[posicion], 3);//esta funcion dibuja los botones desde las esquina superior izq
     //boton[posicion].initButton(&tft, posciion en X ,posicion en Y, ANCHO ,ALTO , color borde,color relleño, color texto,texto, tamaño fuente del texto);
      if(posicion==11){//enter
        boton[posicion].initButtonUL(&tft, 13 + columna * (62+13), 112 + fila * (45 + 6),62, 45,TFT_WHITE, TFT_RED, TFT_WHITE,letras[posicion], 2);//si es el boton de enter letra mas chica y color rojo.                            
      }
       if(posicion==9){//clear
        boton[posicion].initButtonUL(&tft, 13 + columna * (62+13), 112 + fila * (45 + 6),62, 45,TFT_WHITE, TFT_RED, TFT_WHITE,letras[posicion], 3);//si es el boton de enter letra mas chica y color rojo.                            
      }
      boton[posicion].drawButton();//esta funcion dibuja el boton con los parametros dados por la funcion anterior

    }
  }
 
 //esta es la parte touch
  for(posicion=0; posicion <=12 && !apretoEnter; posicion++){
    presionado = tft.getTouch(&x,&y);//devuelve true si se apreta la pantalla y guarda las coordenadas en los parametros que le pasamos(tienen que ser unsigned short int si o si porque sino no los toma)
    if(posicion==12)posicion=0;//para que no cuente al infinito reiniciamos posicion, asi siempre esta chequeando los botones
    ////Serial.println(posicion);
    if(presionado && boton[posicion].contains(x,y)){boton[posicion].press(true);boton[posicion].drawButton(true);}//le decimos al boton que su estado es presionado.sirve para dar pie a otras funciones como justpressed
       
    else boton[posicion].press(false);

    if(boton[posicion].justReleased() && digito<2 && posicion!=11){
      tft.setTextSize(4);
      tft.setTextColor(TFT_RED);
      tft.drawString(letras[posicion],70 +(digito *27),65);
      strcat(horas,letras[posicion]);//esta funcion agrega el caracter al string enviado  strcat(destino,caracter)
      digito++;
    }

    if(boton[posicion].justPressed() && digito>=2 && digito<4 && posicion!=11 && posicion!=9){
      tft.setTextSize(4);
      tft.setTextColor(TFT_RED);
      tft.drawString(letras[posicion],70 +(digito *27),65);
      strcat(minutos,letras[posicion]);//esta funcion agrega el caracter al string enviado  strcat(destino,caracter)
      Serial.println(minutos);
      digito++;
    }

    if(boton[9].justReleased()){//si se apreto el CLEAR(boton 9) que se reinicie digito y se redibuje el Renglon 
      digito=0;
      strcpy(minutos,"");//reemplaza todo el string con un espacio
      strcpy(horas,"");
      dibujarRenglon(true);
    }
       
    if(boton[posicion].justReleased()) boton[posicion].drawButton();//dibuja el boton normal despues de ser pulsado 

    if(x<=40 && y<=25) return ATRAS;//si se apretaron las coordenadas que contienen el boton de Atras se rompe el for
     
    if(boton[11].justReleased()){//si el se apreta el enter se rompe el for y sale del loop
      Serial.println("HORAS: "+String(horas));
      Serial.println("MINUTOS: "+String(minutos));
      if(atoi(minutos)<60 && atoi(minutos)>=0 && atoi(horas)>0 && atoi(horas)<=24){//tiene que ingresar un numero(*(int*)variable>0) y que ese numero sea >0 y < al limite
        *actual={ahora.year(),ahora.month(),ahora.day(),atoi(horas),atoi(minutos)};
        Serial.println(String((*actual).year())+"/"+String((*actual).month())+"/"+String((*actual).day())+" "+String((*actual).hour())+":"+String((*actual).minute()));
        return CONFIRMADO;
      }

      else{
        tft.fillScreen(TFT_BLACK);
        tft.setTextColor(TFT_RED,TFT_BLACK);
        tft.setTextSize(4);
        tft.drawString("HORA",70,40);
        tft.drawString("INVALIDA",20,80);
        retrasoMillis(3000);
        goto start;//no hay que usarlo, ultimo recurso
      }
    }
  }     
}

void tecladoNumerico(uint8_t *variable,int8_t caso){
 start:
 tft.setTextColor(TFT_WHITE,TFT_BLACK);//el color del texto y del fondo del texto
 tft.setTextSize(2);
 tft.fillScreen(TFT_BLACK);//color del fondo
 Serial.println(caso);
 uint8_t limitador;//dependiendo el caso limita el maximo de horas/dias
 TFT_eSPI_Button boton[12];
 //tft.setTextFont(1); sino se especifica usa la predeterminada
 switch (caso)
 {
 case INTERVALO:
  tft.drawString("Indique cada cuanto soltar",10,30);
  tft.setTextSize(1);
  tft.drawString("(en horas)",95,48);
  limitador=24;
  break;
 
 case DURACION:
  tft.drawString("Indique la duracion",10,30);
  tft.setTextSize(1);
  tft.drawString("(en dias)",95,48);
  limitador=180;
  break;
 }
 dibujarRenglon(false);//mide 214x40px y esta en 13,60
 botonAtras();//mide 40x25px y esta en 0,0
 char letras[12][6] = {"1","2","3","4","5","6","7","8","9","CLR","0","ENTER"};//texto de los botones
 int cord_x=13, cord_y=100, ancho=62, alto=45, separacion_x=13, separacion_y=20;//una vez hallamos decidido bien estos parametros usamos las variables en la funcion init directamente para mas comodidad y prolijidad
 uint16_t x=500,y=500,posicion,digito=0;
 char resultado[4]="";//hay que inicializarlo a un espacio porque sino toma caracteres aleatoreos
 boolean presionado=false, apretoEnter=false;
 //parte dibujo
  for(int fila=0; fila<4; fila++){//estos for anidados dibujan el teclado
    for(int columna=0; columna<3; columna++){
     
     posicion= columna + fila*3; //porsicion en el vector, a fila se la multiplica por 3 para que no repita las posiciones anteriores.
                                 //es dificil de explicar pero saca el por 3 proba y te vas a dar cuenta.  
                                     
     boton[posicion].initButtonUL(&tft, 13 + columna * (62+13), 112 + fila * (45 + 6),62, 45,TFT_WHITE, TFT_BLUE, TFT_WHITE,letras[posicion], 3);//esta funcion dibuja los botones desde las esquina superior izq
     //boton[posicion].initButton(&tft, posciion en X ,posicion en Y, ANCHO ,ALTO , color borde,color relleño, color texto,texto, tamaño fuente del texto);
        if(posicion==11){//boton enter
          boton[posicion].initButtonUL(&tft, 13 + columna * (62+13), 112 + fila * (45 + 6),62, 45,TFT_WHITE, TFT_RED, TFT_WHITE,letras[posicion], 2);//si es el boton de enter letra mas chica y color rojo.                            
        }
         if(posicion==9){//boton clear
          boton[posicion].initButtonUL(&tft, 13 + columna * (62+13), 112 + fila * (45 + 6),62, 45,TFT_WHITE, TFT_RED, TFT_WHITE,letras[posicion], 3);//si es el boton de enter letra mas chica y color rojo.                            
        }
     boton[posicion].drawButton();//esta funcion dibuja el boton con los parametros dados por la funcion anterior

     }
  }
 //esta es la parte touch
  for(posicion=0; posicion <=12 && !apretoEnter; posicion++){
    presionado = tft.getTouch(&x,&y);//devuelve true si se apreta la pantalla y guarda las coordenadas en los parametros que le pasamos(tienen que ser unsigned short int si o si porque sino no los toma)
    if(posicion==12)posicion=0;//para que no cuente al infinito reiniciamos posicion, asi siempre esta chequeando los botones
    ////Serial.println(posicion);
    if(presionado && boton[posicion].contains(x,y)) boton[posicion].press(true);//le decimos al boton que su estado es presionado.sirve para dar pie a otras funciones como justpressed
       
    else boton[posicion].press(false);  

    if(boton[posicion].justPressed() && digito<3 && posicion!=11 && posicion!=9){
      boton[posicion].drawButton(true);
      tft.setTextSize(4);
      tft.setTextColor(TFT_RED);
      tft.drawString(letras[posicion],85 +(digito *27),65);
      strcat(resultado,letras[posicion]);//esta funcion agrega el caracter al string enviado  strcat(destino,caracter)
      digito++;
    }

    if(boton[9].justPressed()){//si se apreto el CLEAR(boton 9) que se reinicie digito y se redibuje el Renglon 
      digito=0;
      strcpy(resultado,"");//reemplaza todo el string con un espacio
      dibujarRenglon(false);
    }
       
    if(boton[posicion].justReleased()) boton[posicion].drawButton();//dibuja el boton normal despues de ser pulsado 

    if(x<=40 && y<=25) apretoEnter=true;//si se apretaron las coordenadas que contienen el boton de Atras se rompe el for
     
    if(boton[11].contains(x,y)){//si el se apreta el enter se rompe el for y sale del loop
      if(atoi(resultado)<=limitador && atoi(resultado)>0){//tiene que ingresar un numero(*(int*)variable>0) y que ese numero sea >0 y < al limite
        *variable=atoi(resultado);//aca convierto el void pointer al tipo int y lo igualo a atoi que convierte en int los caracteres enviados
        Serial.println("ESTA EN: "+String(*variable));
        verificados[caso]=true;
        apretoEnter=true;
      }

      else{
        tft.fillScreen(TFT_BLACK);
        tft.setTextColor(TFT_RED,TFT_BLACK);
        tft.setTextSize(4);
        tft.drawString("NO VALIDO",15,40);
        tft.setTextSize(2);
        tft.drawString("debe ser menor",40,80); tft.drawString("o igual a:",40,100);tft.drawString("y mayor que 0",40,120);
        tft.drawString(String(limitador),160,100);
        retrasoMillis(5000);
        goto start;//no hay que usarlo, ultimo recurso
      }
    }
  }     
}

uint8_t configAlarma(){
 TFT_eSPI_Button boton[4];
 tft.fillScreen(TFT_BLACK);//color del fondo
 //tft.setTextFont(1); sino se especifica usa la predeterminada
 tft.setTextSize(2);
 tft.setTextColor(TFT_WHITE,TFT_BLACK);
 tft.drawString("COMPLETE LOS CAMPOS",6,40);
 botonAtras();//mide 40x25px y esta en 0,0
 char letras[4][26] = {"Duracion","Intervalo","Pastilla","CONFIRMAR"};//texto de los botones
 int cord_x=0, cord_y=70, ancho=240, alto=60;//una vez hallamos decidido bien estos parametros usamos las variables en la funcion init directamente para mas comodidad y prolijidad
 unsigned short int x=500,y=500,posicion,botonActual=500;//botonActual, x e y inician en 500 para no activar el boton de atras
 boolean presionado=false, apretoEnter=false;
 
 //parte dibujo
  for(int posicion=0; posicion<4; posicion++){//este for dibuja el menu
     
     boton[posicion].initButtonUL(&tft, cord_x, cord_y + posicion * (alto),ancho, alto,TFT_WHITE, TFT_BLUE, TFT_WHITE,letras[posicion], 3);//esta funcion dibuja los botones desde las esquina superior izq
     //boton[posicion].initButton(&tft, posciion en X ,posicion en Y, ANCHO ,ALTO , color borde,color relleño, color texto,texto, tamaño fuente del texto);
       
     boton[posicion].drawButtonRectangular(false,false);//funcion personalizada que dibuja botones rectangulares, se le envia false para boton normal y true para invertido. 
                                                        //aparte se le manda el string que puede ser de mas de 9 caracteres el ultimo parametro es si dibuja el texto en el centro o desde la izq      
        if(posicion==3){
          boton[posicion].initButtonUL(&tft, 0, 250,240, 70,TFT_WHITE, TFT_RED, TFT_WHITE,letras[posicion], 3);//si es el boton de enter letra mas grande y color rojo.
          boton[posicion].drawButtonRectangular(false,true);  // y el texto en el centro                          
        }
    if(verificados[PASTILLA])dibujarTick(PASTILLA);//si se seteo un valor y se confirmo verficado sera verdad y se dibujara el tick correspondiente
    if(verificados[DURACION])dibujarTick(DURACION);
    if(verificados[INTERVALO])dibujarTick(INTERVALO);  
  }
  //esta es la parte touch
  for(posicion=0; posicion <=4; posicion++){
    presionado = tft.getTouch(&x,&y);//devuelve true si se apreta la pantalla y guarda las coordenadas en los parametros que le pasamos(tienen que ser unsigned short int si o si porque sino no los toma)
    if(posicion==4)posicion=0;//para que no cuente al infinito reiniciamos posicion, asi siempre esta chequeando los botones
    if(presionado && boton[posicion].contains(x,y)){
      boton[posicion].press(true);//le decimos al boton que su estado es presionado.sirve para dar pie a otras funciones como justpressed
      boton[posicion].drawButtonRectangular(true);
    }
       
    else boton[posicion].press(false);  

    if(boton[posicion].justReleased() && posicion!=3) botonActual=posicion;//dibuja el boton normal despues de ser pulsado 

    if(x<=40 && y<=25) return ATRAS;//si se apretaron las coordenadas que contienen el boton de Atras se rompe el for

    if(boton[3].justReleased() && verificados[DURACION] && verificados[INTERVALO] && verificados[PASTILLA]) return CONFIRMADO;//debe ingresar todo para poder CONFIRMAR

    switch(botonActual){

      case DURACION:
        boton[botonActual].drawButtonRectangular(true);
        return DURACION;
      break;

      case INTERVALO:
        boton[botonActual].drawButtonRectangular(true);
        return INTERVALO;
      break;

      case PASTILLA:
        boton[botonActual].drawButtonRectangular(true);
        return PASTILLA;
      break;

    }
  }
}

uint8_t menuInicio(){
 TFT_eSPI_Button boton[4];
 Serial.printf("\nTriolo Gay");
 char letras[4][30] = {"Alarma", "Programada", "Existentes", "Configuracion"};//texto de los botones. problema parece que la funcuion para los botones solo acepta texto de 9 caracteres
 tft.fillScreen(TFT_BLACK);//color del fondo
 //tft.setTextFont(1); sino se especifica usa la predeterminada
 tft.setTextSize(2);
 tft.setTextColor(TFT_WHITE,TFT_BLACK);
 tft.drawString("ELIJA UNA OPCION",25,30);
 //botonAtras();//el boton para retroceder
 
 uint8_t cord_x=0, cord_y=80, ancho=240, alto=60;//una vez hallamos decidido bien estos parametros usamos las variables en la funcion init directamente para mas comodidad y prolijidad
 unsigned short int x=500,y=500,posicion,botonActual=Default;//x e y en 500 para no gatillar el atras
 boolean presionado=false;
 
  for(int posicion=0; posicion<4; posicion++){//estos for anidados dibujan el teclado
     
    boton[posicion].initButtonUL(&tft, cord_x, cord_y + posicion * alto, ancho, alto,TFT_WHITE, TFT_PURPLE, TFT_WHITE, letras[posicion], 3);//esta funcion dibuja los botones desde las esquina superior izq
    //boton[posicion].initButton(&tft, posciion en X ,posicion en Y, ANCHO ,ALTO , color borde,color relleño, color texto,texto, tamaño fuente del texto);
    boton[posicion].drawButtonRectangular();//esta funcion dibuja el boton con los parametros dados por la funcion anterior
  } 

  //esta es la parte touch
   for(posicion=0; posicion <=4 ; posicion++){
       presionado = tft.getTouch(&x,&y);//devuelve true si se apreta la pantalla y guarda las coordenadas en los parametros que le pasamos(tienen que ser unsigned short int si o si porque sino no los toma)
       if(posicion==4)posicion=0;//para que no cuente al infinito reiniciamos posicion, asi siempre esta chequeando los botones
       ////Serial.println(posicion);
        if(presionado && boton[posicion].contains(x,y)){
          boton[posicion].press(true);//le decimos al boton que su estado es presionado.sirve para dar pie a otras funciones como justpressed
          boton[posicion].drawButtonRectangular(true);
        }
       
        else boton[posicion].press(false);  

        if(boton[posicion].justReleased())botonActual=posicion;//si se apretaron las coordenadas que contienen el boton de Atras se rompe el for

        switch(botonActual){
          case ALARMA:
          boton[botonActual].drawButtonRectangular(true);
          //delay con timer2 para que la pantalla dibuje el boton
          Serial.println("ALARMA");
          return ALARMA;
          break;

          case PROGRAMADA:
          boton[botonActual].drawButtonRectangular(true);
          Serial.println("PORRO");
          return PROGRAMADA;
          break;

          case EXISTENTES:
          boton[botonActual].drawButtonRectangular(true);
          Serial.println("EX");
          return EXISTENTES;
          break;

          case CONFIGURACION:
          boton[botonActual].drawButtonRectangular(true);
          return CONFIGURACION;
          break;
        }
    }
}

uint8_t selector1Pastilla(uint8_t*ptr){
 TFT_eSPI_Button boton[5];
 char letras[5][7] = {"PAST 1", "PAST 2", "PAST 3", "PAST 4","ENTER"};//texto de los botones. problema parece que la funcuion para los botones solo acepta texto de 9 caracteres
 tft.fillScreen(TFT_BLACK);//color del fondo
 //tft.setTextFont(1); sino se especifica usa la predeterminada
 tft.setTextSize(2);
 tft.setTextColor(TFT_WHITE,TFT_BLACK);
 tft.drawString("Elija UNA pastilla",15,39);
 botonAtras();//el boton para retroceder

 uint8_t cord_x=13, cord_y=100, ancho=62, alto=45, separacion_x=13, separacion_y=20;//una vez hallamos decidido bien estos parametros usamos las variables en la funcion init directamente para mas comodidad y prolijidad
 unsigned short int x=500,y=500,posicion,pastillaElegida=Default;
 boolean presionado=false, apretoEnter=false;
 
  for(int fila=0; fila<3; fila++){//estos for anidados dibujan el teclado
    for(int columna=0; columna<2; columna++){
     
     posicion= columna + fila*2; //porsicion en el vector, a fila se la multiplica por 2 para que no repita las posiciones anteriores.
                                 //es dificil de explicar pero saca el por 2 proba y te vas a dar cuenta.  
                                     
     boton[posicion].initButtonUL(&tft, 30 + columna * (75+30), 60 + fila * (75 + 10),75, 75,TFT_WHITE, TFT_BLUE, TFT_WHITE, letras[posicion], 2);//esta funcion dibuja los botones desde las esquina superior izq
     //boton[posicion].initButton(&tft, posciion en X ,posicion en Y, ANCHO ,ALTO , color borde,color relleño, color texto,texto, tamaño fuente del texto);
     if(posicion==4){
     boton[4].initButtonUL(&tft, 30 + columna * (75+30), 60 + fila * (75 + 10),180, 75,TFT_WHITE, TFT_RED, TFT_WHITE, letras[4], 4);
     columna=4;//se tiene que hacer esto porque sino el calculo de posicion da igual a 5 (columna=2+fila=2*2) y accede a memoria prohibida
     }
     boton[posicion].drawButton();//esta funcion dibuja el boton con los parametros dados por la funcion anterior
    }
  }
  //esta es la parte touch
   for(posicion=0; posicion <=5 ; posicion++){
       presionado = tft.getTouch(&x,&y);//devuelve true si se apreta la pantalla y guarda las coordenadas en los parametros que le pasamos(tienen que ser unsigned short int si o si porque sino no los toma)
       if(posicion==5)posicion=0;//para que no cuente al infinito reiniciamos posicion, asi siempre esta chequeando los botones
       //Serial.println(posicion);
        if(presionado && boton[posicion].contains(x,y) && posicion!=4){//hay que especificar que no tome el enter 
          pastillaElegida=posicion;
          boton[posicion].press(true);//le decimos al boton que su estado es presionado.sirve para dar pie a otras funciones como justpressed
          boton[PASTILLA_1].drawButton(false);
          boton[PASTILLA_2].drawButton(false);
          boton[PASTILLA_3].drawButton(false);
          boton[PASTILLA_4].drawButton(false);
          boton[posicion].drawButton(true);
        }
      else boton[posicion].press(false);

    if(boton[4].contains(x,y) && pastillaElegida!=Default){//si se apreta enter alternariva a probar boton[4].justReleased
      boton[4].drawButton(true);
      *ptr=pastillaElegida;
      verificados[PASTILLA]=true;
      Serial.println(pastillaElegida);
      return TECLADO_DIAS;
    }
    /*else{
      tft.fillScreen(TFT_BLACK);
      tft.setTextColor(TFT_RED,TFT_BLACK);
      tft.setTextSize(4);
      tft.drawString("NO VALIDO",15,40);
      tft.setTextSize(2);
      tft.drawString("Elija una opcion",40,80); 
      retrasoMillis(4000);
    }*///no lo considero necesario, simplemente con no dejarlo avanzar es suficiente
             
    //if(boton[posicion].justReleased()) boton[posicion].drawButton();dibuja el boton normal despues de ser pulsado (en esta funcion necesitamos que quede dibujado para marcar que esta pulsado por eso esta comentado)

    if(x<=40 && y<=25) return ATRAS;//si se apretaron las coordenadas que contienen el boton de Atras se termina la funcion  
  }
}

uint8_t menuExistentes(){
 TFT_eSPI_Button boton[3];
 tft.fillScreen(TFT_BLACK);//color del fondo
 //tft.setTextFont(1); sino se especifica usa la predeterminada
 tft.setTextSize(2);
 tft.setTextColor(TFT_WHITE,TFT_BLACK);
 tft.drawString("ELIJA QUE MODIFICAR",6,40);
 botonAtras();//mide 40x25px y esta en 0,0
 char letras[2][12] = {"ALARMAS","PROGRAMADAS"};//texto de los botones
 int cord_x=0, cord_y=70, ancho=240, alto=70;//una vez hallamos decidido bien estos parametros usamos las variables en la funcion init directamente para mas comodidad y prolijidad
 unsigned short int x=500,y=500,posicion,botonActual=500;//botonActual, x e y inician en 500 para no activar el boton de atras
 boolean presionado=false,apretoEnter=false;
 
 //parte dibujo
  for(int fila=0; fila<3; fila++){//este for dibuja el menu
     posicion=fila;
     
     boton[posicion].initButtonUL(&tft, cord_x, cord_y + fila * (alto),ancho, alto,TFT_WHITE, TFT_BLUE, TFT_WHITE,letras[posicion], 3);//esta funcion carga los botones desde las esquina superior izq
     //boton[posicion].initButton(&tft, posciion en X ,posicion en Y, ANCHO ,ALTO , color borde,color relleño, color texto,texto, tamaño fuente del texto);
    

    if(posicion!=2) boton[posicion].drawButtonRectangular();//funcion personalizada que dibuja botones rectangulares, se le envia false para boton normal y true para invertido. 
                                            //aparte se le manda el string que puede ser de mas de 9 caracteres el ultimo parametro es si dibuja el texto en el centro o desde la izq      
    else boton[posicion].initButtonUL(&tft,0,0 ,40,25,TFT_TRANSPARENT,TFT_TRANSPARENT,TFT_TRANSPARENT,"", 0);//boton de atras
  }
  //esta es la parte touch
   for(posicion=0; posicion <=3; posicion++){
    presionado = tft.getTouch(&x,&y);//devuelve true si se apreta la pantalla y guarda las coordenadas en los parametros que le pasamos(tienen que ser unsigned short int si o si porque sino no los toma)
    if(posicion==3)posicion=0;//para que no cuente al infinito reiniciamos posicion, asi siempre esta chequeando los botones
    if(presionado && boton[posicion].contains(x,y)){
      switch (posicion)
      {
      case 0:
        boton[posicion].drawButtonRectangular(true);
      break;
      
      case 1:
        boton[posicion].drawButtonRectangular(true);
      break;

      case 2:
      break;
      }
      boton[posicion].press(true);//le decimos al boton que su estado es presionado.sirve para dar pie a otras funciones como justpressed
    }
       
    else boton[posicion].press(false);

    if(boton[posicion].justReleased())botonActual=posicion;//dibuja el boton normal despues de ser pulsado 
     
    switch(botonActual){
      case ALARMA:
        return ALARMA;
      break;

      case PROGRAMADA:
        return PROGRAMADA;
      break;

      case 2:
      return ATRAS;
    }
  }  
}

void salvaPantalla(){
  uint16_t x,y;
  while (true && !tft.getTouch(&x,&y))
  {   
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  tft.println("presione la pantalla");
  tft.println("para iniciar");
  }

}

uint8_t menuConfiguracion(){
 TFT_eSPI_Button boton[4];
 char letras[3][30] = {"Sonido", "Vaso de agua", "Modo manual"};//texto de los botones. problema parece que la funcuion para los botones solo acepta texto de 9 caracteres
 tft.fillScreen(TFT_BLACK);//color del fondo
 //tft.setTextFont(1); sino se especifica usa la predeterminada
 tft.setTextSize(3);
 tft.setTextColor(TFT_WHITE,TFT_BLACK);
 tft.drawString("CONFIGURACION",5,40);
 botonAtras();//el boton para retroceder
 
 uint8_t cord_x=0, cord_y=80, ancho=240, alto=60;//una vez hallamos decidido bien estos parametros usamos las variables en la funcion init directamente para mas comodidad y prolijidad
 unsigned short int x=500,y=500,posicion,botonActual=Default;//x e y en 500 para no gatillar el atras
 boolean presionado=false;
 
  for(int posicion=0; posicion<3; posicion++){//estos for anidados dibujan el teclado
     
    boton[posicion].initButtonUL(&tft, cord_x, cord_y + posicion * alto, ancho, alto,TFT_WHITE, TFT_BLUE, TFT_WHITE, letras[posicion], 3);//esta funcion dibuja los botones desde las esquina superior izq
    //boton[posicion].initButton(&tft, posciion en X ,posicion en Y, ANCHO ,ALTO , color borde,color relleño, color texto,texto, tamaño fuente del texto);
    boton[posicion].drawButtonRectangular();//esta funcion dibuja el boton con los parametros dados por la funcion anterior
  } 

  //esta es la parte touch
   for(posicion=0; posicion <=3 ; posicion++){
    presionado = tft.getTouch(&x,&y);//devuelve true si se apreta la pantalla y guarda las coordenadas en los parametros que le pasamos(tienen que ser unsigned short int si o si porque sino no los toma)
    if(posicion==3)posicion=0;//para que no cuente al infinito reiniciamos posicion, asi siempre esta chequeando los botones
    ////Serial.println(posicion);
    if(presionado && boton[posicion].contains(x,y)){
      boton[posicion].drawButtonRectangular(true);
      boton[posicion].press(true);//le decimos al boton que su estado es presionado.sirve para dar pie a otras funciones como justpressed
    }
       
    else boton[posicion].press(false);
 
    if(boton[posicion].justReleased())botonActual=posicion;

    if(x<=40 && y<=25) return ATRAS;//si se apretaron las coordenadas que contienen el boton de Atras se rompe el for
        

    switch(botonActual){
      case AGUA:
        boton[botonActual].drawButtonRectangular(true);
        //delay con timer2 para que la pantalla dibuje el boton
        Serial.println("AGUA");
        return AGUA;
      break;

      case CANCION:
        boton[botonActual].drawButtonRectangular(true);
        Serial.println("CANCION");
        return CANCION;
      break;

      case MANUAL:
        boton[botonActual].drawButtonRectangular(true);
        Serial.println("MANUAL");
        return MANUAL;
      break;

    }
  }
}

void opcionesAgua(uint8_t *cantidad){
 TFT_eSPI_Button boton[4];
 char letras[4][10] = {"Vacio","50mL", "100mL","150mL"};//texto de los botones. problema parece que la funcuion para los botones solo acepta texto de 9 caracteres
 tft.fillScreen(TFT_BLACK);//color del fondo
 //tft.setTextFont(1); sino se especifica usa la predeterminada
 tft.setTextSize(2);
 tft.setTextColor(TFT_WHITE,TFT_BLACK);
 tft.drawString("Elija que cantidad",10,40);
 tft.drawString("de agua dispensada",10,60);
 botonAtras();//el boton para retroceder
 
 uint8_t cord_x=0, cord_y=80, ancho=240, alto=60;//una vez hallamos decidido bien estos parametros usamos las variables en la funcion init directamente para mas comodidad y prolijidad
 unsigned short int x=500,y=500,posicion,botonActual=Default;//x e y en 500 para no gatillar el atras
 boolean presionado=false, yaEligio=false;
 enum{VACIO,ml50,ml100,ml150};
 
  for(posicion=0; posicion<4; posicion++){//estos for anidados dibujan el teclado
     
    boton[posicion].initButtonUL(&tft, cord_x, cord_y + posicion * alto, ancho, alto,TFT_WHITE, TFT_BLUE, TFT_WHITE, letras[posicion], 3);//esta funcion dibuja los botones desde las esquina superior izq
    //boton[posicion].initButton(&tft, posciion en X ,posicion en Y, ANCHO ,ALTO , color borde,color relleño, color texto,texto, tamaño fuente del texto);
    if(posicion==0)boton[posicion].initButtonUL(&tft, cord_x, cord_y + posicion * alto, ancho, alto,TFT_WHITE, TFT_RED, TFT_WHITE, letras[posicion], 3);
    boton[posicion].drawButtonRectangular();//esta funcion dibuja el boton con los parametros dados por la funcion anterior
  } 

  //esta es la parte touch
  for(posicion=0; posicion <=4 && !yaEligio; posicion++){
    presionado = tft.getTouch(&x,&y);//devuelve true si se apreta la pantalla y guarda las coordenadas en los parametros que le pasamos(tienen que ser unsigned short int si o si porque sino no los toma)
    if(posicion==4)posicion=0;//para que no cuente al infinito reiniciamos posicion, asi siempre esta chequeando los botones
    //Serial.println(posicion);
    if(presionado && boton[posicion].contains(x,y)){
      boton[posicion].press(true);
      boton[posicion].drawButtonRectangular(true);
    }
    else boton[posicion].press(false);

  if(boton[posicion].justReleased()) botonActual=posicion;

    switch (botonActual){
    
    case VACIO:
      Serial.println("VACIO");
      *cantidad=0;
      yaEligio=true;
    case ml50:
      Serial.println("50");
      *cantidad=50;
      yaEligio=true;
    break;
    
    case ml100:
      Serial.println("100");
      *cantidad=100;
      yaEligio=true;    
    break;
    case ml150:
      Serial.println("150");
      *cantidad=150;
      yaEligio=true;
    }

    if(x<=40 && y<=25) yaEligio=true;//si se apretaron las coordenadas que contienen el boton de Atras se termina la funcion  
  }
} 

void opcionesMusica(uint8_t *cancion){
 TFT_eSPI_Button boton[4];
 char letras[4][10] = {"Cancion 1","Cancion 2", "Cancion 3","Cancion 4"};//texto de los botones. problema parece que la funcuion para los botones solo acepta texto de 9 caracteres
 tft.fillScreen(TFT_BLACK);//color del fondo
 //tft.setTextFont(1); sino se especifica usa la predeterminada
 tft.setTextSize(2);
 tft.setTextColor(TFT_WHITE,TFT_BLACK);
 tft.drawString("Elija la cancion",20,40);
 botonAtras();//el boton para retroceder
 
 uint8_t cord_x=0, cord_y=80, ancho=240, alto=60;//una vez hallamos decidido bien estos parametros usamos las variables en la funcion init directamente para mas comodidad y prolijidad
 unsigned short int x=500,y=500,posicion,botonActual=Default;//x e y en 500 para no gatillar el atras
 boolean presionado=false, yaEligio=false;
 
  for(posicion=0; posicion<4; posicion++){//estos for anidados dibujan el teclado
     
    boton[posicion].initButtonUL(&tft, cord_x, cord_y + posicion * alto, ancho, alto,TFT_WHITE, TFT_BLUE, TFT_WHITE, letras[posicion], 3);//esta funcion dibuja los botones desde las esquina superior izq
    //boton[posicion].initButton(&tft, posciion en X ,posicion en Y, ANCHO ,ALTO , color borde,color relleño, color texto,texto, tamaño fuente del texto);
    boton[posicion].drawButtonRectangular();//esta funcion dibuja el boton con los parametros dados por la funcion anterior
  } 

  //esta es la parte touch
  for(posicion=0; posicion <=4 && !yaEligio; posicion++){
    presionado = tft.getTouch(&x,&y);//devuelve true si se apreta la pantalla y guarda las coordenadas en los parametros que le pasamos(tienen que ser unsigned short int si o si porque sino no los toma)
    if(posicion==4)posicion=0;//para que no cuente al infinito reiniciamos posicion, asi siempre esta chequeando los botones
    //Serial.println(posicion);
    if(presionado && boton[posicion].contains(x,y)){
      boton[posicion].press(true);//le decimos al boton que su estado es presionado.sirve para dar pie a otras funciones como justpressed
      boton[posicion].drawButtonRectangular(true);
      Serial.println(cantidadAgua);
    }
    else boton[posicion].press(false);
    
    if(boton[posicion].justReleased()){*cancion=posicion;yaEligio=true;}

    if(x<=40 && y<=25) yaEligio=true;//si se apretaron las coordenadas que contienen el boton de Atras se termina la funcion  
  }
} 

void confirmado(bool *activa){
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE,TFT_BLACK);
  tft.setTextSize(3);
  tft.setCursor(0,50);
  *activa=true;
  tft.print("Alarma Programable Creada con exito");
  retrasoMillis(5000);
}

void pantallaCantPastillas(uint8_t cantidad){
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE,TFT_BLACK);
  tft.setTextSize(2);
  tft.drawString("CARGUE "+String(cantidad)+" PASTILLAS",0,80);
  retrasoMillis(3800);
}

uint8_t infoProgramada(ProgramadaVar *info,uint8_t numero){
  uint8_t cord_x=0,cord_y=80,separacion_y=60,posicion,apreto=Default;
  uint16_t x,y;
  bool presionado=false;
  uint8_t cord_x_boton[3]={170,0,0},cord_y_boton[3]={20,0,240},ancho_boton[3]={65,40,240},alto_boton[3]={44,25,80};//el orden es switch(0),atras(1),eliminar(2),editar(3)
  TFT_eSPI_Button boton[3];
  char letras[3][20]={"HORA:","DIAS:","PASTILLA:"};
  char dias[7][10]={"domingo","lunes","martes","miercoles","jueves","viernes","sabado"};
  tft.fillScreen(TFT_BLACK);
  if(info->Pastilla==Default || info->Dias[0]==Default && info->Dias[1]==Default && info->Dias[2]==Default && info->Dias[3]==Default && info->Dias[4]==Default && info->Dias[5]==Default && info->Dias[6]==Default){//si la pastilla es defaul o el primer dia la alarma no fue configurada
    tft.fillScreen(TFT_BLACK);tft.setTextSize(2);tft.setTextColor(TFT_WHITE,TFT_BLACK);
    tft.drawString("Esta alarma no ha",0,40);tft.drawString("sido configurada",0,70);
    retrasoMillis(3000);
    return ATRAS;
  }
  dibujarON_OFF(info->Activa);
  botonAtras();
  tft.setTextColor(TFT_WHITE,TFT_BLACK);tft.setTextSize(3);
  tft.drawString("PROGRAM "+String(numero),0,30);tft.setTextSize(2);
  for (posicion=0; posicion<3; posicion++){
    switch (posicion){
    case 0:
      tft.setCursor(cord_x,cord_y+posicion*separacion_y);
      tft.print(letras[posicion]);
      tft.print(String(info->Hora.hour())+":"+String(info->Hora.minute()));
      if(info->Hora.minute()==0)tft.print("0");     
      break;
    
    case 1:{
      uint8_t largoPrevio=0,largoActual=0;
      largoPrevio=largoActual+45;
      tft.drawString(letras[posicion],0,cord_y+separacion_y*posicion);
      tft.setCursor(58,cord_y+separacion_y*posicion);      
      for(int i=0; i<7;i++){
        if(info->Dias[i]!=Default){
          tft.print(String(dias[info->Dias[i]])+",");
        }
      }
      break;
    }
    case 2:
    tft.drawString(letras[posicion]+String(info->Pastilla+1),cord_x,cord_y+posicion*separacion_y);
      break;

    }  
  }
  for (posicion=0; posicion<3; posicion++){
    boton[posicion].initButtonUL(&tft,cord_x_boton[posicion],cord_y_boton[posicion],ancho_boton[posicion],alto_boton[posicion],TFT_TRANSPARENT,TFT_TRANSPARENT,TFT_TRANSPARENT,"",0);
    switch(posicion){
      case 2:
        boton[posicion].initButtonUL(&tft,cord_x_boton[posicion],cord_y_boton[posicion],ancho_boton[posicion],alto_boton[posicion],TFT_WHITE,TFT_RED,TFT_WHITE,"Eliminar",2);
        boton[posicion].drawButtonRectangular(false,true);
      break;
    }
  }
  for (posicion=0; posicion<=3; posicion++){
    if(posicion==3)posicion=0;
    presionado=tft.getTouch(&x,&y);
    if(presionado && boton[posicion].contains(x,y))boton[posicion].press(true);
    else boton[posicion].press(false);
    if(boton[posicion].justReleased())apreto=posicion;

    switch (apreto){
    case 0:
      info->Activa=!info->Activa;
      dibujarON_OFF(info->Activa);
      apreto=Default;
    break;

    case 1:
      return ATRAS;
    break;

    case 2:
    info->Activa=false;
    info->Pastilla=Default;
    info->Dias[0]=Default;info->Dias[1]=Default;info->Dias[2]=Default;info->Dias[3]=Default;info->Dias[4]=Default;info->Dias[5]=Default;info->Dias[6]=Default;
    memoriaProgramadas.begin(namespacesProgramadas[numero-1],false);
    memoriaAlarma.putUChar("dia_1",info->Dias[0]);
    memoriaAlarma.putUChar("dia_2",info->Dias[1]);
    memoriaAlarma.putUChar("dia_3",info->Dias[2]);
    memoriaAlarma.putUChar("dia_4",info->Dias[3]);
    memoriaAlarma.putUChar("dia_5",info->Dias[4]);
    memoriaAlarma.putUChar("dia_6",info->Dias[5]);
    memoriaAlarma.putUChar("dia_7",info->Dias[6]);
    memoriaProgramadas.putUChar("pastilla",info->Pastilla);
    memoriaProgramadas.putBool("activa",info->Activa);
    memoriaProgramadas.end();
    //goto start; no se si devolverlo a la anterior pantalla o mostrarle que se elemino todo
    return ATRAS;    
    break;
    }
  } 
  
}

uint8_t infoALarma(AlarmaVar *info,int numero){
  start:
  uint8_t cord_x=0,cord_y=80,separacion_y=50,posicion,apreto=Default;
  uint16_t x,y;bool presionado=false;
  uint8_t cord_x_boton[4]={170,0,0,120},cord_y_boton[4]={20,0,250,250},ancho_boton[4]={65,40,120,120},alto_boton[4]={44,25,70,70};//el orden es switch(0),atras(1),reiniciar(2),eliminar(3)
  TFT_eSPI_Button boton[4];
  char letras[4][20]={"INTERVALO:","DURACION:","PASTILLA:","DOSIS RESTANTES:"};
  tft.fillScreen(TFT_BLACK);
  if(info->Intervalo==0 || info->DuracionDias==0 || info->Pastilla==Default){
    tft.fillScreen(TFT_BLACK);tft.setTextColor(TFT_WHITE,TFT_BLACK);tft.setTextSize(2);
    tft.drawString("Esta alarma no ha",0,40);tft.drawString("sido configurada",0,70);
    retrasoMillis(3000);
    return ATRAS;
  }
  dibujarON_OFF(info->Activa);
  botonAtras();
  tft.setTextColor(TFT_WHITE,TFT_BLACK);tft.setTextSize(3);
  tft.drawString("ALARMA "+String(numero),0,30);tft.setTextSize(2);
  for (posicion=0; posicion<4; posicion++){
    tft.drawString(letras[posicion],cord_x,cord_y+posicion*separacion_y);
    switch (posicion){
    case 0:
      tft.setCursor(0,cord_y+posicion*separacion_y);
      tft.print(letras[posicion]+String(info->Intervalo)+" horas");
      //tft.drawString(String(info->Intervalo),120,cord_y+posicion*separacion_y);
      break;
    
    case 1:
      tft.setCursor(0,cord_y+posicion*separacion_y);
      tft.print(letras[posicion]+String(info->DuracionDias)+" dias");
      //tft.drawString(String(info->DuracionDias),110,cord_y+posicion*separacion_y);
      break;
    
    case 2:
    tft.setCursor(0,cord_y+posicion*separacion_y);
    tft.print(letras[posicion]+String((info->Pastilla)+1));
    //tft.drawString(String((info->Pastilla)+1),115,cord_y+posicion*separacion_y);
      break;

    case 3:
      tft.setCursor(0,cord_y+posicion*separacion_y);
      tft.print(letras[posicion]+String(info->CantidadPastillas));
      //tft.drawString(String(info->CantidadPastillas),190,cord_y+posicion*separacion_y);
      break;
    }  
  }
  for (posicion=0; posicion<4; posicion++){
    boton[posicion].initButtonUL(&tft,cord_x_boton[posicion],cord_y_boton[posicion],ancho_boton[posicion],alto_boton[posicion],TFT_TRANSPARENT,TFT_TRANSPARENT,TFT_TRANSPARENT,"",0);
    switch(posicion){
    case 2:
      boton[posicion].initButtonUL(&tft,cord_x_boton[posicion],cord_y_boton[posicion],ancho_boton[posicion],alto_boton[posicion],TFT_WHITE,TFT_BLUE,TFT_WHITE,"Reiniciar",2);
      boton[posicion].drawButtonRectangular(false,true);
    break;

    case 3:
      boton[posicion].initButtonUL(&tft,cord_x_boton[posicion],cord_y_boton[posicion],ancho_boton[posicion],alto_boton[posicion],TFT_WHITE,TFT_RED,TFT_WHITE,"Eliminar",2);
      boton[posicion].drawButtonRectangular(false,true);
    break;
    }
  }
  for (posicion=0; posicion<=4; posicion++){
    if(posicion==4)posicion=0;
    presionado=tft.getTouch(&x,&y);
    if(presionado && boton[posicion].contains(x,y))boton[posicion].press(true);
    else boton[posicion].press(false);
    if(boton[posicion].justReleased())apreto=posicion;

    switch (apreto){
    case 0://activar/desactivar
      info->Activa=!info->Activa;
      dibujarON_OFF(info->Activa);
      memoriaAlarma.begin(namespacesAlarmas[(numero-1)],false);
      memoriaAlarma.putBool("activa",info->Activa);
      memoriaAlarma.end();
      apreto=Default;
    break;

    case 1://atras
      return ATRAS;
    break;

    case 2://reiniciar
    info->Activa=true;
    info->Proxima=rtc.now()+TimeSpan(0,info->Intervalo,0,0);//igualamos al tiempo actual sumandole 
    info->CantidadPastillas = (info->DuracionDias*24)/info->Intervalo;
    memoriaAlarma.begin(namespacesAlarmas[numero-1],false);
    memoriaAlarma.putUChar("cantidad",info->CantidadPastillas);
    memoriaAlarma.putBool("activa",info->Activa);
    memoriaAlarma.end();
    goto start;  
    break;

    case 3://eliminar
    info->Activa=false;
    info->Intervalo=0;
    info->Pastilla=Default;
    info->DuracionDias=0;
    info->CantidadPastillas=0;
    memoriaAlarma.begin(namespacesAlarmas[numero-1],false);
    memoriaAlarma.putUChar("intervalo",info->Intervalo);
    memoriaAlarma.putUChar("cantidad",info->CantidadPastillas);
    memoriaAlarma.putUChar("pastilla",info->Pastilla);
    memoriaAlarma.putUChar("duracion",info->DuracionDias);
    memoriaAlarma.putBool("activa",info->Activa);
    memoriaAlarma.end();
    //goto start; no se si devolverlo a la anterior pantalla o mostrarle que se elemino todo
    return ATRAS;
    break;
    }
  }  
}

uint8_t listaAlarmas(){
 TFT_eSPI_Button boton[5];
 char letras[4][10] = {"Alarma 1","Alarma 2", "Alarma 3","Alarma 4"};//texto de los botones. problema parece que la funcuion para los botones solo acepta texto de 9 caracteres
 tft.fillScreen(TFT_BLACK);//color del fondo
 //tft.setTextFont(1); sino se especifica usa la predeterminada
 tft.setTextSize(2);
 tft.setTextColor(TFT_WHITE,TFT_BLACK);
 tft.drawString("Elija que alarma",0,40);tft.drawString("revisar",0,60);
 botonAtras();//el boton para retroceder
 uint8_t cord_x=0, cord_y=80, ancho=240, alto=60,presiono=Default;//una vez hallamos decidido bien estos parametros usamos las variables en la funcion init directamente para mas comodidad y prolijidad
 unsigned short int x=500,y=500,posicion,botonActual=Default;//x e y en 500 para no gatillar el atras
 boolean presionado=false;
 
  for(posicion=0; posicion<5; posicion++){//estos for anidados dibujan el teclado

    switch(posicion){
      default:
      boton[posicion].initButtonUL(&tft, cord_x, cord_y + posicion * alto, ancho, alto,TFT_WHITE, TFT_BLUE, TFT_WHITE, letras[posicion], 3);//esta funcion dibuja los botones desde las esquina superior izq
      //boton[posicion].initButton(&tft, posciion en X ,posicion en Y, ANCHO ,ALTO , color borde,color relleño, color texto,texto, tamaño fuente del texto);
      boton[posicion].drawButtonRectangular();//esta funcion dibuja el boton con los parametros dados por la funcion anterior
      break;
      case 4:  
      boton[posicion].initButtonUL(&tft, cord_x, 0 , 40, 25,TFT_TRANSPARENT, TFT_TRANSPARENT, TFT_TRANSPARENT,"", 0);//boton de atras
      break;
    }
  }
  for(posicion=0;posicion<4;posicion++){
    if(Alarma[posicion].Activa) tft.fillCircle(210,110+60*posicion,10,TFT_GREEN);
    else tft.fillCircle(210,110+60*posicion,10,TFT_RED);
  } 

  //esta es la parte touch
  for(posicion=0; posicion <=5; posicion++){
    presionado = tft.getTouch(&x,&y);//devuelve true si se apreta la pantalla y guarda las coordenadas en los parametros que le pasamos(tienen que ser unsigned short int si o si porque sino no los toma)
    if(posicion==5)posicion=0;//para que no cuente al infinito reiniciamos posicion, asi siempre esta chequeando los botones
    //Serial.println(posicion);
    if(presionado && boton[posicion].contains(x,y)){
      boton[posicion].press(true);//le decimos al boton que su estado es presionado.sirve para dar pie a otras funciones como justpressed
      boton[posicion].drawButtonRectangular(true);
    }
    else boton[posicion].press(false);
    
    if(boton[posicion].justReleased())presiono=posicion;

    switch (presiono){
    
    case ALARMA_1:
      return ALARMA_1;
      break;
    
    case ALARMA_2:
      return ALARMA_2;
      break;
    
    case ALARMA_3:
     return ALARMA_3;
     break;

    case ALARMA_4:
      return ALARMA_4;
      break;
    
    case BOTON_ATRAS:
      return ATRAS;
      break;

    }       
  }
}

uint8_t listaProgramadas(){
 TFT_eSPI_Button boton[7];
 char letras[6][15] = {"Program 1","Program 2", "Program 3","Program 4","Program 5","Program 6"};//texto de los botones. problema parece que la funcuion para los botones solo acepta texto de 9 caracteres
 tft.fillScreen(TFT_BLACK);//color del fondo
 tft.setTextSize(2);
 tft.setTextColor(TFT_WHITE,TFT_BLACK);
 tft.drawString("Elija que programadas",0,40);tft.drawString("revisar",0,60);
 botonAtras();//el boton para retroceder
 uint8_t cord_x=0, cord_y=80, ancho=240, alto=40,presiono=Default;//una vez hallamos decidido bien estos parametros usamos las variables en la funcion init directamente para mas comodidad y prolijidad
 unsigned short int x=500,y=500,posicion,botonActual=Default;//x e y en 500 para no gatillar el atras
 boolean presionado=false;
 
  for(posicion=0; posicion<7; posicion++){//estos for anidados dibujan el teclado
    switch(posicion){ 
    default:
      boton[posicion].initButtonUL(&tft, cord_x, cord_y + posicion * alto, ancho, alto,TFT_WHITE, TFT_BLUE, TFT_WHITE, letras[posicion], 3);//esta funcion dibuja los botones desde las esquina superior izq
      //boton[posicion].initButton(&tft, posciion en X ,posicion en Y, ANCHO ,ALTO , color borde,color relleño, color texto,texto, tamaño fuente del texto);
      boton[posicion].drawButtonRectangular();//esta funcion dibuja el boton con los parametros dados por la funcion anterior
    break; 
    case 6:
      boton[posicion].initButtonUL(&tft, cord_x, 0 , 40, 25,TFT_TRANSPARENT, TFT_TRANSPARENT, TFT_TRANSPARENT,"", 0);//boton de atras
    break; 
    }
  }
  for(posicion=0;posicion<6;posicion++){
    if(Programadas[posicion].Activa) tft.fillCircle(220,100+40*posicion,10,TFT_GREEN);
    else tft.fillCircle(220,100+40*posicion,10,TFT_RED);
  } 

  //esta es la parte touch
  for(posicion=0; posicion <=7; posicion++){
    presionado = tft.getTouch(&x,&y);//devuelve true si se apreta la pantalla y guarda las coordenadas en los parametros que le pasamos(tienen que ser unsigned short int si o si porque sino no los toma)
    if(posicion==7)posicion=0;//para que no cuente al infinito reiniciamos posicion, asi siempre esta chequeando los botones
    if(presionado && boton[posicion].contains(x,y)){
      boton[posicion].press(true);//le decimos al boton que su estado es presionado.sirve para dar pie a otras funciones como justpressed
      boton[posicion].drawButtonRectangular(true);
    }
    else boton[posicion].press(false);
    
    if(boton[posicion].justReleased())presiono=posicion;

    switch (presiono){
    
    case PROGRAMADA_1:
      return PROGRAMADA_1;
      break;
    
    case PROGRAMADA_2:
      return PROGRAMADA_2;
      break;
    
    case PROGRAMADA_3:
     return PROGRAMADA_3;
     break;

    case PROGRAMADA_4:
      return PROGRAMADA_4;
      break;

    case PROGRAMADA_5:
      return PROGRAMADA_5;
      break;
    
    case PROGRAMADA_6:
      return PROGRAMADA_6;
      break;
    
    case BOTON_ATRAS2:
      return ATRAS;
      break;

    }       
  }
}

uint8_t modoManual(){
  uint8_t pastilla;
  selector1Pastilla(&pastilla);
  moverMotores(pastilla);
  Serial.println("se dispenso: "+String(pastilla));
  return 1;
}

void setup() {
  tft.init();
  Serial.begin(9600);
  rtc.begin();
  rtc.adjust(DateTime(2023, 11, 29, 2, 37, 0));
  tft.setRotation(2);//la parte de los pines es la de arriva
  ledcAttachPin(12, 0);
  uint16_t calData[5] = { 258, 3487, 365, 3541, 2 };
  tft.setTouch(calData);
  pinMode(motor1Pin1,OUTPUT);
  pinMode(motor1Pin2,OUTPUT);
  pinMode(motor2Pin1,OUTPUT);
  pinMode(motor2Pin2,OUTPUT);
  pinMode(motor3Pin1,OUTPUT);
  pinMode(motor3Pin2,OUTPUT);
  pinMode(motor4Pin1,OUTPUT);
  pinMode(motor4Pin2,OUTPUT);
  pinMode(infrarrojo,INPUT);
  pinMode(bombaAgua,OUTPUT);
  digitalWrite(bombaAgua,HIGH);
  for(uint8_t posicion=0;posicion<4;posicion++){
    memoriaAlarma.begin(namespacesAlarmas[posicion],false);//accedemos al namespace corresponidente a cada alarma en modo lectura
    Alarma[posicion].Intervalo = memoriaAlarma.getUChar("intervalo",0);//igualamos todos los parametros de la alarma a los guardados en la flash
    Alarma[posicion].DuracionDias = memoriaAlarma.getUChar("duracion",0);
    Alarma[posicion].CantidadPastillas = memoriaAlarma.getUChar("cantidad",0);
    Alarma[posicion].Pastilla = memoriaAlarma.getUChar("pastilla",Default);
    Alarma[posicion].Activa = memoriaAlarma.getBool("activa",false);//igualamos el estado de la alarma al guardado en la flash
    Alarma[posicion].Proxima = {Alarma[posicion].Proxima.year(),Alarma[posicion].Proxima.month(),memoriaAlarma.getUChar("hora",0),memoriaAlarma.getUChar("minuto",0)};
    memoriaAlarma.end();//cerramos el namespace para despues poder abrir otro
  }
DateTime fuck=rtc.now();
Serial.print("hora ahora"+String(fuck.hour())+String(fuck.minute()));
  for(uint8_t posicion=0;posicion<6;posicion++){
    memoriaProgramadas.begin(namespacesProgramadas[posicion],false);//accedemos al namespace corresponidente a cada alarma en modo lectura
    Programadas[posicion].Hora= {fuck.year(),fuck.month(),fuck.day(),memoriaProgramadas.getUChar("horas",Default),memoriaProgramadas.getUChar("minutos",Default)};
    Programadas[posicion].Pastilla = memoriaProgramadas.getUChar("pastilla",Default);
    Programadas[posicion].Dias[0] = memoriaProgramadas.getUChar("dia_1",Default);
    Programadas[posicion].Dias[1] = memoriaProgramadas.getUChar("dia_2",Default);
    Programadas[posicion].Dias[2] = memoriaProgramadas.getUChar("dia_3",Default);
    Programadas[posicion].Dias[3] = memoriaProgramadas.getUChar("dia_4",Default);
    Programadas[posicion].Dias[4] = memoriaProgramadas.getUChar("dia_5",Default);
    Programadas[posicion].Dias[5] = memoriaProgramadas.getUChar("dia_6",Default);
    Programadas[posicion].Dias[6] = memoriaProgramadas.getUChar("dia_7",Default);
    //memoriaProgramadas.putBool("activa",false);
    Programadas[posicion].Activa=memoriaProgramadas.getBool("activa",false);
    memoriaProgramadas.end();//cerramos el namespace para despues poder abrir otro
  }  
  xTaskCreatePinnedToCore(
    loop2,//la funcion que ejecuta la task
    "Task_2",//nombbre que le queremos poner
    100000,//memoria asignada a la task
    NULL,//nose
    0,//prioridad
    &Task_2,//punteron al objeto task
    0//no se
  );
  moverMotores(3);
}

void loop() {
/*if(mostrarHora){
  digitalWrite(32,HIGH);
  digitalWrite(26,LOW);
  delay(750);
  mostrarHora=false;
  digitalWrite(32,LOW);
  digitalWrite(26,LOW);
}*/

/*if(mostrarHora){
  DateTime ahora3=rtc.now();
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE,TFT_BLACK);
  tft.setCursor(200,0);
  tft.print(String(ahora3.hour())+":"+String(ahora3.minute()));
}*/
switch (MenuActual){
  default:
  MenuActual=menuInicio();
  break;
  
  case ALARMA:{//tiene que tener esta llave porque cuando declaras variables dentro de un case hay que usar llaves para determinar su alcance
    int8_t libre=Default;
    for(int posicion=0; posicion<4; posicion++){
      if(!Alarma[posicion].Activa){
        libre=posicion;
        posicion=Default;//esta linea o el break rompen el for
        break;
      }
    }
    Serial.println("ACA");
    if (libre==Default){
      tft.fillScreen(TFT_BLACK);
      tft.setTextSize(2);
      tft.setTextColor(TFT_RED,TFT_BLACK);
      tft.drawString("Limite de alarmas(4)",0,30); tft.drawString("alcanzado",0,50);
      PantallaActual=ATRAS;//si intenta entrar al case va a ir a default y caer en config alarma, asi que la mandamos al case ATRAS para que no suceda nada
      MenuActual=Default;//en case de que no entre al case ATRAS ya seteamos menuactual a default
      retrasoMillis(5000);
    }
   
    
    switch (PantallaActual){
        
        default:
        PantallaActual=configAlarma();
        break;

        case DURACION:
        tecladoNumerico(&Alarma[libre].DuracionDias,DURACION);
        PantallaActual=Default;
        break;

        case INTERVALO:
        tecladoNumerico(&Alarma[libre].Intervalo,INTERVALO);
        PantallaActual=Default;
        break;

        case PASTILLA:
        selector1Pastilla(&Alarma[libre].Pastilla);
        PantallaActual=Default;//la mandamos a default
        break;

        case ATRAS://si el caso es atras reseteamos todos los parametros de la alarma
        Alarma[libre].DuracionDias=0;
        Alarma[libre].Intervalo=0;
        Alarma[libre].Pastilla=Default;
        verificados[PASTILLA]=false;
        verificados[INTERVALO]=false;
        verificados[DURACION]=false;
        PantallaActual=Default;
        MenuActual=Default;
        break;

        case CONFIRMADO:
        Alarma[libre].Activa=true;
        Alarma[libre].Proxima=rtc.now()+TimeSpan(0,Alarma[libre].Intervalo,0,0);//igualamos al timepo actual sumandole 
        Alarma[libre].CantidadPastillas = (Alarma[libre].DuracionDias*24)/Alarma[libre].Intervalo;//determinamos la cantidad de pastillas dividiendo los cantidad dias*24 sobre el intervalo
        verificados[0]=false;verificados[1]=false;verificados[2]=false;verificados[3]=false;//reiniciamos los verificadores a falso para la poxima ves que sean usados
        memoriaAlarma.begin(namespacesAlarmas[libre],false);
        memoriaAlarma.putUChar("cantidad",Alarma[libre].CantidadPastillas);
        memoriaAlarma.putUChar("intervalo",Alarma[libre].Intervalo);
        memoriaAlarma.putUChar("duracion",Alarma[libre].DuracionDias);
        memoriaAlarma.putUChar("pastilla",Alarma[libre].Pastilla);
        memoriaAlarma.putBool("activa",Alarma[libre].Activa);
        memoriaAlarma.putUChar("hora",Alarma[libre].Proxima.hour());
        memoriaAlarma.putUChar("minuto",Alarma[libre].Proxima.minute());
        memoriaAlarma.end();
        pantallaCantPastillas(Alarma[libre].CantidadPastillas);
        PantallaActual=Default;
        MenuActual=Default;
        break;
      }  
    }
  break;

  case PROGRAMADA:{
    int8_t libre=Default;
    for(int posicion=0; posicion<6; posicion++){
      if(!Programadas[posicion].Activa){
        libre=posicion;
        posicion=Default;//esta linea o el break rompen el for
        break;
      }
    }
    if (libre==Default){
      tft.fillScreen(TFT_BLACK);
      tft.setTextSize(3);
      tft.setTextColor(TFT_RED,TFT_BLACK);
      tft.drawString("LIMITE(6)",90,30); tft.drawString("ALCANZADO",50,50);
      PantallaActual=ATRAS;//si intenta entrar al case va a ir a default y caer en config alarma, asi que la mandamos al case ATRAS para que no suceda nada
      MenuActual=Default;//en case de que no entre al case ATRAS ya seteamos menuactual a default
      retrasoMillis(5000);
    }    
    
    switch (PantallaActual){
    
    default:
      PantallaActual=TECLADO_PASTILLA;
      estadoPrevio=Default;
    break;
    
    case TECLADO_PASTILLA:
      estadoPrevio=Default;
      PantallaActual=TECLADO_DIAS;
      PantallaActual=selector1Pastilla(&Programadas[libre].Pastilla);
    break;

    case TECLADO_DIAS:
      estadoPrevio=TECLADO_PASTILLA;
      PantallaActual=TECLADO_HORA;
      PantallaActual=tecladoSemanal(Programadas[libre].Dias);
    break;

    case TECLADO_HORA:
      estadoPrevio=TECLADO_DIAS;
      PantallaActual=CONFIRMADO;
      PantallaActual=tecladoTiempo(&Programadas[libre].Hora);
    break;

    case CONFIRMADO:
      confirmado(&Programadas[libre].Activa);
      memoriaProgramadas.begin(namespacesProgramadas[libre],false);
      memoriaProgramadas.putUChar("pastilla",Programadas[libre].Pastilla);
      memoriaProgramadas.putUChar("dia_1",Programadas[libre].Dias[0]);
      memoriaProgramadas.putUChar("dia_2",Programadas[libre].Dias[1]);
      memoriaProgramadas.putUChar("dia_3",Programadas[libre].Dias[2]);
      memoriaProgramadas.putUChar("dia_4",Programadas[libre].Dias[3]);
      memoriaProgramadas.putUChar("dia_5",Programadas[libre].Dias[4]);
      memoriaProgramadas.putUChar("dia_6",Programadas[libre].Dias[5]);
      memoriaProgramadas.putUChar("dia_7",Programadas[libre].Dias[6]);
      memoriaProgramadas.putUChar("horas",Programadas[libre].Hora.hour());
      memoriaProgramadas.putUChar("minutos",Programadas[libre].Hora.minute());
      memoriaProgramadas.putBool("activa",Programadas[libre].Activa);
      memoriaProgramadas.end();
      PantallaActual=Default;
      MenuActual=Default;
    break;

    case ATRAS:
      PantallaActual=estadoPrevio;
      if (estadoPrevio==Default) MenuActual=Default;   
    break;
  }  
  break;
  }

  case EXISTENTES:
  
    switch (PantallaActual){
  
    default:
    PantallaActual=Default;
    PantallaActual=menuExistentes();
    break;

    case ALARMA:
    subMenu=listaAlarmas();
    switch (subMenu){
    case ALARMA_1:
      infoALarma(&Alarma[subMenu],(subMenu+1));
      break;
    
    case ALARMA_2:
      infoALarma(&Alarma[subMenu],(subMenu+1));
      break;

    case ALARMA_3:
      infoALarma(&Alarma[subMenu],(subMenu+1));
      break;

    case ALARMA_4:
      infoALarma(&Alarma[subMenu],(subMenu+1));
      break;
    
    case ATRAS:
      subMenu=Default;
      PantallaActual=Default;
      break;            
    }
    break;
  

    case PROGRAMADA:
    subMenu=listaProgramadas();
    switch (subMenu){
    case PROGRAMADA_1:
      infoProgramada(&Programadas[subMenu],(subMenu+1));
      break;
    
    case PROGRAMADA_2:
      infoProgramada(&Programadas[subMenu],(subMenu+1));
      break;

    case PROGRAMADA_3:
      infoProgramada(&Programadas[subMenu],(subMenu+1));
      break;

    case PROGRAMADA_4:
      infoProgramada(&Programadas[subMenu],(subMenu+1));
      break;
    
    case PROGRAMADA_5:
      infoProgramada(&Programadas[subMenu],(subMenu+1));
      break;

    case PROGRAMADA_6:
      infoProgramada(&Programadas[subMenu],(subMenu+1));
      break;

    case ATRAS:
      subMenu=Default;
      PantallaActual=Default;
      break;            
    }
    break;

    case ATRAS: 
      MenuActual=Default;
      PantallaActual=Default;
    break;
  }

  break;

  case CONFIGURACION:
    
    switch(PantallaActual){

      default:
      PantallaActual=menuConfiguracion();
      break;

      case AGUA:
      opcionesAgua(&cantidadAgua);
      Serial.println("YA ESTA");
      PantallaActual=Default;
      break;

      case CANCION:
      opcionesMusica(&cancionElegida);
      tocaCancion();
      PantallaActual=Default;
      break;
      
      case MANUAL:
      modoManual();
      PantallaActual=Default;
      break;

      case ATRAS:
      PantallaActual=Default;
      MenuActual=Default;
    }
    break;
  }
}
