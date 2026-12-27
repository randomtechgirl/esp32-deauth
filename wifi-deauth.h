#pragma once
#include <Arduino.h>
#include <esp_wifi.h>

void deauth(const uint8_t* mac, int channel);
