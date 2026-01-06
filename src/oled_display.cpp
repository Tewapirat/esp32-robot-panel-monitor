#include "oled_display.h"

OledDisplay::OledDisplay()
  : display_(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET) {}

bool OledDisplay::begin() {
  if (!display_.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    return false;
  }
  display_.clearDisplay();
  display_.display();
  return true;
}

void OledDisplay::render(const AppState& st) {
  float dist = calculateDistance(st.counter, st.currentPanelLength);

  display_.clearDisplay();
  display_.setTextSize(1);
  display_.setTextColor(SSD1306_WHITE);

  display_.setCursor(0, 0);
  display_.print("CNT:");
  display_.print(st.counter);

  display_.setCursor(0, 12);
  display_.print(directionToString(st.currentDirection));

  display_.setCursor(0, 24);
  display_.print("DIS:");
  display_.print(dist, 2);
  display_.print("m");

  display_.display();
}
