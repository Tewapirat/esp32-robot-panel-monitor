// File: src/app_state.cpp
#include "app_state.h"

static String truncateStr(const String& s, size_t maxLen) {
  if (s.length() <= maxLen) return s;
  return s.substring(0, maxLen);
}

float calculateDistance(long cnt, float len) { return (float)cnt * len; }
float calculateEnergyWh(long cnt, float powerW) { return (float)cnt * powerW; }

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

// ===== Log helpers =====
void appendMissionLog(AppState& st, const MissionLogEntry& e) {
  st.missionLogs[st.missionLogHead] = e;
  st.missionLogHead = (st.missionLogHead + 1) % MISSION_LOG_CAP;
  if (st.missionLogCount < MISSION_LOG_CAP) st.missionLogCount++;
}

// ===== Mission helpers =====
void startMission(AppState& st, const String& name, unsigned long nowMs) {
  st.missionActive  = true;
  st.missionName    = truncateStr(name, 40);
  st.missionStartMs = nowMs;
  st.missionEndMs   = 0;
}

void stopMission(AppState& st, unsigned long nowMs) {
  if (!st.missionActive) return;

  st.missionEndMs = nowMs;

  // Push log only when mission has a name and has a valid duration
  if (st.missionName.length() > 0 && st.missionEndMs >= st.missionStartMs) {
    MissionLogEntry e;
    e.name       = truncateStr(st.missionName, 40);
    e.rows       = st.panelRows;
    e.cols       = st.panelCols;
    e.totalPanels= st.totalPanels;
    e.panelPowerW= st.panelPowerW;
    e.startMs    = st.missionStartMs;
    e.endMs      = st.missionEndMs;

    appendMissionLog(st, e);
  }

  st.missionActive = false;
}

void clearMissionLogs(AppState& st) {
  st.missionLogCount = 0;
  st.missionLogHead  = 0;
}

bool deleteMissionLogByIndex(AppState& st, int indexNewestFirst) {
  const int n = st.missionLogCount;
  if (n <= 0) return false;
  if (indexNewestFirst < 0 || indexNewestFirst >= n) return false;


  MissionLogEntry tmp[MISSION_LOG_CAP];

  for (int i = 0; i < n; i++) {
    int idx = (st.missionLogHead - 1 - i);
    while (idx < 0) idx += MISSION_LOG_CAP;
    idx %= MISSION_LOG_CAP;
    tmp[i] = st.missionLogs[idx];
  }


  st.missionLogCount = 0;
  st.missionLogHead  = 0;

  for (int i = 0; i < n; i++) {
    if (i == indexNewestFirst) continue;
    appendMissionLog(st, tmp[i]); 
  }

  return true;
}

