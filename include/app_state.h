// File: include/app_state.h
#pragma once

#include <Arduino.h>
#include "config.h"

// ===== Enums =====
enum ConfigMode { MODE_NONE, MODE_VERTICAL, MODE_HORIZONTAL };
enum Direction  { DIR_STOP, DIR_FORWARD, DIR_BACKWARD };
enum StepState  { STEP_IDLE, STEP_WAIT_BACK, STEP_WAIT_FRONT };

// ===== App state =====
struct AppState {
  long  counter     = 0;
  float panelPowerW = 650.0f;
  long  totalPanels = 0;

  ConfigMode currentConfigMode  = MODE_VERTICAL;
  float      currentPanelLength = PANEL_LENGTH_VERTICAL;

  Direction currentDirection = DIR_STOP;
  StepState stepState        = STEP_IDLE;

  // for sensor_stepper.cpp
  unsigned long lastActivityTime = 0;
  unsigned long stepStartTime    = 0;
  int prevFrontState = HIGH;
  int prevBackState  = HIGH;

    // Layout (monitor)
  int panelRows = 0;  // Vertical
  int panelCols = 0;  // Horizontal

};

// ===== Helper function declarations =====
float  calculateDistance(long cnt, float len);
float  calculateEnergyWh(long cnt, float powerW);

String directionToString(Direction d);
String configToString(ConfigMode m);

long   clampCounter(long value, long totalPanels);
String computeStatusText(StepState stepState, Direction dir);
