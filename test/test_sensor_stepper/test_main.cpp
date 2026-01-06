#include <Arduino.h>
#include <unity.h>

#include "app_state.h"
#include "sensor_stepper.h"
#include "config.h"

static AppState st;
static SensorStepper stepper;

void setUp(void) {
  st = AppState{};
  st.currentConfigMode = MODE_VERTICAL;
  st.currentPanelLength = PANEL_LENGTH_VERTICAL;
  st.totalPanels = 0;

  st.prevFrontState = HIGH;
  st.prevBackState  = HIGH;
}

void tearDown(void) {}

void test_forward_step_increments_counter(void) {
  unsigned long t = 0;

  stepper.updateWithReadings(st, t, HIGH, HIGH);
  TEST_ASSERT_EQUAL(STEP_IDLE, st.stepState);
  TEST_ASSERT_EQUAL(0, st.counter);

  // front FALL => WAIT_BACK
  t += 10;
  stepper.updateWithReadings(st, t, LOW, HIGH);
  TEST_ASSERT_EQUAL(STEP_WAIT_BACK, st.stepState);
  TEST_ASSERT_EQUAL(DIR_FORWARD, st.currentDirection);

  // back FALL => counter++
  t += 10;
  stepper.updateWithReadings(st, t, LOW, LOW);
  TEST_ASSERT_EQUAL(STEP_IDLE, st.stepState);
  TEST_ASSERT_EQUAL(1, st.counter);
}

void test_backward_step_decrements_counter(void) {
  st.counter = 2;
  unsigned long t = 0;

  // back FALL => WAIT_FRONT
  t += 10;
  stepper.updateWithReadings(st, t, HIGH, LOW);
  TEST_ASSERT_EQUAL(STEP_WAIT_FRONT, st.stepState);
  TEST_ASSERT_EQUAL(DIR_BACKWARD, st.currentDirection);

  // front FALL => counter--
  t += 10;
  stepper.updateWithReadings(st, t, LOW, LOW);
  TEST_ASSERT_EQUAL(STEP_IDLE, st.stepState);
  TEST_ASSERT_EQUAL(1, st.counter);
}

void test_timeout_resets_to_idle_and_stop(void) {
  unsigned long t = 0;

  // front FALL => WAIT_BACK
  t += 10;
  stepper.updateWithReadings(st, t, LOW, HIGH);
  TEST_ASSERT_EQUAL(STEP_WAIT_BACK, st.stepState);

  // ไม่มี back FALL และเวลาผ่าน timeout
  t += (STEP_TIMEOUT_MS + 1);
  stepper.updateWithReadings(st, t, LOW, HIGH);

  TEST_ASSERT_EQUAL(STEP_IDLE, st.stepState);
  TEST_ASSERT_EQUAL(DIR_STOP, st.currentDirection);
}

void test_clamp_counter_with_totalPanels(void) {
  st.totalPanels = 2;
  st.counter = 2;
  unsigned long t = 0;

  // front FALL => WAIT_BACK
  t += 10;
  stepper.updateWithReadings(st, t, LOW, HIGH);

  // back FALL => พยายาม +1 แต่ clamp ไว้ที่ 2
  t += 10;
  stepper.updateWithReadings(st, t, LOW, LOW);

  TEST_ASSERT_EQUAL(2, st.counter);
}

void setup() {
  delay(200);
  UNITY_BEGIN();
  RUN_TEST(test_forward_step_increments_counter);
  RUN_TEST(test_backward_step_decrements_counter);
  RUN_TEST(test_timeout_resets_to_idle_and_stop);
  RUN_TEST(test_clamp_counter_with_totalPanels);
  UNITY_END();
}

void loop() {}
