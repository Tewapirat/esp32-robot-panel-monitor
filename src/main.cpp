#include <Arduino.h>
#include <WiFi.h>

#include "config.h"
#include "app_state.h"
#include "sensor_stepper.h"
#include "web_ui.h"

#include "interface/interface_sensor_input.h"
#include "sensor_input/gpio_sensor_input.h"

#ifdef ENABLE_HIL
#include "sensor_input/sim_sensor_input.h"
static SimSensorInput simInput;
static bool lastUsingSim = false;   // NEW: track source switching
#endif

static GpioSensorInput gpioInput;

static AppState st;
static SensorStepper stepper;
static WebUI web;

void setup() {
  Serial.begin(115200);

  st.currentConfigMode   = MODE_VERTICAL;
  st.currentPanelLength  = PANEL_LENGTH_VERTICAL;

  // init time/state for stepper logic
  unsigned long now = millis();
  st.lastActivityTime = now;
  st.stepStartTime    = now;
  st.stepState        = STEP_IDLE;
  st.currentDirection = DIR_STOP;

  // always init GPIO input (production-like default)
  gpioInput.begin();

#ifdef ENABLE_HIL
  // init sim too, but keep it stopped by default
  simInput.begin();
  simInput.stop();
  lastUsingSim = false;

  // web has / and /sim (in HIL env)
  web.begin(&st, &simInput);
#else
  web.begin(&st);
#endif

  // sync prev states from real GPIO to avoid false falling edges at boot
  {
    SensorReading r0 = gpioInput.read();
    st.prevFrontState = r0.front;
    st.prevBackState  = r0.back;
  }

  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());
  Serial.println("Open: http://192.168.4.1/  (HIL: /sim)");
}

void loop() {
  unsigned long now = millis();

  web.loop();

  SensorReading r{};

#ifdef ENABLE_HIL
  // tick sim first (only produces pulses when running)
  simInput.tick(now);

  bool usingSim = simInput.isRunning();

  if (usingSim) {
    // SIM source
    r = simInput.read();
  } else {
    // GPIO source (production-like)
    gpioInput.tick(now);   // safe even if no-op
    r = gpioInput.read();

    // NEW: if we just switched from SIM -> GPIO, resync state to avoid false edge
    if (lastUsingSim) {
      st.prevFrontState   = r.front;
      st.prevBackState    = r.back;
      st.lastActivityTime = now;
      st.stepStartTime    = now;
      st.stepState        = STEP_IDLE;
      st.currentDirection = DIR_STOP;
    }
  }

  lastUsingSim = usingSim;
#else
  gpioInput.tick(now);
  r = gpioInput.read();
#endif

  stepper.updateWithReadings(st, now, r.front, r.back);
    stepper.updateWithReadings(st, now, r.front, r.back);

  // ===== Mission auto-finish when cleaned reaches total =====
  if (st.missionActive && st.totalPanels > 0 && st.counter >= st.totalPanels) {
    stopMission(st, now);
  }

  delay(5);


  delay(5);
}
