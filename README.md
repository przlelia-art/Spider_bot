# 🕷️ TIC-RBT1 — Spider-Bot Quadrupède

Projet firmware ESP32-S2 — Module TIC-RBT1

Membres : Maxime Goëffier (goeffi_m), Lélia Perez (perez_l), Alexandre Labarbarie (labarb_a), Rodi Lesur (lesur_l)

Date de rendu : 24 mai 2026

---

## 📸 Photos du projet

<p align="center">
    <img src="assets/IMG_3933.jpeg" width="30%" />
    <img src="assets/IMG_3934.jpeg" width="30%" />
    <img src="assets/IMG_3937.jpeg" width="30%" />
</p>

---

## 📋 Description du projet

Ce projet consiste en la conception et la programmation d'un robot quadrupède (4 pattes) capable de se tenir debout et d'effectuer une séquence de danse autonome.

Le robot est équipé de 8 servomoteurs MG90S répartis en 4 hanches et 4 jambes, contrôlés par un ESP32-S2 Mini via le driver LEDC (PWM). Un écran OLED SSD1306 affiche des yeux animés pour donner une personnalité au robot. Le tout est alimenté par une batterie LiPo régulée par un buck converter 5V/3A.

**Problème résolu** : faire tenir un robot quadrupède debout sur ses 4 pattes et lui faire exécuter une séquence de danse synchronisée sur les 8 servos, avec affichage d'un visage sur écran OLED.

---

## ✨ Fonctionnalités principales

- **Position neutre au démarrage** : le robot se met automatiquement en position debout à l'allumage grâce aux angles de calibration.
- **Séquence de danse** : les hanches balancent à gauche et à droite, les jambes montent et descendent en alternance.
- **Écran OLED** : affichage de deux yeux sur l'écran SSD1306 128x64 pour donner vie au robot.
- **Contrôle PWM précis** : utilisation du driver LEDC de l'ESP32-S2 avec une résolution 14 bits à 50 Hz.

---

## 🧰 Matériel utilisé

| Composant                      | Rôle                           | Quantité |
| ------------------------------ | ------------------------------ | -------- |
| ESP32-S2 Mini                  | Microcontrôleur principal      | 1        |
| Servomoteur MG90S              | Contrôle des hanches et jambes | 8        |
| Écran OLED SSD1306 128x64      | Affichage des yeux (I2C)       | 1        |
| Buck converter 5V/3A           | Régulation alimentation servos | 1        |
| Batterie Alimentation du robot | 1                              |
| Power switch                   | Interrupteur d'alimentation    | 1        |
| Câbles Dupont                  | Câblage des composants         | —        |
| Châssis imprimé 3D             | Structure mécanique du robot   | 1        |

---

## 🔌 Câblage des servos

| Servo | GPIO    | Rôle                       |
| ----- | ------- | -------------------------- |
| 0     | GPIO 1  | R1 - hanche droite avant   |
| 1     | GPIO 2  | R2 - hanche droite arrière |
| 2     | GPIO 4  | L1 - hanche gauche avant   |
| 3     | GPIO 6  | L2 - hanche gauche arrière |
| 4     | GPIO 8  | R4 - jambe droite arrière  |
| 5     | GPIO 10 | R3 - jambe droite avant    |
| 6     | GPIO 13 | L3 - jambe gauche avant    |
| 7     | GPIO 14 | L4 - jambe gauche arrière  |

### Câblage I2C (écran OLED)

| Signal | GPIO    |
| ------ | ------- |
| SDA    | GPIO 33 |
| SCL    | GPIO 35 |

---

## 📐 Angles de calibration

Ces angles correspondent à la position neutre (robot bien debout) de chaque servo. Ils ont été déterminés par calibration physique servo par servo.

| Servo | Rôle                     | Angle neutre |
| ----- | ------------------------ | ------------ |
| 0     | R1 hanche droite avant   | 90°          |
| 1     | R2 hanche droite arrière | 90°          |
| 2     | L1 hanche gauche avant   | 90°          |
| 3     | L2 hanche gauche arrière | 90°          |
| 4     | R4 jambe droite arrière  | 90°          |
| 5     | R3 jambe droite avant    | 90°          |
| 6     | L3 jambe gauche avant    | 90°          |
| 7     | L4 jambe gauche arrière  | 150°         |

