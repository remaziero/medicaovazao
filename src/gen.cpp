/*
#include "gen.h"

// Conversões utilitárias
static inline uint16_t adcToFreq(int adc) {
  adc = constrain(adc, 0, 4095);
  // map() trabalha com long, por isso usamos double p/ ficar suave
  double f = GEN_MIN_FREQ_HZ + (GEN_MAX_FREQ_HZ - GEN_MIN_FREQ_HZ) * (adc / 4095.0);
  if (f < GEN_MIN_FREQ_HZ) f = GEN_MIN_FREQ_HZ;
  return (uint16_t)(f + 0.5);
}

static inline uint16_t dutyPctToCounts(uint8_t pct) {
  pct = constrain(pct, GEN_MIN_DUTY_PC, GEN_MAX_DUTY_PC);
  const uint32_t maxCount = (1UL << GEN_RES_BITS) - 1; // ex: 4095 p/ 12 bits
  return (uint16_t)((pct / 100.0) * maxCount + 0.5);
}

static inline uint8_t adcToDutyPct(int adc) {
  adc = constrain(adc, 0, 4095);
  double p = GEN_MIN_DUTY_PC + (GEN_MAX_DUTY_PC - GEN_MIN_DUTY_PC) * (adc / 4095.0);
  return (uint8_t)(p + 0.5);
}

void genInit() {
  // ADC em pinos ADC1 (32..39) — ok com WiFi
  analogReadResolution(12);            // 0..4095
  analogSetAttenuation(ADC_11db);      // faixa ~0..3.3V

  // LEDC canais independentes p/ cada gerador
  ledcSetup(GEN_CH_A, GEN_MIN_FREQ_HZ, GEN_RES_BITS);
  ledcAttachPin(PIN_SIG_OUT_A, GEN_CH_A);
  ledcWrite(GEN_CH_A, dutyPctToCounts((GEN_MIN_DUTY_PC + GEN_MAX_DUTY_PC)/2)); // duty inicial 50% aprox.

  ledcSetup(GEN_CH_B, GEN_MIN_FREQ_HZ, GEN_RES_BITS);
  ledcAttachPin(PIN_SIG_OUT_B, GEN_CH_B);
  ledcWrite(GEN_CH_B, dutyPctToCounts((GEN_MIN_DUTY_PC + GEN_MAX_DUTY_PC)/2));
}

void taskGen(void* pv) {
  (void)pv;
  // amostra a cada ~50 ms p/ evitar jitter visual
  const TickType_t period = pdMS_TO_TICKS(50);

  // valores anteriores (debounce leve p/ nao escrever desnecessariamente)
  uint16_t prevFreqA = 0, prevFreqB = 0;
  uint8_t  prevDutyA = 0, prevDutyB = 0;

  for (;;) {
    int aFreqAdc = analogRead(PIN_POT_FREQ_A);
    int aDutyAdc = analogRead(PIN_POT_DUTY_A);
    int bFreqAdc = analogRead(PIN_POT_FREQ_B);
    int bDutyAdc = analogRead(PIN_POT_DUTY_B);

    uint16_t freqA = adcToFreq(aFreqAdc);
    uint16_t freqB = adcToFreq(bFreqAdc);
    uint8_t  dutyPA = adcToDutyPct(aDutyAdc);
    uint8_t  dutyPB = adcToDutyPct(bDutyAdc);

    if (freqA != prevFreqA) {
      // altera somente a frequencia do canal A
      ledcChangeFrequency(GEN_CH_A, freqA, GEN_RES_BITS);
      prevFreqA = freqA;
    }
    if (freqB != prevFreqB) {
      ledcChangeFrequency(GEN_CH_B, freqB, GEN_RES_BITS);
      prevFreqB = freqB;
    }

    if (dutyPA != prevDutyA) {
      ledcWrite(GEN_CH_A, dutyPctToCounts(dutyPA));
      prevDutyA = dutyPA;
    }
    if (dutyPB != prevDutyB) {
      ledcWrite(GEN_CH_B, dutyPctToCounts(dutyPB));
      prevDutyB = dutyPB;
    }

    vTaskDelay(period);
  }
}
*/
/*//versão que eliminou interferencia entre canais, mas não funcionou a contento
#include "gen.h"
#include "driver/ledc.h"   // API ESP-IDF para isolar timers

// Conversões utilitárias
static inline uint16_t adcToFreq(int adc) {
  adc = constrain(adc, 0, 4095);
  double f = GEN_MIN_FREQ_HZ + (GEN_MAX_FREQ_HZ - GEN_MIN_FREQ_HZ) * (adc / 4095.0);
  if (f < GEN_MIN_FREQ_HZ) f = GEN_MIN_FREQ_HZ;
  return (uint16_t)(f + 0.5);
}

static inline uint8_t adcToDutyPct(int adc) {
  adc = constrain(adc, 0, 4095);
  double p = GEN_MIN_DUTY_PC + (GEN_MAX_DUTY_PC - GEN_MIN_DUTY_PC) * (adc / 4095.0);
  return (uint8_t)(p + 0.5);
}

static inline uint32_t dutyPctToCounts(uint8_t pct, uint8_t resBits) {
  pct = constrain(pct, GEN_MIN_DUTY_PC, GEN_MAX_DUTY_PC);
  const uint32_t maxCount = (1UL << resBits) - 1; // ex: 4095 p/ 12 bits
  return (uint32_t)((pct / 100.0) * maxCount + 0.5);
}

void genInit() {
  // ADC em pinos ADC1 (32..39) — não conflita com WiFi
  analogReadResolution(12);       // 0..4095
  analogSetAttenuation(ADC_11db); // ~0..3.3V

  // ---------------- TIMER A (independente) ----------------
  ledc_timer_config_t timer_a = {
    .speed_mode       = LEDC_HIGH_SPEED_MODE,
    .duty_resolution  = (ledc_timer_bit_t)GEN_RES_BITS,
    .timer_num        = LEDC_TIMER_0,
    .freq_hz          = GEN_MIN_FREQ_HZ,
    .clk_cfg          = LEDC_AUTO_CLK
  };
  ledc_timer_config(&timer_a);

  // Canal A
  ledc_channel_config_t ch_a = {
    .gpio_num       = PIN_SIG_OUT_A,
    .speed_mode     = LEDC_HIGH_SPEED_MODE,
    .channel        = LEDC_CHANNEL_0,
    .intr_type      = LEDC_INTR_DISABLE,
    .timer_sel      = LEDC_TIMER_0,
    .duty           = dutyPctToCounts((GEN_MIN_DUTY_PC + GEN_MAX_DUTY_PC)/2, GEN_RES_BITS),
    .hpoint         = 0
  };
  ledc_channel_config(&ch_a);

  // ---------------- TIMER B (independente) ----------------
  ledc_timer_config_t timer_b = {
    .speed_mode       = LEDC_HIGH_SPEED_MODE,
    .duty_resolution  = (ledc_timer_bit_t)GEN_RES_BITS,
    .timer_num        = LEDC_TIMER_1,
    .freq_hz          = GEN_MIN_FREQ_HZ,
    .clk_cfg          = LEDC_AUTO_CLK
  };
  ledc_timer_config(&timer_b);

  // Canal B
  ledc_channel_config_t ch_b = {
    .gpio_num       = PIN_SIG_OUT_B,
    .speed_mode     = LEDC_HIGH_SPEED_MODE,
    .channel        = LEDC_CHANNEL_1,
    .intr_type      = LEDC_INTR_DISABLE,
    .timer_sel      = LEDC_TIMER_1,
    .duty           = dutyPctToCounts((GEN_MIN_DUTY_PC + GEN_MAX_DUTY_PC)/2, GEN_RES_BITS),
    .hpoint         = 0
  };
  ledc_channel_config(&ch_b);
}

void taskGen(void* pv) {
  (void)pv;
  const TickType_t period = pdMS_TO_TICKS(50);

  uint16_t prevFreqA = 0, prevFreqB = 0;
  uint8_t  prevDutyA = 0, prevDutyB = 0;

  for (;;) {
    // Leitura dos potenciômetros
    int aFreqAdc = analogRead(PIN_POT_FREQ_A);
    int aDutyAdc = analogRead(PIN_POT_DUTY_A);
    int bFreqAdc = analogRead(PIN_POT_FREQ_B);
    int bDutyAdc = analogRead(PIN_POT_DUTY_B);

    uint16_t freqA = adcToFreq(aFreqAdc);
    uint16_t freqB = adcToFreq(bFreqAdc);
    uint8_t  dutyPA = adcToDutyPct(aDutyAdc);
    uint8_t  dutyPB = adcToDutyPct(bDutyAdc);

    // ---- Atualiza frequência A no TIMER_0 (não afeta B) ----
    if (freqA != prevFreqA) {
      ledc_set_freq(LEDC_HIGH_SPEED_MODE, LEDC_TIMER_0, freqA);
      prevFreqA = freqA;
    }
    // ---- Atualiza frequência B no TIMER_1 (não afeta A) ----
    if (freqB != prevFreqB) {
      ledc_set_freq(LEDC_HIGH_SPEED_MODE, LEDC_TIMER_1, freqB);
      prevFreqB = freqB;
    }

    // ---- Atualiza duty A no CHANNEL_0 ----
    if (dutyPA != prevDutyA) {
      uint32_t dutyA = dutyPctToCounts(dutyPA, GEN_RES_BITS);
      ledc_set_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0, dutyA);
      ledc_update_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0);
      prevDutyA = dutyPA;
    }

    // ---- Atualiza duty B no CHANNEL_1 ----
    if (dutyPB != prevDutyB) {
      uint32_t dutyB = dutyPctToCounts(dutyPB, GEN_RES_BITS);
      ledc_set_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_1, dutyB);
      ledc_update_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_1);
      prevDutyB = dutyPB;
    }

    vTaskDelay(period);
  }
}
*/
/* //Nova tentativa de corrigir a atuação dos geradores para simulação
#include "gen.h"
#include "driver/ledc.h"   // API do ESP-IDF (controle fino do LEDC)

// ---------------------- Utilitários de conversão ----------------------
static inline uint16_t adcToFreq(int adc) {
  adc = constrain(adc, 0, 4095);
  double f = GEN_MIN_FREQ_HZ + (GEN_MAX_FREQ_HZ - GEN_MIN_FREQ_HZ) * (adc / 4095.0);
  if (f < GEN_MIN_FREQ_HZ) f = GEN_MIN_FREQ_HZ;
  return (uint16_t)(f + 0.5);
}

static inline uint8_t adcToDutyPct(int adc) {
  adc = constrain(adc, 0, 4095);
  double p = GEN_MIN_DUTY_PC + (GEN_MAX_DUTY_PC - GEN_MIN_DUTY_PC) * (adc / 4095.0);
  return (uint8_t)(p + 0.5);
}

static inline uint32_t dutyPctToCounts(uint8_t pct, uint8_t resBits) {
  pct = constrain(pct, GEN_MIN_DUTY_PC, GEN_MAX_DUTY_PC);
  const uint32_t maxCount = (1UL << resBits) - 1; // ex: 4095 em 12 bits
  return (uint32_t)((pct / 100.0) * maxCount + 0.5);
}

// Para isolar totalmente:
//  - Gerador A: HIGH_SPEED + TIMER_0 + CHANNEL_0 (pino 18)
//  - Gerador B:  LOW_SPEED + TIMER_0 + CHANNEL_0 (pino 23)
static constexpr ledc_mode_t  MODE_A  = LEDC_HIGH_SPEED_MODE;
static constexpr ledc_timer_t TIMER_A = LEDC_TIMER_0;
static constexpr ledc_channel_t CH_A  = LEDC_CHANNEL_0;

static constexpr ledc_mode_t  MODE_B  = LEDC_LOW_SPEED_MODE;
static constexpr ledc_timer_t TIMER_B = LEDC_TIMER_0;
static constexpr ledc_channel_t CH_B  = LEDC_CHANNEL_0;

void genInit() {
  // ADC1 (pinos 32..39) — não conflita com WiFi
  analogReadResolution(12);       // 0..4095
  analogSetAttenuation(ADC_11db); // ~0..3.3V

  // ---------------- TIMER A (independente) ----------------
  ledc_timer_config_t timer_a = {
    .speed_mode      = MODE_A,
    .duty_resolution = (ledc_timer_bit_t)GEN_RES_BITS,
    .timer_num       = TIMER_A,
    .freq_hz         = GEN_MIN_FREQ_HZ,
    .clk_cfg         = LEDC_AUTO_CLK
  };
  ledc_timer_config(&timer_a);

  // Canal A
  ledc_channel_config_t ch_a = {
    .gpio_num   = PIN_SIG_OUT_A,
    .speed_mode = MODE_A,
    .channel    = CH_A,
    .intr_type  = LEDC_INTR_DISABLE,
    .timer_sel  = TIMER_A,
    .duty       = dutyPctToCounts((GEN_MIN_DUTY_PC + GEN_MAX_DUTY_PC)/2, GEN_RES_BITS),
    .hpoint     = 0
  };
  ledc_channel_config(&ch_a);

  // ---------------- TIMER B (independente) ----------------
  ledc_timer_config_t timer_b = {
    .speed_mode      = MODE_B,
    .duty_resolution = (ledc_timer_bit_t)GEN_RES_BITS,
    .timer_num       = TIMER_B,
    .freq_hz         = GEN_MIN_FREQ_HZ,
    .clk_cfg         = LEDC_AUTO_CLK
  };
  ledc_timer_config(&timer_b);

  // Canal B
  ledc_channel_config_t ch_b = {
    .gpio_num   = PIN_SIG_OUT_B,
    .speed_mode = MODE_B,
    .channel    = CH_B,
    .intr_type  = LEDC_INTR_DISABLE,
    .timer_sel  = TIMER_B,
    .duty       = dutyPctToCounts((GEN_MIN_DUTY_PC + GEN_MAX_DUTY_PC)/2, GEN_RES_BITS),
    .hpoint     = 0
  };
  ledc_channel_config(&ch_b);
}

void taskGen(void* pv) {
  (void)pv;
  const TickType_t period = pdMS_TO_TICKS(50);

  // valores anteriores p/ evitar reconfiguração desnecessária/jitter
  uint16_t prevFreqA = 0, prevFreqB = 0;
  uint8_t  prevDutyA = 0, prevDutyB = 0;

  // duty em contagens (guardamos para reaplicar após mudar a freq)
  uint32_t dutyCountsA = dutyPctToCounts((GEN_MIN_DUTY_PC + GEN_MAX_DUTY_PC)/2, GEN_RES_BITS);
  uint32_t dutyCountsB = dutyPctToCounts((GEN_MIN_DUTY_PC + GEN_MAX_DUTY_PC)/2, GEN_RES_BITS);

  for (;;) {
    // -------- Leitura dos potenciômetros --------
    int aFreqAdc = analogRead(PIN_POT_FREQ_A);
    int aDutyAdc = analogRead(PIN_POT_DUTY_A);
    int bFreqAdc = analogRead(PIN_POT_FREQ_B);
    int bDutyAdc = analogRead(PIN_POT_DUTY_B);

    uint16_t freqA = adcToFreq(aFreqAdc);
    uint16_t freqB = adcToFreq(bFreqAdc);
    uint8_t  dutyPA = adcToDutyPct(aDutyAdc);
    uint8_t  dutyPB = adcToDutyPct(bDutyAdc);

    // Pequena histerese opcional (evita "piscadas" por ruído do ADC)
    // if (abs((int)freqA - (int)prevFreqA) < 1) freqA = prevFreqA;
    // if (abs((int)freqB - (int)prevFreqB) < 1) freqB = prevFreqB;

    // -------- Atualiza FREQUÊNCIA A (timer independente) --------
    if (freqA != prevFreqA) {
      ledc_set_freq(MODE_A, TIMER_A, freqA);
      // Reaplica o duty após mudar a frequência (evita glitch/deriva)
      ledc_set_duty(MODE_A, CH_A, dutyCountsA);
      ledc_update_duty(MODE_A, CH_A);
      prevFreqA = freqA;
    }

    // -------- Atualiza FREQUÊNCIA B (timer independente) --------
    if (freqB != prevFreqB) {
      ledc_set_freq(MODE_B, TIMER_B, freqB);
      ledc_set_duty(MODE_B, CH_B, dutyCountsB);
      ledc_update_duty(MODE_B, CH_B);
      prevFreqB = freqB;
    }

    // -------- Atualiza DUTY A --------
    if (dutyPA != prevDutyA) {
      dutyCountsA = dutyPctToCounts(dutyPA, GEN_RES_BITS);
      ledc_set_duty(MODE_A, CH_A, dutyCountsA);
      ledc_update_duty(MODE_A, CH_A);
      prevDutyA = dutyPA;
    }

    // -------- Atualiza DUTY B --------
    if (dutyPB != prevDutyB) {
      dutyCountsB = dutyPctToCounts(dutyPB, GEN_RES_BITS);
      ledc_set_duty(MODE_B, CH_B, dutyCountsB);
      ledc_update_duty(MODE_B, CH_B);
      prevDutyB = dutyPB;
    }

    vTaskDelay(period);
  }
}
*/
/*
#include "gen.h"
#include "driver/ledc.h"   // API do ESP-IDF

// ---------- Utilitários ----------
static inline uint16_t adcToFreq(int adc) {
  adc = constrain(adc, 0, 4095);
  double f = GEN_MIN_FREQ_HZ + (GEN_MAX_FREQ_HZ - GEN_MIN_FREQ_HZ) * (adc / 4095.0);
  if (f < GEN_MIN_FREQ_HZ) f = GEN_MIN_FREQ_HZ;
  if (f > GEN_MAX_FREQ_HZ) f = GEN_MAX_FREQ_HZ;
  return (uint16_t)(f + 0.5);
}

static inline uint8_t adcToDutyPct(int adc) {
  adc = constrain(adc, 0, 4095);
  double p = GEN_MIN_DUTY_PC + (GEN_MAX_DUTY_PC - GEN_MIN_DUTY_PC) * (adc / 4095.0);
  if (p < GEN_MIN_DUTY_PC) p = GEN_MIN_DUTY_PC;
  if (p > GEN_MAX_DUTY_PC) p = GEN_MAX_DUTY_PC;
  return (uint8_t)(p + 0.5);
}

static inline uint32_t dutyPctToCounts(uint8_t pct, uint8_t resBits) {
  pct = constrain(pct, GEN_MIN_DUTY_PC, GEN_MAX_DUTY_PC);
  const uint32_t maxCount = (1UL << resBits) - 1;
  return (uint32_t)((pct / 100.0) * maxCount + 0.5);
}

// Timers/canais — ambos em LOW_SPEED, timers separados para isolar:
static constexpr ledc_mode_t  MODE      = LEDC_LOW_SPEED_MODE; // <<< todos em low-speed
static constexpr ledc_timer_t TIMER_A   = LEDC_TIMER_0;
static constexpr ledc_timer_t TIMER_B   = LEDC_TIMER_1;
static constexpr ledc_channel_t CH_A    = LEDC_CHANNEL_0;
static constexpr ledc_channel_t CH_B    = LEDC_CHANNEL_1;

void genInit() {
  // ADC1 (32..39): ok com WiFi
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  // ---- Timer A: 1 MHz ref tick + 10 bits ----
  ledc_timer_config_t timer_a = {
    .speed_mode      = MODE,
    .duty_resolution = (ledc_timer_bit_t)GEN_RES_BITS,
    .timer_num       = TIMER_A,
    .freq_hz         = GEN_MIN_FREQ_HZ,       // inicial
    .clk_cfg         = LEDC_USE_REF_TICK      // <<< 1 MHz
  };
  ledc_timer_config(&timer_a);

  // Canal A (pino 18)
  ledc_channel_config_t ch_a = {
    .gpio_num   = PIN_SIG_OUT_A,
    .speed_mode = MODE,
    .channel    = CH_A,
    .intr_type  = LEDC_INTR_DISABLE,
    .timer_sel  = TIMER_A,
    .duty       = dutyPctToCounts((GEN_MIN_DUTY_PC+GEN_MAX_DUTY_PC)/2, GEN_RES_BITS),
    .hpoint     = 0
  };
  ledc_channel_config(&ch_a);

  // ---- Timer B: 1 MHz ref tick + 10 bits ----
  ledc_timer_config_t timer_b = {
    .speed_mode      = MODE,
    .duty_resolution = (ledc_timer_bit_t)GEN_RES_BITS,
    .timer_num       = TIMER_B,
    .freq_hz         = GEN_MIN_FREQ_HZ,
    .clk_cfg         = LEDC_USE_REF_TICK
  };
  ledc_timer_config(&timer_b);

  // Canal B (pino 23)
  ledc_channel_config_t ch_b = {
    .gpio_num   = PIN_SIG_OUT_B,
    .speed_mode = MODE,
    .channel    = CH_B,
    .intr_type  = LEDC_INTR_DISABLE,
    .timer_sel  = TIMER_B,
    .duty       = dutyPctToCounts((GEN_MIN_DUTY_PC+GEN_MAX_DUTY_PC)/2, GEN_RES_BITS),
    .hpoint     = 0
  };
  ledc_channel_config(&ch_b);
}

void taskGen(void* pv) {
  (void)pv;
  const TickType_t period = pdMS_TO_TICKS(50);

  uint16_t prevFreqA = 0, prevFreqB = 0;
  uint8_t  prevDutyA = 0, prevDutyB = 0;

  // duty atual em contagens (para reaplicar após set_freq)
  uint32_t dutyCountsA = dutyPctToCounts((GEN_MIN_DUTY_PC+GEN_MAX_DUTY_PC)/2, GEN_RES_BITS);
  uint32_t dutyCountsB = dutyPctToCounts((GEN_MIN_DUTY_PC+GEN_MAX_DUTY_PC)/2, GEN_RES_BITS);

  for (;;) {
    int aFreqAdc = analogRead(PIN_POT_FREQ_A);
    int aDutyAdc = analogRead(PIN_POT_DUTY_A);
    int bFreqAdc = analogRead(PIN_POT_FREQ_B);
    int bDutyAdc = analogRead(PIN_POT_DUTY_B);

    uint16_t freqA = adcToFreq(aFreqAdc);
    uint16_t freqB = adcToFreq(bFreqAdc);
    uint8_t  dutyPA = adcToDutyPct(aDutyAdc);
    uint8_t  dutyPB = adcToDutyPct(bDutyAdc);

    // ---- Frequência A ----
    if (freqA != prevFreqA) {
      ledc_set_freq(MODE, TIMER_A, freqA);
      // Reaplica duty após mudar freq (evita glitches/perda de duty)
      ledc_set_duty(MODE, CH_A, dutyCountsA);
      ledc_update_duty(MODE, CH_A);
      prevFreqA = freqA;
    }
    // ---- Frequência B ----
    if (freqB != prevFreqB) {
      ledc_set_freq(MODE, TIMER_B, freqB);
      ledc_set_duty(MODE, CH_B, dutyCountsB);
      ledc_update_duty(MODE, CH_B);
      prevFreqB = freqB;
    }

    // ---- Duty A ----
    if (dutyPA != prevDutyA) {
      dutyCountsA = dutyPctToCounts(dutyPA, GEN_RES_BITS);
      ledc_set_duty(MODE, CH_A, dutyCountsA);
      ledc_update_duty(MODE, CH_A);
      prevDutyA = dutyPA;
    }
    // ---- Duty B ----
    if (dutyPB != prevDutyB) {
      dutyCountsB = dutyPctToCounts(dutyPB, GEN_RES_BITS);
      ledc_set_duty(MODE, CH_B, dutyCountsB);
      ledc_update_duty(MODE, CH_B);
      prevDutyB = dutyPB;
    }

    vTaskDelay(period);
  }
}
*/

