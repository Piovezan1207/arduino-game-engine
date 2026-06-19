#include "FrameGenerator.h"

FrameGenerator::FrameGenerator(int width, int height) {
    this->frameWidth = width;
    this->frameHeight = height;
    // Initialize the frame buffer with black color
    for (int i = 0; i < this->frameWidth; i++) {
        for (int j = 0; j < this->frameHeight; j++) {
            this->frameBuffer[i][j][0] = 0; // R
            this->frameBuffer[i][j][1] = 0; // G
            this->frameBuffer[i][j][2] = 0; // B
        }
    }
}

byte* FrameGenerator::generateFrame(ObjectManager& objectManager) {
    // Implementation for generating the frame based on object positions
    //limpa o frame buffer
    for (int i = 0; i < this->frameWidth; i++) {
        for (int j = 0; j < this->frameHeight; j++) {
            this->frameBuffer[i][j][0] = 0; // R
            this->frameBuffer[i][j][1] = 0; // G
            this->frameBuffer[i][j][2] = 0; // B
        }
    }
        for (int i = 0; i < objectManager.numObjects; i++) {
            ObjectData objData = objectManager.objects[i];
            int startX = objData.positionX;
            int startY = objData.positionY;
            int endX = startX + objData.object.objSize.width;
            int endY = startY + objData.object.objSize.height;
    
            // Draw the object on the frame buffer
            for (int x = startX; x < endX && x < this->frameWidth; x++) {
                for (int y = startY; y < endY && y < this->frameHeight; y++) {
                    this->frameBuffer[x][y][0] = objData.object.objColor.r; // R
                    this->frameBuffer[x][y][1] = objData.object.objColor.g; // G
                    this->frameBuffer[x][y][2] = objData.object.objColor.b; // B
                }
            }
        }
    return &this->frameBuffer[0][0][0];
}