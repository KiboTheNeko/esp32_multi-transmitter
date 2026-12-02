#include <U8x8lib.h>
U8X8_SH1106_128X64_NONAME_HW_I2C display(U8X8_PIN_NONE);
// swap in U8X8_SSD1306_128X64_NONAME_HW_I2C for the second run

void setup() {
  display.begin();
  display.setPowerSave(0);
  uint8_t tile[8] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};
  for (uint8_t r = 0; r < 8; r++)
    for (uint8_t c = 0; c < 16; c++)
      display.drawTile(c, r, 1, tile);
}
void loop() {}