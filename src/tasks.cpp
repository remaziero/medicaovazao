#include "tasks.h"
#include "network.h"
#include "flow.h"

void taskBlink(void* pv) {
  pinMode(LED_BUILTIN, OUTPUT);
  for (;;) {
    digitalWrite(LED_BUILTIN, HIGH);
    vTaskDelay(pdMS_TO_TICKS(500));
    digitalWrite(LED_BUILTIN, LOW);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void taskMeasure(void* pv) {
  (void)pv;
  TickType_t last = xTaskGetTickCount();
  for (;;) {
    computeWindow(ch1, g_pulses1, WINDOW_MS);
    computeWindow(ch2, g_pulses2, WINDOW_MS);

    uint32_t now = millis();
    // solta as saídas quando expirar a janela de 1s
    if (now >= g_ledFlowLowUntilMs1) digitalWrite(PIN_LED_FLOW1, HIGH);
    if (now >= g_ledFlowLowUntilMs2) digitalWrite(PIN_LED_FLOW2, HIGH);

    vTaskDelayUntil(&last, pdMS_TO_TICKS(WINDOW_MS));
  }
}

void taskMQTT(void* pv) {
  (void)pv;
  uint32_t lastPub = 0;

  for (;;) {
    wifiEnsureConnected();
    mqttEnsureConnected();
    mqtt.loop();

    // Publicar apenas se houver pulsos (condição mantida)
    if (mqtt.connected() && millis() - lastPub >= MQTT_PERIOD_MS) {
      lastPub = millis();

      bool hasActivity = (ch1.freqHz > 0.0f) || (ch2.freqHz > 0.0f);
      if (hasActivity) {
        char payload[160];
        snprintf(payload, sizeof(payload),
                 "{\"ts\":%lu,\"f1\":%.2f,\"q1\":%.2f,\"f2\":%.2f,\"q2\":%.2f}",
                 (unsigned long)(millis()/1000),
                 ch1.freqHz, ch1.qLpm,
                 ch2.freqHz, ch2.qLpm);
        mqtt.publish(MQTT_TOPIC, payload, true);
        Serial.print("[PUB] "); Serial.println(payload);
      }
    }

    vTaskDelay(pdMS_TO_TICKS(100));
  }
}
