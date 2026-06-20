#include <Arduino.h>
#include "ObjectManager.h"
#include "FrameGenerator.h"
#include "LedScreenAdapter.h"

LedScreenAdapter ledScreennAdapter;
FrameGenerator frameGenerator(10, 15);
ObjectManager objectManager;

/*
Criando objetos para serem colcoados em cena:

object NOME(size{LARGURA,ALTURA}, color{R,G,B})

*/
Object obj1(size{1,1}, color{255,0,0});
Object obj2(size{1,1}, color{255,255,255});

unsigned long previousMillis = 0;
int interval = 400; // Intervalo de 1 segundo para mudança de objetos
int step = 0;

const int pinA = 3; // Conectado ao CLK no KY-040
const int pinB = 4; // Conectado ao DT no KY-040
const int pinSW = 5; // Conectado ao SW no KY-040



int encoderPosCount = 0;
int pinALast;
int aVal;
boolean bCW;

void refleshScreen();
int getEncoderValue();

int lastx, lasty = 0;
bool direction = 1;
unsigned long time;

void setup() {
  
  Serial.begin(9600);
  Serial.println("Starting setup...");

  /*
  Inicializando o adaptador de dados para o modelo de tela LED. O modelo de tela é de 10x15 pixels, e o pino de controle é o 2.
   */
  ledScreennAdapter.beginScreen(10, 15, 2);

  pinMode(pinA,INPUT);
  pinMode(pinB,INPUT);
  pinMode(pinSW,INPUT_PULLUP);

  // objectManager.addObject(obj1, "a", 0,0);
  objectManager.addObject(obj2, "b", 0,0);

  // Lê o pino A, essa é a última posição
  pinALast = digitalRead(pinA);
  
}

void loop() {
  
  getEncoderValue();

  if (direction){
    objectManager.moveObject("b", encoderPosCount, lasty);
    lastx = encoderPosCount;
  }
  else{
    objectManager.moveObject("b", lastx, encoderPosCount);
    lasty = encoderPosCount;
  }

  if (!digitalRead(pinSW)){
    Serial.println("Btn");
   
    refleshScreen();
    
    time = millis();
    bool flag = 0;
    while(!digitalRead(pinSW)){
      if (millis() - time > 450  && flag == 0){
        flag = 1;
        
        obj2.setColor(color{0,0,255});
        objectManager.addObject(obj1, "", lastx,lasty);
        objectManager.removeObject("b");
        objectManager.addObject(obj2, "b", lastx,lasty);
        Serial.print("Desenho fixado!");
        refleshScreen();
      }
    }
    if (!flag){
    direction = !direction;
    if(direction) {encoderPosCount = lastx;}
    else{ encoderPosCount = lasty;}
    }
    else{
    obj2.setColor(color{255,255,255});
    objectManager.removeObject("b");
    objectManager.addObject(obj2, "b", lastx,lasty);
    }
  };

  refleshScreen();

}

void refleshScreen() {
  byte* frameBuffer = frameGenerator.generateFrame(objectManager);
  ledScreennAdapter.updateScreen(frameBuffer);
}

int getEncoderValue(){
  aVal = digitalRead(pinA);
  if (aVal != pinALast){ // Significa que o knob está rodando
  // Para saber a direção é preciso ler o pino B.
  if (digitalRead(pinB) != aVal) { // A mudou primeiro - Sentido Horário
  encoderPosCount++;
  bCW = true;
  } else {// Se não B mudou primeiro - Sentido Anti-horário
  bCW = false;
  encoderPosCount--;
  }

  }
  pinALast = aVal; //Atualiza a última leitura
  return encoderPosCount;
}

