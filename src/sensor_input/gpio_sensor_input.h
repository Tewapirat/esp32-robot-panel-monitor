#pragma once
#include "interface/interface_sensor_input.h"
#include "config.h"

class GpioSensorInput : public ISensorInput {
public:
  void begin() override {
    pinMode(PIN_PROX_FRONT, INPUT_PULLUP);
    pinMode(PIN_PROX_BACK,  INPUT_PULLUP);
  }

  SensorReading read() override {
    SensorReading r{};
        r.front = digitalRead(PIN_PROX_FRONT);
        r.back  = digitalRead(PIN_PROX_BACK);
    return r;
  }
};

