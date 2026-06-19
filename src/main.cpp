#include <Arduino.h>
#include "ObjectManager.h"
#include "FrameGenerator.h"
#include "LedScreenAdapter.h"



LedScreenAdapter ledScreennAdapter;
FrameGenerator frameGenerator(10, 15);
ObjectManager objectManager;
Object obj1(size{3,1}, color{255,0,0});
Object obj2(size{3,5}, color{0,255,0});
Object fundo(size{6,7}, color{10,10,10});


void setup() {
  Serial.begin(9600);
  Serial.println("Starting setup...");
  ledScreennAdapter.beginScreen(10, 15, 2);
  // objectManager.addObject(obj1, "a1", 3, 4);
  // objectManager.addObject(fundo, "f", 4, 4);
  // objectManager.addObject(obj2, "b", 5, 5);
  // objectManager.addObject(obj1, "a", 1, 2);
  
}

void loop() {
 
  objectManager.addObject(obj1, "a", 0, 0);
  
  for (int i = 0; i <10; i++){
    delay(100);
    // objectManager.moveObject("b", 5-i, 5-i);
   objectManager.moveObject("a", 1+i, 2+i);

    byte* framePointer = frameGenerator.generateFrame(objectManager);
    ledScreennAdapter.updateScreen(framePointer);
  }
  objectManager.removeObject("a");


  objectManager.addObject(obj1, "a", 5, 5);
  
  for (int i = 0; i <5; i++){
    delay(100);
    // objectManager.moveObject("b", 5-i, 5-i);
   objectManager.moveObject("a", 1+i, 2+i);

    byte* framePointer = frameGenerator.generateFrame(objectManager);
    ledScreennAdapter.updateScreen(framePointer);
  }
  objectManager.removeObject("a");

}

