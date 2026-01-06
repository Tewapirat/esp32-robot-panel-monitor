#pragma once
#include <Arduino.h>
#include "app_state.h"
#include "config.h"

class SensorStepper {
public:
  void updateWithReadings(AppState& st, unsigned long now, int frontState, int backState);

private:
  void applyIdleTimeout(AppState& st, unsigned long now);
};
