#pragma once
#include <Arduino.h>
#include "config.h"

void genInit();            // configura LEDC, ADC, canais
void taskGen(void* pv);    // task que lê pots e atualiza freq/duty
