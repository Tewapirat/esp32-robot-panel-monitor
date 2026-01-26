// File: include/app_state.h
#pragma once

#include <Arduino.h>
#include "config.h"

// ===== Enums =====
enum ConfigMode { MODE_NONE, MODE_VERTICAL, MODE_HORIZONTAL };
enum Direction  { DIR_STOP, DIR_FORWARD, DIR_BACKWARD };
enum StepState  { STEP_IDLE, STEP_WAIT_BACK, STEP_WAIT_FRONT };

// ===== Mission log storage =====
static const int MISSION_LOG_CAP = 20;

struct MissionLogEntry {
  String name;
  int rows = 0;
  int cols = 0;
  long totalPanels = 0;
  float panelPowerW = 0.0f;
  unsigned long startMs = 0;
  unsigned long endMs = 0;
};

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

  // ===== Mission runtime (current) =====
  bool missionActive = false;
  String missionName = "";
  unsigned long missionStartMs = 0;
  unsigned long missionEndMs   = 0;

  // ===== Completed mission logs (ring buffer) =====
  MissionLogEntry missionLogs[MISSION_LOG_CAP];
  int missionLogCount = 0; // <= CAP
  int missionLogHead  = 0; // next write index [0..CAP-1]
};

// ===== Helper function declarations =====
float  calculateDistance(long cnt, float len);
float  calculateEnergyWh(long cnt, float powerW);

String directionToString(Direction d);
String configToString(ConfigMode m);

long   clampCounter(long value, long totalPanels);
String computeStatusText(StepState stepState, Direction dir);

// ===== Mission helpers =====
void startMission(AppState& st, const String& name, unsigned long nowMs);
void stopMission(AppState& st, unsigned long nowMs);

// ===== Log helpers =====
void appendMissionLog(AppState& st, const MissionLogEntry& e);

// ===== Delete Log =====
bool deleteMissionLogByIndex(AppState& st, int indexNewestFirst);
void clearMissionLogs(AppState& st);
