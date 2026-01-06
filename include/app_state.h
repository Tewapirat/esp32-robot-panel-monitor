// File: include/app_state.h
#pragma once

#include <Arduino.h>
#include "config.h"   // สำคัญ: ต้องมาก่อนใช้ PANEL_LENGTH_VERTICAL/HORIZONTAL

// ===== Enums =====
enum ConfigMode { MODE_NONE, MODE_VERTICAL, MODE_HORIZONTAL };
enum Direction  { DIR_STOP, DIR_FORWARD, DIR_BACKWARD };
enum StepState  { STEP_IDLE, STEP_WAIT_BACK, STEP_WAIT_FRONT };

// ===== App state =====
struct AppState {
  // Counter / energy
  long  counter      = 0;
  float panelPowerW  = 650.0f;
  long  totalPanels  = 0;

  // Config
  ConfigMode currentConfigMode   = MODE_VERTICAL;
  float      currentPanelLength  = PANEL_LENGTH_VERTICAL;

  // Motion state
  Direction currentDirection = DIR_STOP;
  StepState stepState = STEP_IDLE;

  // ---- Added: for sensor_stepper.cpp ----
  uint32_t lastActivityTime = 0;
  uint32_t stepStartTime    = 0;
  uint8_t  prevFrontState   = HIGH;
  uint8_t  prevBackState    = HIGH;
};

// ===== Helper function declarations =====
float  calculateDistance(long cnt, float len);
float  calculateEnergyWh(long cnt, float powerW);

String directionToString(Direction d);
String configToString(ConfigMode m);

long   clampCounter(long value, long totalPanels);
String computeStatusText(StepState stepState, Direction dir);