> ⚠️ **Important** : L4 a un angle neutre de 150° en raison de l'orientation de son servo horn lors du montage physique.

---

## ⚙️ Installation et utilisation

### Prérequis logiciels

- ESP-IDF v6.0.1 installé via `eim`
- Ubuntu / WSL
- Git

### Étape 1 — Activer l'environnement ESP-IDF

```bash
source "/home/username/.espressif/tools/activate_idf_v6.0.1.sh"
```

### Étape 2 — Cloner le projet

```bash
git clone <url-du-repo>
cd spider_robot/main
```

### Étape 3 — Compiler le projet

```bash
idf.py build
```

### Étape 4 — Flasher sur l'ESP32-S2

Brancher le câble USB-C à l'ordinateur, puis :

```bash
idf.py -p /dev/ttyACM0 flash
```

### Étape 5 — Voir les logs en temps réel

```bash
idf.py -p /dev/ttyACM0 monitor
```

Pour quitter le monitor : **Ctrl+**

> ⚠️ **Note** : Si le port `/dev/ttyACM0` n'est pas trouvé, débrancher et rebrancher le câble USB-C puis réessayer.

---

## 🧠 Fonctionnement du code

### Structure générale

```
spider_robot/
└── main/
    └── main/
        ├── main.c             # code principal (init LEDC, I2C, danse)
        ├── servos.h           # fonction set_servo_angle()
        ├── movement.h         # séquences de mouvements
        └── idf_component.yml  # dépendances (SSD1306)
```

### Initialisation

Au démarrage, le code effectue dans l'ordre :

1. Initialisation du timer LEDC (50 Hz, 14 bits)
2. Initialisation des 8 canaux LEDC (un par servo)
3. Mise en position neutre de tous les servos
4. Initialisation du bus I2C (nouvelle API `i2c_master.h`)
5. Initialisation de l'écran OLED et affichage des yeux
6. Lancement de la boucle de danse

### Contrôle des servos (LEDC)

L'ESP32-S2 ne supporte pas le MCPWM — on utilise le driver LEDC à la place. La conversion angle → duty cycle est :

```c
uint32_t pulse_us = 500 + (angle * (2500 - 500)) / 180;
return (pulse_us * 16384) / 20000;
```

### Séquence de danse

```
Étape 1 : hanches à gauche (R1,R2 → 70°, L1,L2 → 110°)
Étape 2 : hanches à droite (R1,R2 → 110°, L1,L2 → 70°)
Étape 3 : jambes en haut (tous → 60°)
Étape 4 : jambes en bas (tous → 140°)
Étape 5 : retour position neutre
→ délai 1000ms entre chaque étape
```

---

## 🔍 Conseils de débogage

- Si un servo ne bouge pas, débrancher et rebrancher le câble USB-C.
- Si l'alimentation est insuffisante, tester les servos un par un (l'USB-C seul ne suffit pas pour 8 servos simultanément — utiliser les batteries).
- Si le robot n'est pas bien debout, recalibrer les angles neutres dans `servo_start_angles[]`.
- Utiliser `idf.py monitor` pour voir les logs en temps réel.

---

## 🐛 Problèmes rencontrés

- **ESP32-S2 ne supporte pas MCPWM** → migration vers LEDC
- **Ancienne API I2C dépréciée** → migration vers `driver/i2c_master.h`
- **GPIO 1 et 2 ne répondaient plus** → résolu par débranchement/rebranchement USB-C
- **Servo horns mal positionnés** → remontage physique avec servo à 90° électronique
- **Alimentation insuffisante via USB-C** → résolu avec les batteries

---

## 🚀 Améliorations et perspectives

- **Marche autonome** : implémenter une démarche alternée diagonale pour faire avancer le robot
- **Yeux animés** : faire clignoter les yeux ou changer d'expression pendant la danse
- **Télécommande** : ajouter un module WiFi ou Bluetooth pour piloter le robot à distance
- **Capteur de distance** : ajouter un HC-SR04 pour éviter les obstacles automatiquement

---

## 📄 Licence

Projet réalisé dans le cadre du module TIC-RBT1 — Usage académique uniquement.
