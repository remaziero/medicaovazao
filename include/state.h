#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

enum StatusKind { STATUS_NONE=0, STATUS_INFO, STATUS_DNS_FAIL };

struct Meas {
  uint32_t prevCount = 0;
  float freqHz = 0.0f;
  float qLpm   = 0.0f;
};

extern LiquidCrystal_I2C lcd;

extern WiFiClient    espClient;
extern PubSubClient  mqtt;

extern volatile uint32_t g_pulses1;
extern volatile uint32_t g_pulses2;

extern volatile uint32_t g_lastPulseMs1;
extern volatile uint32_t g_lastPulseMs2;

extern volatile uint32_t g_ledFlowLowUntilMs1;
extern volatile uint32_t g_ledFlowLowUntilMs2;

extern Meas ch1;
extern Meas ch2;

extern char     g_lastSSID[33];
extern uint32_t g_statusShowUntil;
extern volatile StatusKind g_statusKind;

// Pino 26 (T_WiFi_MQTT) controla sobreposição de telas
extern volatile bool g_forceStatusByPin;
