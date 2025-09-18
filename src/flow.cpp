#include "flow.h"

void IRAM_ATTR onTWiFiMQTT() {
  g_forceStatusByPin = (digitalRead(PIN_T_WIFI_MQTT) == LOW);
}

void IRAM_ATTR onPulse1() {
  g_pulses1++;
  uint32_t now = millis();
  g_lastPulseMs1 = now;

  // monoestável NÃO-rearmável de 1s
  if (now >= g_ledFlowLowUntilMs1) {
    g_ledFlowLowUntilMs1 = now + LED_HOLD_MS;
    digitalWrite(PIN_LED_FLOW1, LOW);
  }
}

void IRAM_ATTR onPulse2() {
  g_pulses2++;
  uint32_t now = millis();
  g_lastPulseMs2 = now;

  if (now >= g_ledFlowLowUntilMs2) {
    g_ledFlowLowUntilMs2 = now + LED_HOLD_MS;
    digitalWrite(PIN_LED_FLOW2, LOW);
  }
}

void computeWindow(Meas& ch, volatile uint32_t& counter, uint32_t windowMs) {
  noInterrupts();
  uint32_t total = counter;
  interrupts();

  uint32_t delta = total - ch.prevCount;
  ch.prevCount = total;

  float windowSec = windowMs / 1000.0f;
  ch.freqHz = delta / windowSec;
  ch.qLpm   = ch.freqHz / F_PER_LPM;
}
