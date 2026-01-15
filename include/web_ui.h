#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "app_state.h"

#ifdef ENABLE_HIL
class SimSensorInput;
#endif

class WebUI {
public:
  WebUI();

#ifdef ENABLE_HIL
  void begin(AppState* st, SimSensorInput* sim);
#else
  void begin(AppState* st);
#endif

  void loop();

private:
  void setupRoutes();

  // NEW: one dashboard template, choose to show/hide HIL section
  String renderDashboardHtml(bool showHil);

  void handleRoot();
  void handleApiState();
  void handleSetMode();
  void handleSetEnergy();
  void handleResetConfig();
  void handleSetLayout();
  void handleMissionStart();
  
  // Logs page + API
  void handleLogsPage();
  void handleApiLogs();
  void handleDeleteLog();
  void handleClearLogs();
  String renderLogsHtml();


#ifdef ENABLE_HIL
  void handleSimPage();
  void handleSimStart();
  void handleSimStop();
  void handleSimStep();
#endif

private:
  WebServer server_{80};
  AppState* st_ = nullptr;

#ifdef ENABLE_HIL
  SimSensorInput* sim_ = nullptr;
#endif
};
