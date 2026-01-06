#include "sensor_stepper.h"

void SensorStepper::applyIdleTimeout(AppState& st, unsigned long now) {
  if (st.stepState == STEP_IDLE && (now - st.lastActivityTime > STEP_TIMEOUT_MS)) {
    st.currentDirection = DIR_STOP;
  }
}

void SensorStepper::updateWithReadings(AppState& st, unsigned long now, int f, int b) {
  const bool fFall = (st.prevFrontState == HIGH && f == LOW);
  const bool bFall = (st.prevBackState  == HIGH && b == LOW);

  if (fFall || bFall) st.lastActivityTime = now;

  switch (st.stepState) {
    case STEP_IDLE:
      if (fFall) {
        st.stepState = STEP_WAIT_BACK;
        st.currentDirection = DIR_FORWARD;
        st.stepStartTime = now;
      } else if (bFall) {
        st.stepState = STEP_WAIT_FRONT;
        st.currentDirection = DIR_BACKWARD;
        st.stepStartTime = now;
      }
      break;

    case STEP_WAIT_BACK:
      if (bFall) {
        st.counter = clampCounter(st.counter + 1, st.totalPanels);
        st.stepState = STEP_IDLE;
        st.currentDirection = DIR_STOP;     // NEW: stop immediately when step completes
        st.lastActivityTime = now;          // NEW: sync activity timestamp
      } else if (now - st.stepStartTime > STEP_TIMEOUT_MS) {
        st.currentDirection = DIR_STOP;
        st.stepState = STEP_IDLE;
        st.lastActivityTime = now;          // NEW: sync
      }
      break;

    case STEP_WAIT_FRONT:
      if (fFall) {
        st.counter = clampCounter(st.counter - 1, st.totalPanels);
        st.stepState = STEP_IDLE;
        st.currentDirection = DIR_STOP;     // NEW
        st.lastActivityTime = now;          // NEW
      } else if (now - st.stepStartTime > STEP_TIMEOUT_MS) {
        st.currentDirection = DIR_STOP;
        st.stepState = STEP_IDLE;
        st.lastActivityTime = now;          // NEW
      }
      break;
  }

  applyIdleTimeout(st, now);

  st.prevFrontState = f;
  st.prevBackState  = b;
}
