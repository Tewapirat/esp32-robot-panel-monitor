// File: src/app_state.cpp
#include "app_state.h"

float calculateDistance(long cnt, float len) {
  return (float)cnt * len;
}

float calculateEnergyWh(long cnt, float powerW) {
  return (float)cnt * powerW;
}

String directionToString(Direction d) {
  if (d == DIR_FORWARD)  return "FORWARD";
  if (d == DIR_BACKWARD) return "BACKWARD";
  return "STOP";
}

String configToString(ConfigMode m) {
  if (m == MODE_VERTICAL)   return "VERTICAL";
  if (m == MODE_HORIZONTAL) return "HORIZONTAL";
  return "NONE";
}

long clampCounter(long value, long totalPanels) {
  if (totalPanels > 0 && value > totalPanels) return totalPanels;
  if (value < 0) return 0;
  return value;
}

String computeStatusText(StepState stepState, Direction dir) {
  if (stepState != STEP_IDLE) return "WAIT";
  if (dir == DIR_FORWARD)     return "FORWARD";
  if (dir == DIR_BACKWARD)    return "BACKWARD";
  return "STOP";
}
