#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "config.h"
#include "app_state.h"

class OledDisplay {
public:
  OledDisplay();
  bool begin();
  void render(const AppState& st);

private:
  Adafruit_SSD1306 display_;
};
