#include <stdio.h>
#include <string.h>

#include "daisy_seed.h"
#include "dev/oled_ssd130x.h"

using namespace daisy;

// This is a 4Wire SPI Transport controlling an 128x64 sized SSDD1306, which is what I purchased
using MyOledDisplay = OledDisplay<SSD130x4WireSpi128x64Driver>;

DaisySeed hw;
MyOledDisplay display;

int main() {
    hw.Configure();
    hw.Init();

    MyOledDisplay::Config displayConfig;
    displayConfig.driver_config.transport_config.pin_config.dc = seed::D9;
    displayConfig.driver_config.transport_config.pin_config.reset = seed::D11;
    display.Init(displayConfig);

    uint8_t messageIdx = 0;
    char strbuff[128];
    while (true) {
        System::Delay(500);
        switch (messageIdx) {
            case 0: sprintf(strbuff, "Testing. . ."); break;
            case 1: sprintf(strbuff, "Daisy. . ."); break;
            case 2: sprintf(strbuff, "1. . ."); break;
            case 3: sprintf(strbuff, "2. . ."); break;
            case 4: sprintf(strbuff, "3. . ."); break;
            default: break;
        }
        messageIdx = (messageIdx + 1) % 5;
        display.Fill(true);
        display.SetCursor(0, 0);
        display.WriteString(strbuff, Font_11x18, false);
        display.Update();
    }
}