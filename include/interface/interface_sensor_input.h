#pragma once
#include <Arduino.h>

struct SensorReading {
  int front = HIGH;
  int back  = HIGH;
};

class ISensorInput {
public:
  virtual ~ISensorInput() = default;
  virtual void begin() = 0;
  virtual SensorReading read() = 0;
  virtual void tick(unsigned long now) { (void)now; } 
};
