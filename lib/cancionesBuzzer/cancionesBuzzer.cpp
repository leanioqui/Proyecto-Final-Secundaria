#include "cancionesBuzzer.h"

#define Si2 1975
#define LaS2 1864
#define La2 1760
#define SolS2 1661
#define Sol2 1567
#define FaS2 1479
#define Fa2 1396
#define Mi2 1318
#define ReS2 1244
#define Re2 1174
#define DoS2 1108
#define Do2 1046
// octava baja
#define Si 987
#define LaS 932
#define La 880
#define SolS 830
#define Sol 783
#define FaS 739
#define Fa 698
#define Mi 659
#define ReS 622
#define Re 587
#define DoS 554
#define Do 523

// definimos las notas
/*static int redonda=0;
static int redondap=0;
static int blanca= 0;
static int blancap=0;
static int negra=0;
static int negrap=0;
static int corchea=0;
static int corcheap =0;
static int semicorchea=0;
static int semicorcheap=0;
static int bpm= 120;*/

/*
negra= 35000/bpm;
negrap=negra*1.5;
blanca= negra*2;
blancap=blanca*1.5;
redonda= negra*4;
redondap= redonda*1.5;
corchea= negra/2;
corcheap=corchea*1.5;
semicorchea= negra/4;
semicorcheap=semicorchea*1.5;
*/

void retrasoMillisBuzzer(unsigned long tiempo)
{
  unsigned long tiempoInicio = 0;
  tiempoInicio = millis();

  while (millis() - tiempoInicio < tiempo)
  {
  }
}

void estrellita()
{

  ledcWriteTone(0, Sol); //(pin, frecuencia)
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Mi);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Mi);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);

  ledcWriteTone(0, Do);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Do);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);

  ledcWriteTone(0, Re);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Do);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Do);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);

  ledcWriteTone(0, Re);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Do);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Do);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);

  ledcWriteTone(0, Sol); //(pin, frecuencia)
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Mi);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Mi);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);

  ledcWriteTone(0, Do);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Do);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  retrasoMillisBuzzer(1500);
}

void cancionX()
{

  ledcWriteTone(0, Sol); //(pin, frecuencia)
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Do);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Mi);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol); //(pin, frecuencia)
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Do);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Mi);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Do);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Do);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Re);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Re);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Fa);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Mi);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Re);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  ledcWriteTone(0, Do);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(250);
  retrasoMillisBuzzer(1500);
}

void himnoDeLaAlegria()
{

  ledcWriteTone(0, Mi2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Mi2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Fa2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Sol2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Sol2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Fa2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Mi2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);

  ledcWriteTone(0, Do2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Do2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Mi2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Mi2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re2);
  retrasoMillisBuzzer(75);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(75);
  ledcWriteTone(0, Re2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);

  ledcWriteTone(0, Mi2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Mi2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Fa2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Sol2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Sol2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Fa2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Mi2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);

  ledcWriteTone(0, Do2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Do2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Mi2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Re2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Do2);
  retrasoMillisBuzzer(75);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(75);
  ledcWriteTone(0, Do2);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  retrasoMillisBuzzer(1500);
}

void cancionY()
{
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);

  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Si);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, La);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, Sol);
  retrasoMillisBuzzer(125);
  ledcWriteTone(0, 0);
  retrasoMillisBuzzer(125);
  retrasoMillisBuzzer(1500);
}