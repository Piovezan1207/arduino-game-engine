#ifndef LED_SCREEN_ADAPTER_H
#define LED_SCREEN_ADAPTER_H
#include <Adafruit_NeoPixel.h>
#include <Arduino.h>

class LedScreenAdapter {
private:
    Adafruit_NeoPixel np1p;
public:
    int screenWidth;
    int screenHeight;
    LedScreenAdapter();
    void beginScreen(int width, int height, int pin);
    void updateScreen(byte* frameBuffer);
};

#endif // LED_SCREEN_ADAPTER_H