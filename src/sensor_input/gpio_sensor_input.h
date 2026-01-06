#pragma once
#include <Arduino.h>
#include "interface/interface_sensor_input.h"
#include "config.h"

class GpioSensorInput : public ISensorInput {
public:
  void begin() override {
    pinMode(PIN_PROX_FRONT, INPUT_PULLUP);
    pinMode(PIN_PROX_BACK,  INPUT_PULLUP);
  }

  void tick(unsigned long /*now*/) override {
    // no-op for GPIO input
  }

  SensorReading read() override {
    SensorReading r{};
    r.front = digitalRead(PIN_PROX_FRONT);
    r.back  = digitalRead(PIN_PROX_BACK);
    return r;
  }
};