#include "gen.h"
#include "driver/ledc.h"   // API do ESP-IDF

// ---------- Utilitários ----------
static inline uint16_t adcToFreq(int adc) {
  adc = constrain(adc, 0, 4095);
  double f = GEN_MIN_FREQ_HZ + (GEN_MAX_FREQ_HZ - GEN_MIN_FREQ_HZ) * (adc / 4095.0);
  if (f < GEN_MIN_FREQ_HZ) f = GEN_MIN_FREQ_HZ;
  if (f > GEN_MAX_FREQ_HZ) f = GEN_MAX_FREQ_HZ;
  return (uint16_t)(f + 0.5);
}

static inline uint8_t adcToDutyPct(int adc) {
  adc = constrain(adc, 0, 4095);
  double p = GEN_MIN_DUTY_PC + (GEN_MAX_DUTY_PC - GEN_MIN_DUTY_PC) * (adc / 4095.0);
  if (p < GEN_MIN_DUTY_PC) p = GEN_MIN_DUTY_PC;
  if (p > GEN_MAX_DUTY_PC) p = GEN_MAX_DUTY_PC;
  return (uint8_t)(p + 0.5);
}

static inline uint32_t dutyPctToCounts(uint8_t pct, uint8_t resBits) {
  pct = constrain(pct, GEN_MIN_DUTY_PC, GEN_MAX_DUTY_PC);
  const uint32_t maxCount = (1UL << resBits) - 1;
  return (uint32_t)((pct / 100.0) * maxCount + 0.5);
}

