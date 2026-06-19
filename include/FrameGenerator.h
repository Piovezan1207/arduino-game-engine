#ifndef FRAME_GENERATOR_H
#define FRAME_GENERATOR_H

#include "ObjectManager.h"
#include <Arduino.h>

class FrameGenerator {
    private:
    byte frameBuffer[10][15][3]; // Assuming a maximum frame size of 128x128 pixels with RGB color
    public:
    int frameWidth;
    int frameHeight;
    FrameGenerator(int width, int height);
    byte* generateFrame(ObjectManager& objectManager); //Returns a pointer to the frame buffer
};

#endif // FRAME_GENERATOR_H