#include "types.hpp"
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <stdint.h>

Packet incoming;

// hardcoded routing
uint8_t getNextHop(uint8_t dst) {
  if (dst == 99)
    return 0x11; // gateway MAC
  return 0x11;
}

void onRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  memcpy(&incoming, data, sizeof(incoming));

  if (incoming.dst == 2) {
    Serial.println("Delivered to relay");
    return;
  }

  uint8_t nextHop[6];
  getMacFromId(getNextHop(incoming.dst), nextHop);

  esp_now_send(nextHop, (uint8_t *)&incoming, sizeof(incoming));
}

void setup() {
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onRecv);
}

void loop() {}
