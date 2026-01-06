#pragma once
#include <Arduino.h>
#include "app_state.h"

struct HilSimConfig {
  Direction dir = DIR_FORWARD;
  int steps = 1;
  uint32_t intervalMs = 800;
};

class HilSim {
public:
  void disable() {
    enabled = false;
    running = false;
    front = HIGH;
    back  = HIGH;
    phase = 0;
    remaining = 0;
  }

  void arm(const HilSimConfig& cfg) {
    enabled = true;
    running = false;
    config = cfg;
    remaining = cfg.steps;
    front = HIGH;
    back  = HIGH;
    phase = 0;
  }

  void start() {
    if (!enabled) return;
    running = true;
    nextAt = millis();
  }

  void stop() {
    running = false;
    front = HIGH;
    back  = HIGH;
    phase = 0;
  }

  void stepOnce(Direction dir, uint32_t intervalMs) {
    HilSimConfig cfg;
    cfg.dir = dir;
    cfg.steps = 1;
    cfg.intervalMs = intervalMs;
    arm(cfg);
    start();
  }

  void tick(uint32_t now) {
    if (!enabled || !running) return;
    if (remaining <= 0) { stop(); return; }
    if (now < nextAt) return;

    // ทำ HIGH->LOW->HIGH เป็น 2 edge ต่อ 1 step:
    // FWD: Front fall -> release -> Back fall -> release
    // BWD: Back fall -> release -> Front fall -> release
    switch (phase) {
      case 0: setFall1();  phase = 1; nextAt = now + config.intervalMs/4; break;
      case 1: release1();  phase = 2; nextAt = now + config.intervalMs/4; break;
      case 2: setFall2();  phase = 3; nextAt = now + config.intervalMs/4; break;
      case 3: release2();  phase = 0; remaining--; nextAt = now + config.intervalMs/4; break;
    }
  }

  bool isEnabled() const { return enabled; }
  int  readFront() const { return front; }
  int  readBack()  const { return back;  }

private:
  void setFall1()   { (config.dir == DIR_FORWARD) ? front = LOW  : back  = LOW;  }
  void release1()   { (config.dir == DIR_FORWARD) ? front = HIGH : back  = HIGH; }
  void setFall2()   { (config.dir == DIR_FORWARD) ? back  = LOW  : front = LOW;  }
  void release2()   { (config.dir == DIR_FORWARD) ? back  = HIGH : front = HIGH; }

private:
  bool enabled = false;
  bool running = false;
  HilSimConfig config;

  int front = HIGH;
  int back  = HIGH;

  int phase = 0;
  int remaining = 0;
  uint32_t nextAt = 0;
};
