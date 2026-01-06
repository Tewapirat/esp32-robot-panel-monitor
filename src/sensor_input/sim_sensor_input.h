#pragma once
#include "interface/interface_sensor_input.h"

class SimSensorInput : public ISensorInput {
public:
  void begin() override {
    front_ = HIGH;
    back_  = HIGH;

    running_   = false;
    stepsLeft_ = 0;

    phase_  = 0;
    nextAt_ = 0;
  }

  SensorReading read() override {
    SensorReading r{};
    r.front = front_;
    r.back  = back_;
    return r;
  }

  bool isRunning() const { return running_; }


  void startForward(int steps, unsigned long intervalMs)  { start(true,  steps, intervalMs); }
  void startBackward(int steps, unsigned long intervalMs) { start(false, steps, intervalMs); }

  void stop() {
    running_ = false;
    front_ = HIGH;
    back_  = HIGH;

    stepsLeft_ = 0;
    phase_     = 0;
    nextAt_    = 0;
  }

  void stepOnceForward()  { startForward(1, 200); }
  void stepOnceBackward() { startBackward(1, 200); }

  void tick(unsigned long now) override {
    if (!running_) return;
    if (nextAt_ != 0 && now < nextAt_) return;

    // Pulse pattern เพื่อให้เกิด FALL จริง:
    // phase0: FALL ตัวนำ (fwd=front, bwd=back)
    // phase1: release HIGH
    // phase2: FALL ตัวตาม (fwd=back,  bwd=front)
    // phase3: release HIGH, consume 1 step, wait interval
    switch (phase_) {
      case 0:
        if (dirForward_) { front_ = LOW;  back_ = HIGH; }
        else             { back_  = LOW;  front_ = HIGH; }
        phase_ = 1;
        nextAt_ = now + pulseGapMs_;
        break;

      case 1:
        front_ = HIGH;
        back_  = HIGH;
        phase_ = 2;
        nextAt_ = now + pulseGapMs_;
        break;

      case 2:
        if (dirForward_) { back_  = LOW;  front_ = HIGH; }
        else             { front_ = LOW;  back_  = HIGH; }
        phase_ = 3;
        nextAt_ = now + pulseGapMs_;
        break;

      case 3:
        front_ = HIGH;
        back_  = HIGH;

        stepsLeft_--;
        if (stepsLeft_ <= 0) { stop(); return; }

        phase_ = 0;
        nextAt_ = now + intervalMs_;
        break;
    }
  }

private:
  void start(bool forward, int steps, unsigned long intervalMs) {
    if (steps < 1) steps = 1;

    dirForward_ = forward;
    stepsLeft_  = steps;

    intervalMs_ = (intervalMs < 50) ? 50 : intervalMs;

    running_ = true;

    front_ = HIGH;
    back_  = HIGH;

    phase_  = 0;
    nextAt_ = 0;
  }

  int front_ = HIGH;
  int back_  = HIGH;

  bool running_    = false;
  bool dirForward_ = true;
  int  stepsLeft_  = 0;

  unsigned long intervalMs_ = 800;
  unsigned long nextAt_     = 0;

  const unsigned long pulseGapMs_ = 30;
  int phase_ = 0;
};
