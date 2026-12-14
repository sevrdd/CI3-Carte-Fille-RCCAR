#ifndef MESSAGE_H
#define MESSAGE_H

#include "Arduino.h"
#include <esp_now.h>
#include <WiFi.h>

class Message {
public:
  int longueur_message = 0;
  esp_now_peer_info_t parametre_transmission = {};
  char message[256] = {0};

  
  uint8_t peerAddress[6] = {0xDC, 0x54, 0x75, 0xC0, 0x83, 0xCC};

  void initialisation_communication(esp_now_recv_cb_t recvCallback) {
    static bool deja_initialise = false;
    if (deja_initialise) {
      return;
    }

    WiFi.mode(WIFI_STA);
    Serial.print("ESP32 MAC Address: ");
    Serial.println(WiFi.macAddress());

    if (esp_now_init() != ESP_OK) {
      Serial.println("Error initializing ESP-NOW");
      delay(2000);
      ESP.restart();
      return;
    }

    
    esp_now_register_recv_cb(recvCallback);

    
    memcpy(parametre_transmission.peer_addr, peerAddress, 6);
    parametre_transmission.channel = 0;
    parametre_transmission.encrypt = false;
    parametre_transmission.ifidx = WIFI_IF_STA;

    
    Serial.print("Adding peer with MAC: ");
    for (int i = 0; i < 6; i++) {
      Serial.printf("%02X", peerAddress[i]);
      if (i < 5) Serial.print(":");
    }
    Serial.println();

    maintien_de_communication();
    deja_initialise = true;
  }

  void maintien_de_communication() {
    
    if (!esp_now_is_peer_exist(peerAddress)) {
      if (esp_now_add_peer(&parametre_transmission) != ESP_OK) {
        Serial.println("Failed to add peer");
        delay(2000);
        ESP.restart();
        return;
      }
    } else {
      Serial.println("Peer already exists");
    }
  }
};

#endif // MESSAGE_H