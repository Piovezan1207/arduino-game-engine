#include "LedScreenAdapter.h"
#include <Adafruit_NeoPixel.h>


LedScreenAdapter::LedScreenAdapter() {
    
}
void LedScreenAdapter::beginScreen(int width, int height, int pin) {
    this->screenWidth = width;
    this->screenHeight = height;
    this->np1p = Adafruit_NeoPixel((width * height), pin, NEO_GRB + NEO_KHZ800);
    this->np1p.begin();
    this->np1p.fill(0x000000, 0,( width * height)); // Clear the screen
    this->np1p.show();
}


void LedScreenAdapter::updateScreen(byte* frameBuffer) {
    
    bool flag = true;
    for (int y = 0; y < this->screenHeight; y++) {
        for (int x = 0; x < this->screenWidth; x++) {
            // Calcular índice de LED (zigue-zague)
            int ledIdx = y * this->screenWidth + (flag ? x : (this->screenWidth - 1 - x));
            
            // Calcular índice no array linearizado frameBuffer[width][height][3]
            // frameBuffer é linearizado: [x*height*3 + y*3 + component]
            int bufferBaseIdx = (x * this->screenHeight + y) * 3;
            
            // Extrair RGB do buffer linearizado
            int r = frameBuffer[bufferBaseIdx];
            int g = frameBuffer[bufferBaseIdx + 1];
            int b = frameBuffer[bufferBaseIdx + 2];
            
            // Combinar em uint32_t (formato 0xRRGGBB)
            uint32_t color = ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
            
            this->np1p.setPixelColor(ledIdx, color);
        }
        flag = !flag;
    }
    this->np1p.show();
}
// void LedScreenAdapter::updateScreen(int* frameBuffer) {
//     for (int y = 0; y < this->screenHeight; y++) {
//         for (int x = 0; x < this->screenWidth; x++) {
//             int frameBufferIndex = y * this->screenWidth + x;
//             int ledIndex;
            
//             if (y % 2 == 0) {
//                 // Linha par: esquerda para direita
//                 ledIndex = y * this->screenWidth + x;
//             } else {
//                 // Linha ímpar: direita para esquerda (zigue-zague)
//                 ledIndex = y * this->screenWidth + (this->screenWidth - 1 - x);
//             }
            
//             this->np1p.setPixelColor(ledIndex, frameBuffer[frameBufferIndex]);
//         }
//     }
//     this->np1p.show();
// }

// void set_screen(long (*array)[10]) {
//   bool flag = true;
//   for (int i = 0; i < 15; i++) {
//     for (int j = 0; j < 10; j++) {
//       int idx = i * 10 + (flag ? j : 9 - j);
//       this->np1p.setPixelColor(idx, array[i][j]);
//     }
//     flag = !flag;
//   }
//   this->np1p.show();
// }


