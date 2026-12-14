#ifndef COMMANDE_H
#define COMMANDE_H

#include "Message.h"
#include <ArduinoJson.h>


struct DonneesCommande {
  
  int jRX = 0;
  int jRY = 0;

  
  bool sePressed = false;
  bool uPressed = false;
  bool dPressed = false;
};

class Commande : public Message {
protected:
  
  bool previousSeState = true;
  bool currentSeState = true;

public:
  DonneesCommande donnees;

  void reception_de_message(const uint8_t *incomingData, int len) {
    
    if (len >= (int)sizeof(message)) {
      Serial.println("Error: Incoming data too large!");
      return;
    }

    
    memcpy(message, incomingData, len);
    message[len] = '\0'; 
    longueur_message = len;

    
    decodage_json();
  }

  void decodage_json() {
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, message);

    if (error) {
      Serial.print("deserializeJson() failed: ");
      Serial.println(error.f_str());
      return;
    }

    
    donnees.sePressed = false;
    donnees.uPressed = false;
    donnees.dPressed = false;

    
    for (JsonPair kv : doc.as<JsonObject>()) {
      const char* key = kv.key().c_str();

      
      if (kv.value().is<bool>()) {
        
        if (strcmp(key, "Se") == 0) {
          previousSeState = currentSeState;
          currentSeState = kv.value().as<bool>();
        }

        
        if (!kv.value().as<bool>()) {
          if (strcmp(key, "Se") == 0) {
            if (!currentSeState && previousSeState) {
              donnees.sePressed = true;
            }
          } else if (strcmp(key, "U") == 0) {
            donnees.uPressed = true;
          } else if (strcmp(key, "D") == 0) {
            donnees.dPressed = true;
          }
        }

      
      } else if (kv.value().is<int>()) {
        int analogValue = kv.value().as<int>();

        if (strcmp(key, "jRX") == 0) {
          donnees.jRX = analogValue;
        } else if (strcmp(key, "jRY") == 0) {
          donnees.jRY = analogValue;
        }
      }
    }
  }
};

#endif // COMMANDE_H