#include "types.hpp"
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <stdint.h>
Packet p;

uint8_t nextHop[] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF}; // relay MAC

void setup() {
  WiFi.mode(WIFI_STA);
  esp_now_init();

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, nextHop, 6);
  peer.channel = 0;
  peer.encrypt = false;

  esp_now_add_peer(&peer);
}

void loop() {
  p.src = 1;
  p.dst = 99; // gateway
  p.type = 0;
  strcpy(p.payload, "soil=42");

  esp_now_send(nextHop, (uint8_t *)&p, sizeof(p));

  delay(3000);
}
