# CI3-Carte-Fille-RCCAR

Projet éffectué par: William Champagne

Le projet avait pour but de concevoir un PCB de type « breakout » qui s’interface avec le PCB d’une microvoiture RC. De plus, il était demandé de concevoir un modèle 3D de châssis pouvant remplacer le châssis déjà présent, tout en constituant une amélioration.

## Requis électriques
- CLE-110-01-G-DV-AENS160-BGLM
- BMI323 (Acceleromètre)

## Requis informatiques
- Communication I2C (BMI323 + Écran OLED)
- Désactivation des moteurs à 40° d’inclinaison

## Requis mécaniques
- Châssis 60mmx90mm maximum 
- PCB Carte mère doit pouvoir rentrer et se viser au châssis
- Moteur tenu par le châssis
- Espace pour carte fille


## Requis optionnels
- Écran mini OLED I2C

### Matériel
**1.** Châssis

**2.** PCB    

### Logiciel
**1.** Arduino IDE
    - Librairie de capteur: "BMI323.h", "ScioSense_ENS160.h"
    - Librairie bluetooth: <BLEDevice.h>, <BLEUtils.h>, <BLEServer.h>, <BLE2902.h>

**1.** Altium -> PCB 
    - Librairie Celestial utilisée
    - Librairie étudiante utilisée

**3.** Fusion 360 -> Modèle 3D 

## Structure

### 3DModels
Cette section regroupe les [modèles 3D](<3DModels/>) nécessaires pour la fabrication et la manufacturation du PCB et du support associé à ce même PCB.

**1.** Modèle 3D de la [carte du PCB.](<3DModels/>)

![Carte PCB](3DModels/PCB/pcb_image.png "Carte PCB")

**2.** Modèle 3D du [châssis](<3DModels/>). 

![Support](3DModels/Boitier/CW_CI3_Proj2.png "Support")

### Code
Cette section contient les fichiers code de la [voiture](<Code/>)
- #### voiture

**main.cpp** Code qui fait la gestion des moteurs, capteurs et écran. Ce trouve dans '\Code\main'

### Datasheets
Cette section contient les diverses [datasheets](<Datasheets/>) utilisées pour la conception du schéma électrique. 

### Journal

Cette section contient le [journal](<Journal/>) de bord, le cahier des charges ainsi que le post mortem.

### PCB
Cette [section](<PCB/>) contient le pdf de projet du PCB, des images du PCB ainsi que les fichiers de projet.     

### Plan de test
- Plan de test électrique, informatique et mécanique complétés.

### Schéma
La section ["Schematics"](<Schematics/>) du dépôt github contient les schémas suivant : 

**1.** Schéma de concept 

**2.** Schéma électrique 

**3.** Ordinogramme 

### Guides
Cette section contient les [guides](<Guides/>) pour utilisateur et développeur.

#### Pour un utilisateur
Voir [Guide d'utilisateur](<Guides/guide_user.md>)

#### Pour un developpeur
Voir [Guide de développement](<Guides/guide_dev.md>)
