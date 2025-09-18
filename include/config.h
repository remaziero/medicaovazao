/*
#pragma once
#include <Arduino.h>  // garante uint32_t/uint8_t, etc.

// ======================== CONFIG WIFI/MQTT ========================
#define WIFI_SSID  "Wokwi-GUEST"
#define WIFI_PASS  ""
#define MQTT_HOST  "broker.emqx.io"
#define MQTT_PORT  1883
#define MQTT_TOPIC "AQF"

// ======================== CONSTANTES DE MEDICAO ====================
// YF-B5: F[Hz] = 6.6 * Q[L/min]
static const float    F_PER_LPM       = 6.6f;

static const uint32_t WINDOW_MS       = 250;   // janela de calculo (4x/seg)
static const uint32_t MQTT_PERIOD_MS  = 1000;  // publica 1x/seg (se houver pulsos)
static const uint32_t LCD_PERIOD_MS   = 500;   // atualiza LCD a cada 500 ms

// Janelas de status no LCD (exibição depende do pino 26 estar LOW)
static const uint32_t STATUS_OK_MS    = 30000; // WiFi/MQTT OK por 30s
static const uint32_t STATUS_DNS_MS   = 8000;  // DNS FAIL por 8s

// Largura fixa do pulso LOW nas saídas (monoestável NÃO-rearmável)
static const uint32_t LED_HOLD_MS     = 1000;  // 1 segundo

// ======================== MAPEAMENTO DE PINOS ======================
static const uint8_t PIN_FLOW1        = 14;    // entrada pulso sensor 1
static const uint8_t PIN_FLOW2        = 27;    // entrada pulso sensor 2
static const uint8_t PIN_LED_FLOW1    = 4;     // LED de fluxo 1 (ativo-LOW)
static const uint8_t PIN_LED_FLOW2    = 5;     // LED de fluxo 2 (ativo-LOW)
static const uint8_t PIN_T_WIFI_MQTT  = 26;    // exibir status WiFi/MQTT no LCD quando LOW

// ⚠️ Não defina LED_BUILTIN aqui para evitar conflito com o core do Arduino.

*/
/* //Nova versão tentando corrigir geradores para simulação
#pragma once
#include <Arduino.h>  // garante uint32_t/uint8_t, etc.

// ======================== CONFIG WIFI/MQTT ========================
#define WIFI_SSID  "Wokwi-GUEST"
#define WIFI_PASS  ""
#define MQTT_HOST  "broker.emqx.io"
#define MQTT_PORT  1883
#define MQTT_TOPIC "AQF"

// ======================== CONSTANTES DE MEDICAO ====================
// YF-B5: F[Hz] = 6.6 * Q[L/min]
static const float    F_PER_LPM       = 6.6f;

static const uint32_t WINDOW_MS       = 250;   // janela de calculo (4x/seg)
static const uint32_t MQTT_PERIOD_MS  = 1000;  // publica 1x/seg (se houver pulsos)
static const uint32_t LCD_PERIOD_MS   = 500;   // atualiza LCD a cada 500 ms

// Janelas de status no LCD (exibição depende do pino 26 estar LOW)
static const uint32_t STATUS_OK_MS    = 30000; // WiFi/MQTT OK por 30s
static const uint32_t STATUS_DNS_MS   = 8000;  // DNS FAIL por 8s

// Largura fixa do pulso LOW nas saídas (monoestável NÃO-rearmável)
static const uint32_t LED_HOLD_MS     = 1000;  // 1 segundo

// ======================== MAPEAMENTO DE PINOS (SENSORES) ===========
static const uint8_t PIN_FLOW1        = 14;    // entrada pulso sensor 1
static const uint8_t PIN_FLOW2        = 27;    // entrada pulso sensor 2
static const uint8_t PIN_LED_FLOW1    = 4;     // LED de fluxo 1 (ativo-LOW)
static const uint8_t PIN_LED_FLOW2    = 5;     // LED de fluxo 2 (ativo-LOW)
static const uint8_t PIN_T_WIFI_MQTT  = 26;    // exibir status WiFi/MQTT no LCD quando LOW

// ======================== PINOS DOS GERADORES ======================
// Gerador A
static const int PIN_SIG_OUT_A  = 18; // saída PWM A (LEDC)
static const int PIN_POT_FREQ_A = 34; // pot freq A (ADC1)
static const int PIN_POT_DUTY_A = 35; // pot duty A (ADC1)
// Gerador B
static const int PIN_SIG_OUT_B  = 23; // saída PWM B (LEDC)
static const int PIN_POT_FREQ_B = 32; // pot freq B (ADC1)
static const int PIN_POT_DUTY_B = 33; // pot duty B (ADC1)

// ======================== AJUSTES DOS GERADORES ====================
static const uint16_t GEN_MIN_FREQ_HZ = 1;     // minimo 1 Hz
static const uint16_t GEN_MAX_FREQ_HZ = 1000;  // max 1000 Hz (ajuste se quiser)
static const uint8_t  GEN_MIN_DUTY_PC = 1;     // 1..99% p/ evitar 0/100 cravado
static const uint8_t  GEN_MAX_DUTY_PC = 99;

// LEDC
static const uint8_t  GEN_RES_BITS    = 12;    // resolucao de duty (0..4095)
//static const uint8_t  GEN_CH_A        = 0;     // canal A
//static const uint8_t  GEN_CH_B        = 1;     // canal B
*/
/*
// ======================== AJUSTES DOS GERADORES ====================
static const uint16_t GEN_MIN_FREQ_HZ = 1;      // alvo mínimo
static const uint16_t GEN_MAX_FREQ_HZ = 950;    // clamp p/ evitar topo (~976 Hz teórico)
static const uint8_t  GEN_MIN_DUTY_PC = 1;      // 1..99%
static const uint8_t  GEN_MAX_DUTY_PC = 99;

// LEDC
static const uint8_t  GEN_RES_BITS    = 10;     // <<< 10 bits (0..1023)
*/

