#include "ui.h"

static void lcdPrintClearLine(uint8_t row) {
  lcd.setCursor(0, row);
  lcd.print("                ");
}

void lcdPrintLines(const char* l1, const char* l2) {
  lcdPrintClearLine(0); lcd.setCursor(0,0); lcd.print(l1);
  lcdPrintClearLine(1); lcd.setCursor(0,1); lcd.print(l2);
}

void taskLCD(void* pv) {
  (void)pv;
  uint32_t lastRefresh = 0;
  for (;;) {
    if (millis() - lastRefresh >= LCD_PERIOD_MS) {
      lastRefresh = millis();

      // Exibir status SOMENTE se o pino 26 estiver LOW (flag true)
      bool forceStatus = g_forceStatusByPin;

      if (forceStatus) {
        char l1[17], l2[17];
        snprintf(l1, sizeof(l1), "WiFi:%s", g_lastSSID[0] ? g_lastSSID : "-");
        if (g_statusKind == STATUS_DNS_FAIL) {
          snprintf(l2, sizeof(l2), "DNS: FAIL");
        } else {
          if (mqtt.connected()) snprintf(l2, sizeof(l2), "MQTT: OK");
          else                  snprintf(l2, sizeof(l2), "MQTT: recon...");
        }
        lcdPrintLines(l1, l2);
      } else {
        char line1[17], line2[17];
        snprintf(line1, sizeof(line1), "F1:%4.1f Q:%4.1f", ch1.freqHz, ch1.qLpm);
        snprintf(line2, sizeof(line2), "F2:%4.1f Q:%4.1f", ch2.freqHz, ch2.qLpm);
        lcdPrintLines(line1, line2);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(50));
  }
}
