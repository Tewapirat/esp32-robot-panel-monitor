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
#endif

static GpioSensorInput gpioInput;

static AppState st;
static SensorStepper stepper;
static WebUI web;

static ISensorInput* input = nullptr;

void setup() {
  Serial.begin(115200);

  st.currentConfigMode = MODE_VERTICAL;
  st.currentPanelLength = PANEL_LENGTH_VERTICAL;
  st.lastActivityTime = millis();

#ifdef ENABLE_HIL
  input = &simInput;
  input->begin();
  web.begin(&st, &simInput);
#else
  input = &gpioInput;
  input->begin();
  web.begin(&st);
#endif

  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());
  Serial.println("Open: http://192.168.4.1/  (HIL: /sim)");
}

void loop() {
  unsigned long now = millis();

  web.loop();

  input->tick(now);                 // sim จะทำงาน, prod no-op
  SensorReading r = input->read();  // อ่าน (จริง/จำลอง)

  stepper.updateWithReadings(st, now, r.front, r.back);

  delay(5);
}
