#include "ObjectManager.h"

ObjectManager::ObjectManager(){
    numObjects = 0;
}

void ObjectManager::clearAllObjects() {
    numObjects = 0;
}

int ObjectManager::addObject(Object object, String nickname, int positionX=0, int positionY=0) {
    if (numObjects < 150) {
        for (int i = 0; i < numObjects; i++) {
            if (this->objects[i].nickname == nickname && nickname != "") {
                // Object with the same nickname already exists, do not add
                // Serial.println("Error: Object with nickname '" + nickname + "' already exists.");
                return -1;
            }
        }
        
        this->objects[numObjects].object = object;
        this->objects[numObjects].nickname = nickname;
        this->objects[numObjects].positionX = positionX;
        this->objects[numObjects].positionY = positionY;
        Serial.println("Adding object: " + this->objects[numObjects].nickname + " with id: " + String(numObjects));
        numObjects++;
        return 0;
    }
    return -1;
}

int ObjectManager::removeObject(String nickname) {
    int index = -1;
    for (int i = 0; i < numObjects; i++) {
        if (this->objects[i].nickname == nickname) {
            index = i;
            break;
        }
    }
    if (index >= 0 && index < numObjects) {
        for (int i = index; i < numObjects - 1; i++) {
            this->objects[i] = this->objects[i + 1];
        }
        numObjects--;
        return 0;
    }
    return -1;
}

int ObjectManager::moveObject(String nickname, int newX, int newY) {
    for (int i = 0; i < numObjects; i++) {
        // Serial.println("Checking object: " + String(this->objects[i].positionX) + ", " + String(this->objects[i].positionY) + " with nickname: " + this->objects[i].nickname);
        if (this->objects[i].nickname == nickname) {
            this->objects[i].positionX = newX;
            this->objects[i].positionY = newY;
            return 0;
        }
    }
    return -1;
}