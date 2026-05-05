### Composant

| Programable | Pas Programable                                |
| ----------- | ---------------------------------------------- |
| ESP32       | USB-C data/power cable                         |
|             | Rocker power switch (KCD1, panel mount)        |
|             | 22AWG silicone wire kit                        |
|             | 30AWG silicone wire kit                        |
|             | Heat-shrink assortment                         |
|             | Small zip ties                                 |
|             | Small protoboard (approx. 5×7 cm)              |
|             | 3-pin male headers                             |
|             | Buck converter (5–12 V in to stable 5V/3A out) |
|             | MG90S all-metal micro servos                   |
|             | 0.96" SSD1306 I2C OLED                         |

### Outils :

Compiler --> xtensa-esp32s2-elf-gcc

- Architecture de l'esp32 : Xtensa LX7
- Il est basé sur GCC (GNU Compiler Collection) --> référence mondial
- Gratuit

Assembler --> xtensa-esp32s2-elf-as

- Compatible car même suite, sur GCC également

Linker --> xtensa-esp32s2-elf-ld

- Compatible car même suite, sur GCC également

Flash Programmer --> esptool.py

- Outil développé directement par Espressif
- Supporte le protocole ROM bootloader natif de l'ESP32-S2 via USB-C
- Même outils qui est utilisé dans Arduino IDE

### Utils :

- cd main

- idf.py build --> compile
- idf.py flash --> envoie sur l'ESP32-S2
- idf.py monitor --> voir les logs en temps réel

les 3 en même temps :

- idf.py build flash monitor