// Timers/canais — ambos em LOW_SPEED (clock 1 MHz), timers separados:
static constexpr ledc_mode_t  MODE      = LEDC_LOW_SPEED_MODE;
static constexpr ledc_timer_t TIMER_A   = LEDC_TIMER_0;
static constexpr ledc_timer_t TIMER_B   = LEDC_TIMER_1;
static constexpr ledc_channel_t CH_A    = LEDC_CHANNEL_0;
static constexpr ledc_channel_t CH_B    = LEDC_CHANNEL_1;

void genInit() {
  // ADC1 (32..39): ok com WiFi
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  // ---- Timer A: 1 MHz + 10 bits ----
  ledc_timer_config_t timer_a = {
    .speed_mode      = MODE,
    .duty_resolution = (ledc_timer_bit_t)GEN_RES_BITS,
    .timer_num       = TIMER_A,
    .freq_hz         = GEN_MIN_FREQ_HZ,
    .clk_cfg         = LEDC_USE_REF_TICK  // <<< 1 MHz estável
  };
  ledc_timer_config(&timer_a);

  // Canal A (pino 18)
  ledc_channel_config_t ch_a = {
    .gpio_num   = PIN_SIG_OUT_A,
    .speed_mode = MODE,
    .channel    = CH_A,
    .intr_type  = LEDC_INTR_DISABLE,
    .timer_sel  = TIMER_A,
    .duty       = dutyPctToCounts((GEN_MIN_DUTY_PC+GEN_MAX_DUTY_PC)/2, GEN_RES_BITS),
    .hpoint     = 0
  };
  ledc_channel_config(&ch_a);

  // ---- Timer B: 1 MHz + 10 bits ----
  ledc_timer_config_t timer_b = {
    .speed_mode      = MODE,
    .duty_resolution = (ledc_timer_bit_t)GEN_RES_BITS,
    .timer_num       = TIMER_B,
    .freq_hz         = GEN_MIN_FREQ_HZ,
    .clk_cfg         = LEDC_USE_REF_TICK
  };
  ledc_timer_config(&timer_b);

  // Canal B (pino 23)
  ledc_channel_config_t ch_b = {
    .gpio_num   = PIN_SIG_OUT_B,
    .speed_mode = MODE,
    .channel    = CH_B,
    .intr_type  = LEDC_INTR_DISABLE,
    .timer_sel  = TIMER_B,
    .duty       = dutyPctToCounts((GEN_MIN_DUTY_PC+GEN_MAX_DUTY_PC)/2, GEN_RES_BITS),
    .hpoint     = 0
  };
  ledc_channel_config(&ch_b);
}

