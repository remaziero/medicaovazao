#pragma once
#include <Arduino.h>
#include "config.h"
#include "state.h"

// ISRs
void IRAM_ATTR onTWiFiMQTT();
void IRAM_ATTR onPulse1();
void IRAM_ATTR onPulse2();

// Cálculo da janela de frequência/vazão
void computeWindow(Meas& ch, volatile uint32_t& counter, uint32_t windowMs);
