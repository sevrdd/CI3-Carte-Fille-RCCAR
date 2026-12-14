#ifndef INFORMATION_H
#define INFORMATION_H

#include <ArduinoJson.h>
#include <Arduino.h>
#include <esp_now.h>
#include "user_define.h"
#include "Message.h"

struct data
{
    float tension = 0;
    int pourcentage = 0;
    float acc_z = 0;
    bool raw_acc_z = false;
    bool fall_flag = false;
};

class Information : public Message {

  public:

    // ONE shared copy for Batterie + Accelerometre (before, each had its own,
    // so every message carried half zeros).
    inline static data donnees;

    String encodage_json() {
      JsonDocument doc;
      doc["donnees"]["tension"]      = donnees.tension;
      doc["donnees"]["pourcentage"]  = donnees.pourcentage;
      doc["donnees"]["acc_z"]        = donnees.acc_z;
      doc["donnees"]["raw_acc_z"]    = donnees.raw_acc_z;
      doc["donnees"]["fall_flag"]    = donnees.fall_flag;

      String json;
      serializeJson(doc, json);
      return json;
    }

    void envoie_message() {
#if OFFLINE_MODE
      return;  // no controller -> nothing to send
#else
      String json = encodage_json();
      int len = json.length();
      if (len >= (int)sizeof(message)) {
        Serial.println("Error: outgoing message too large!");
        return;
      }
      longueur_message = len;
      json.toCharArray(message, len + 1);

      esp_err_t result = esp_now_send(peerAddress, (uint8_t *)message, longueur_message);
      if (result == ESP_OK) {
        Serial.println("Message sent successfully");
      } else {
        Serial.print("Error sending message: ");
        Serial.println(result);
      }
#endif
    }
};

#endif // INFORMATION_H
