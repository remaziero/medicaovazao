#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "config.h"
#include "state.h"

void wifiEnsureConnected();
bool resolveBroker(IPAddress& ipOut);
void mqttEnsureConnected();
