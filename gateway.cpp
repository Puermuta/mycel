#include "types.hpp"
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <stdint.h>

Packet p;

void onRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  memcpy(&p, data, sizeof(p));

  Serial.print(p.src);
  Serial.print(",");
  Serial.print(p.dst);
  Serial.print(",");
  Serial.println(p.payload);
}

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onRecv);
}

void loop() {}