#ifndef PROJECT_CONFIG_H
#define PROJECT_CONFIG_H
#include <Arduino.h>  // garante uint*_t, pin APIs etc.

// ======================== CONFIG WIFI/MQTT ========================
#define WIFI_SSID  "Wokwi-GUEST"
#define WIFI_PASS  ""
#define MQTT_HOST  "broker.emqx.io"
#define MQTT_PORT  1883
#define MQTT_TOPIC "AQF"

// ======================== CONSTANTES DE MEDICAO ====================
// YF-B5: F[Hz] = 6.6 * Q[L/min]
static const float    F_PER_LPM       = 6.6f;

static const uint32_t WINDOW_MS       = 250;   // janela de calculo (4x/seg)
static const uint32_t MQTT_PERIOD_MS  = 1000;  // publica 1x/seg (se houver pulsos)
static const uint32_t LCD_PERIOD_MS   = 500;   // atualiza LCD a cada 500 ms

// Janelas de status no LCD (exibição depende do pino 26 estar LOW)
static const uint32_t STATUS_OK_MS    = 30000; // WiFi/MQTT OK por 30s
static const uint32_t STATUS_DNS_MS   = 8000;  // DNS FAIL por 8s

// Largura fixa do pulso LOW nas saídas (monoestável NÃO-rearmável)
static const uint32_t LED_HOLD_MS     = 1000;  // 1 segundo

// ======================== MAPEAMENTO DE PINOS (SENSORES) ===========
static const uint8_t PIN_FLOW1        = 14;    // entrada pulso sensor 1
static const uint8_t PIN_FLOW2        = 27;    // entrada pulso sensor 2
static const uint8_t PIN_LED_FLOW1    = 4;     // LED de fluxo 1 (ativo-LOW)
static const uint8_t PIN_LED_FLOW2    = 5;     // LED de fluxo 2 (ativo-LOW)
static const uint8_t PIN_T_WIFI_MQTT  = 26;    // exibir status WiFi/MQTT no LCD quando LOW

// ======================== PINOS DOS GERADORES ======================
// Gerador A
static const int PIN_SIG_OUT_A  = 18; // saída PWM A (LEDC)
static const int PIN_POT_FREQ_A = 34; // pot freq A (ADC1)
static const int PIN_POT_DUTY_A = 35; // pot duty A (ADC1)
// Gerador B
static const int PIN_SIG_OUT_B  = 23; // saída PWM B (LEDC)
static const int PIN_POT_FREQ_B = 32; // pot freq B (ADC1)
static const int PIN_POT_DUTY_B = 33; // pot duty B (ADC1)

// ======================== AJUSTES DOS GERADORES ====================
// Usaremos LOW_SPEED + clock de 1 MHz (LEDC_USE_REF_TICK) + 10 bits.
// Cobertura ~0,95 Hz .. 976 Hz; clampamos em 950 Hz para sobrar margem.
static const uint16_t GEN_MIN_FREQ_HZ = 1;      // alvo mínimo
static const uint16_t GEN_MAX_FREQ_HZ = 950;    // topo com folga
static const uint8_t  GEN_MIN_DUTY_PC = 1;      // 1..99%
static const uint8_t  GEN_MAX_DUTY_PC = 99;
static const uint8_t  GEN_RES_BITS    = 10;     // 10 bits (0..1023)

// ⚠️ Não defina LED_BUILTIN aqui; o core já define.

#endif // PROJECT_CONFIG_H
