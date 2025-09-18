/*
#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "state.h"
#include "network.h"
#include "flow.h"
#include "ui.h"
#include "tasks.h"

void setup() {
  Serial.begin(115200);
  delay(100);

  // I2C + LCD
  Wire.begin();             // SDA=21, SCL=22 (ESP32 padrao)
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcdPrintLines("YF-B5 Flow Meter", "Iniciando...");

  // Sensores e LEDs
  pinMode(PIN_FLOW1, INPUT_PULLUP);
  pinMode(PIN_FLOW2, INPUT_PULLUP);
  pinMode(PIN_LED_FLOW1, OUTPUT); digitalWrite(PIN_LED_FLOW1, HIGH);
  pinMode(PIN_LED_FLOW2, OUTPUT); digitalWrite(PIN_LED_FLOW2, HIGH);

  // T_WiFi_MQTT (pino 26): entrada + interrupcao
  pinMode(PIN_T_WIFI_MQTT, INPUT_PULLUP);
  g_forceStatusByPin = (digitalRead(PIN_T_WIFI_MQTT) == LOW);
  attachInterrupt(digitalPinToInterrupt(PIN_T_WIFI_MQTT), onTWiFiMQTT, CHANGE);

  // Interrupcoes dos sensores (borda de descida)
  attachInterrupt(digitalPinToInterrupt(PIN_FLOW1), onPulse1, FALLING);
  attachInterrupt(digitalPinToInterrupt(PIN_FLOW2), onPulse2, FALLING);

  // WiFi/MQTT base
  WiFi.mode(WIFI_STA);
  wifiEnsureConnected();
  mqtt.setServer(MQTT_HOST, MQTT_PORT); // sera sobrescrito com IP quando resolver

  // Tarefas FreeRTOS
  xTaskCreatePinnedToCore(taskBlink,   "Blink",   2048, nullptr, 1, nullptr, 1);
  xTaskCreatePinnedToCore(taskMeasure, "Measure", 3072, nullptr, 2, nullptr, 1);
  xTaskCreatePinnedToCore(taskLCD,     "LCD",     3072, nullptr, 1, nullptr, 1);
  xTaskCreatePinnedToCore(taskMQTT,    "MQTT",    4096, nullptr, 2, nullptr, 0);
}

void loop() {
  // FreeRTOS gerencia as tasks
}
*/

#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "state.h"
#include "network.h"
#include "flow.h"
#include "ui.h"
#include "tasks.h"
#include "gen.h"            // <<< NOVO

void setup() {
  Serial.begin(115200);
  delay(100);

  // I2C + LCD
  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcdPrintLines("YF-B5 Flow Meter", "Iniciando...");

  // Sensores e LEDs
  pinMode(PIN_FLOW1, INPUT_PULLUP);
  pinMode(PIN_FLOW2, INPUT_PULLUP);
  pinMode(PIN_LED_FLOW1, OUTPUT); digitalWrite(PIN_LED_FLOW1, HIGH);
  pinMode(PIN_LED_FLOW2, OUTPUT); digitalWrite(PIN_LED_FLOW2, HIGH);

  // Pino 26: status no LCD quando LOW
  pinMode(PIN_T_WIFI_MQTT, INPUT_PULLUP);
  g_forceStatusByPin = (digitalRead(PIN_T_WIFI_MQTT) == LOW);
  attachInterrupt(digitalPinToInterrupt(PIN_T_WIFI_MQTT), onTWiFiMQTT, CHANGE);

  // Interrupções dos sensores (borda de descida)
  attachInterrupt(digitalPinToInterrupt(PIN_FLOW1), onPulse1, FALLING);
  attachInterrupt(digitalPinToInterrupt(PIN_FLOW2), onPulse2, FALLING);

  // WiFi/MQTT base
  WiFi.mode(WIFI_STA);
  wifiEnsureConnected();
  mqtt.setServer(MQTT_HOST, MQTT_PORT);

  // <<< NOVO: Inicializa os GERADORES PWM >>>
  genInit();

  // Tarefas FreeRTOS
  xTaskCreatePinnedToCore(taskBlink,   "Blink",   2048, nullptr, 1, nullptr, 1);
  xTaskCreatePinnedToCore(taskMeasure, "Measure", 3072, nullptr, 2, nullptr, 1);
  xTaskCreatePinnedToCore(taskLCD,     "LCD",     3072, nullptr, 1, nullptr, 1);
  xTaskCreatePinnedToCore(taskMQTT,    "MQTT",    4096, nullptr, 2, nullptr, 0);

  // <<< NOVO: Task dos geradores >>>
  xTaskCreatePinnedToCore(taskGen,     "Gen",     3072, nullptr, 1, nullptr, 0);
}

void loop() {
  // FreeRTOS gerencia as tasks
}
