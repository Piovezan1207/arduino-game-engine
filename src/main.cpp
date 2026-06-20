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
Object obj1(size{3,1}, color{255,0,0});
Object obj2(size{3,5}, color{0,255,0});
Object obj3(size{3,5}, color{0,80,34});

unsigned long previousMillis = 0;
int interval = 400; // Intervalo de 1 segundo para mudança de objetos
int step = 0;

void refleshScreen();

void setup() {
  Serial.begin(9600);
  Serial.println("Starting setup...");

  /*
  Inicializando o adaptador de dados para o modelo de tela LED. O modelo de tela é de 10x15 pixels, e o pino de controle é o 2.
   */
  ledScreennAdapter.beginScreen(10, 15, 2);
  
}

void loop() {
  
  if(millis() - previousMillis >= interval) {
    previousMillis = millis();

    switch (step)
    {
    case 1: objectManager.addObject(obj1, "a", 0, 0);  break;

    case 2: objectManager.addObject(obj1, "b", 5, 5);  break;

    case 3: objectManager.moveObject("a", 1, 8); break;

    case 4: objectManager.removeObject("a"); break;

    case 5: objectManager.removeObject("b"); break;

    case 6: objectManager.addObject(obj2, "c", 0, 0); break;

    case 7: objectManager.addObject(obj1, "a", 3, 3);  break;

    case 8: objectManager.addObject(obj3, "d", 3, 10);  break;

    case 9:

    for(int i = 0; i< 16; i++){
      objectManager.moveObject("a", 3, 3+i); 
      objectManager.moveObject("c", 0, i); 
      objectManager.moveObject("d", 3, 10+i); 
      refleshScreen();
      delay(100);
    }
    break;

    case 10: objectManager.clearAllObjects(); break;
    
    default: step = 0; break;
    }
    step++;
  }

  refleshScreen();

}

void refleshScreen() {
  byte* frameBuffer = frameGenerator.generateFrame(objectManager);
  ledScreennAdapter.updateScreen(frameBuffer);
}


