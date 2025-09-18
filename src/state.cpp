#include "state.h"

LiquidCrystal_I2C lcd(0x27, 16, 2);

WiFiClient    espClient;
PubSubClient  mqtt(espClient);

volatile uint32_t g_pulses1 = 0;
volatile uint32_t g_pulses2 = 0;

volatile uint32_t g_lastPulseMs1 = 0;
volatile uint32_t g_lastPulseMs2 = 0;

volatile uint32_t g_ledFlowLowUntilMs1 = 0;
volatile uint32_t g_ledFlowLowUntilMs2 = 0;

Meas ch1;
Meas ch2;

char     g_lastSSID[33] = {0};
uint32_t g_statusShowUntil = 0;
volatile StatusKind g_statusKind = STATUS_NONE;

volatile bool g_forceStatusByPin = false;