void taskGen(void* pv) {
  (void)pv;
  const TickType_t period = pdMS_TO_TICKS(50);

  uint16_t prevFreqA = 0, prevFreqB = 0;
  uint8_t  prevDutyA = 0, prevDutyB = 0;

  // duty atual em contagens (para reaplicar após set_freq)
  uint32_t dutyCountsA = dutyPctToCounts((GEN_MIN_DUTY_PC+GEN_MAX_DUTY_PC)/2, GEN_RES_BITS);
  uint32_t dutyCountsB = dutyPctToCounts((GEN_MIN_DUTY_PC+GEN_MAX_DUTY_PC)/2, GEN_RES_BITS);

  for (;;) {
    int aFreqAdc = analogRead(PIN_POT_FREQ_A);
    int aDutyAdc = analogRead(PIN_POT_DUTY_A);
    int bFreqAdc = analogRead(PIN_POT_FREQ_B);
    int bDutyAdc = analogRead(PIN_POT_DUTY_B);

    uint16_t freqA = adcToFreq(aFreqAdc);
    uint16_t freqB = adcToFreq(bFreqAdc);
    uint8_t  dutyPA = adcToDutyPct(aDutyAdc);
    uint8_t  dutyPB = adcToDutyPct(bDutyAdc);

    // ---- Frequência A (timer 0, low-speed 1 MHz) ----
    if (freqA != prevFreqA) {
      ledc_set_freq(MODE, TIMER_A, freqA);
      ledc_set_duty(MODE, CH_A, dutyCountsA);   // reaplica duty após freq
      ledc_update_duty(MODE, CH_A);
      prevFreqA = freqA;
    }
    // ---- Frequência B (timer 1, low-speed 1 MHz) ----
    if (freqB != prevFreqB) {
      ledc_set_freq(MODE, TIMER_B, freqB);
      ledc_set_duty(MODE, CH_B, dutyCountsB);
      ledc_update_duty(MODE, CH_B);
      prevFreqB = freqB;
    }

    // ---- Duty A ----
    if (dutyPA != prevDutyA) {
      dutyCountsA = dutyPctToCounts(dutyPA, GEN_RES_BITS);
      ledc_set_duty(MODE, CH_A, dutyCountsA);
      ledc_update_duty(MODE, CH_A);
      prevDutyA = dutyPA;
    }
    // ---- Duty B ----
    if (dutyPB != prevDutyB) {
      dutyCountsB = dutyPctToCounts(dutyPB, GEN_RES_BITS);
      ledc_set_duty(MODE, CH_B, dutyCountsB);
      ledc_update_duty(MODE, CH_B);
      prevDutyB = dutyPB;
    }

    vTaskDelay(period);
  }
}
