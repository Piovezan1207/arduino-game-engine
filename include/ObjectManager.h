#ifndef OBJECT_MANAGER_H
#define OBJECT_MANAGER_H

#include "Object.h"
#include <Arduino.h>
struct ObjectData {
    Object object;
    String nickname;
    int positionX;
    int positionY;
};

class ObjectManager {
    private:
    public:
    ObjectData objects[20]; // Assuming a maximum of 20 objects
    int numObjects;
    ObjectManager();
    void clearAllObjects();
    int addObject(Object object, String nickname, int positionX, int positionY);
    int removeObject(String nickname);
    int moveObject(String nickname, int newX, int newY);
};

#endif // OBJECT_MANAGER_H