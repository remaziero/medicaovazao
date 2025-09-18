#include "network.h"

void wifiEnsureConnected() {
  if (WiFi.status() == WL_CONNECTED) return;

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  uint32_t t0 = millis();
  Serial.print("[WiFi] Conectando a SSID: "); Serial.println(WIFI_SSID);
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) {
    delay(250);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    String s = WiFi.SSID();
    s.toCharArray(g_lastSSID, sizeof(g_lastSSID));
    Serial.println("[WiFi] Conectado");
    Serial.print  ("[WiFi] SSID: "); Serial.println(g_lastSSID);
    Serial.print  ("[WiFi] IP:   "); Serial.println(WiFi.localIP());
    Serial.print  ("[WiFi] DNS0: "); Serial.println(WiFi.dnsIP(0));
    Serial.print  ("[WiFi] DNS1: "); Serial.println(WiFi.dnsIP(1));
  } else {
    Serial.println("[WiFi] Falha ao conectar");
    g_lastSSID[0] = 0;
  }
}

bool resolveBroker(IPAddress& ipOut) {
  Serial.print("[DNS] Resolving "); Serial.println(MQTT_HOST);
  bool ok = WiFi.hostByName(MQTT_HOST, ipOut);
  if (ok) {
    Serial.print("[DNS] OK: "); Serial.println(ipOut);
  } else {
    Serial.println("[DNS] FAIL (hostByName)");
  }
  return ok;
}

void mqttEnsureConnected() {
  if (mqtt.connected()) return;

  wifiEnsureConnected();
  if (WiFi.status() != WL_CONNECTED) return;

  IPAddress brokerIP;
  if (!resolveBroker(brokerIP)) {
    g_statusKind = STATUS_DNS_FAIL;
    g_statusShowUntil = millis() + STATUS_DNS_MS;
    mqtt.setServer(MQTT_HOST, MQTT_PORT);
    return;
  }

  mqtt.setServer(brokerIP, MQTT_PORT);

  String clientId = String("ESP32-YFB5-") + String((uint32_t)ESP.getEfuseMac(), HEX);
  Serial.print("[MQTT] Conectando em "); Serial.print(brokerIP);
  Serial.print(":"); Serial.print(MQTT_PORT);
  Serial.print(" cid="); Serial.println(clientId);

  uint32_t t0 = millis();
  while (!mqtt.connected() && millis() - t0 < 8000) {
    mqtt.connect(clientId.c_str());
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (mqtt.connected()) {
    Serial.println("[MQTT] Conectado");
    Serial.print  ("[MQTT] Topico: "); Serial.println(MQTT_TOPIC);
    g_statusKind = STATUS_INFO;
    g_statusShowUntil = millis() + STATUS_OK_MS;
  } else {
    Serial.println("[MQTT] Falha ao conectar (sera retentado)");
  }
}
