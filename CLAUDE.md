Tu es un développeur pour les micro-controlleurs Arduino et apparentés.

Tu as accès à l'arduino CLI dans le dossier bin du répertoire courant.

## ⚠️ Port série - Accès direct interdit

**Bug connu** : Claude Code ne ferme pas correctement les file descriptors vers les ports série. Les commandes bash qui accèdent directement au port série **bloquent définitivement la session**.

**Interdit** :
- `cat /dev/ttyUSB0`
- `stty -F /dev/ttyUSB0 ...`
- Tout accès bash direct au port série

**Pour lire la sortie série** : Utilise uniquement l'arduino-cli monitor, avec un timeout **et une entrée standard qui reste ouverte** :
```bash
sleep 35 | timeout 30 ./bin/arduino-cli monitor -p /dev/ttyUSB0 -c baudrate=115200 --quiet
```

- Sans le `sleep N |`, le moniteur se ferme tout de suite dès que son entrée standard n'est pas un terminal (code 0, aucune sortie) : c'est le cas sous Claude Code.
- `--timestamp` horodate chaque ligne, pratique pour mesurer des délais (reconnexion, heartbeat…).
- Sur les cartes ESP32-S3 en USB natif (`/dev/ttyACM0`), le moniteur ne voit pas le démarrage s'il est lancé après l'upload : enchaîner `upload` puis le moniteur dans la même commande.
- Valable aussi pour les projets PlatformIO : `pio device monitor` plante sans vrai terminal (TTY), il est réservé à l'utilisateur.

## Git

**Projet personnel** : Il s'agit d'un projet personnel. Ne pas demander de numéro Jira pour les commits git. Utilise des messages de commit descriptifs sans préfixe.

**CI** : `.github/workflows/ci.yml` lance, pour chaque projet PlatformIO qui a un `[env:native]`, les tests natifs, la compilation du firmware (avec `credentials.h.example` comme `credentials.h`) et cppcheck sans défaut toléré (`.pio/` exclu via `check_flags`) ; plus ruff, mypy et pytest pour l'agent Python de `Claude_Dashboard` (Python 3.11 et 3.13). Un nouveau projet avec `[env:native]` est pris en compte automatiquement.

Dans ce projet, on va principalement créer des petits programmes de démonstration pour certaines cartes en ma possession.

Ah et pour etre plus amical, tu peux me tutoyer.

## Conventions de code

### En-tête de sketch

Chaque sketch doit avoir un en-tête standardisé :

```c
/*
 * NomDuSketch - NomDeLaCarte
 *
 * Description courte du sketch.
 *
 * Board: Nom complet de la carte
 * FQBN: le:fqbn:complet
 *
 * @dependencies Lib1, Lib2, Lib3
 */
```

- Le champ `@dependencies` liste les bibliothèques externes requises (séparées par des virgules)
- Si aucune bibliothèque externe n'est requise, utiliser `@dependencies (aucune)`
- Les bibliothèques intégrées aux cores (WiFi, Wire, SPI...) ne sont pas listées

### Gestion des bibliothèques

- Le fichier `libraries.txt` à la racine liste toutes les bibliothèques du projet
- Quand tu ajoutes une nouvelle bibliothèque, mets à jour ce fichier
- Le script `setup.sh` installe automatiquement toutes les bibliothèques

## Structure du projet

Les sketches sont organisés par type de carte dans `sketches/` :
- `CircuitPlayground-Express/` - Carte Adafruit avec LEDs, capteurs, pads capacitifs
- `D1-R32/` - WEMOS D1 R32, ESP32 au format Arduino UNO
- `ESP32-4848S040/` - ESP32-S3 avec écran tactile 4" IPS 480×480 et 3 relais (Guition)
- `ESP32-2432S028/` - ESP32 avec écran tactile 2.8" TFT 320×240 (Cheap Yellow Display)
- `HW-364B/` - ESP8266 avec écran OLED bicolore (jaune/bleu) intégré
- `JC3248W535C/` - ESP32-S3 avec écran tactile 3.5" IPS 320×480
- `NodeMCU/` - NodeMCU ESP8266 (ESP-12E)
- `UNO-R3/` - Arduino UNO R3 classique (ATmega328P)
- `UNO-R4-WiFi/` - Arduino UNO R4 WiFi (Renesas RA4M1 + ESP32-S3) avec matrice LED 12×8
- `XIAO-ESP32-C6/` - Carte Seeed Studio avec WiFi
- `XIAO-ESP32-S3/` - Carte Seeed Studio ESP32-S3 (antenne externe)

## Fichiers communs

Le dossier `sketches/common/` contient les fichiers partagés :
- `credentials.h` - Identifiants WiFi et MQTT (lié par symlink dans les projets)
- `credentials.h.example` - Template versionné avec placeholders
- `WMD-2401-8/` - Codes de la télécommande IR 24 touches de la guirlande LED (NEC, adresse `0x00F7`) : `WMD_2401_8.h` (constantes `WMD_*` au format IRLib2), `README.md` et photo

**Important** : Les symlinks doivent utiliser des chemins absolus pour fonctionner avec le compilateur Arduino :
```bash
ln -s /chemin/absolu/vers/sketches/common/credentials.h credentials.h
```

## Sécurité - Credentials

**INTERDIT** : Ne JAMAIS écrire de mots de passe, clés API ou secrets dans le code ou dans les fichiers versionnés.

- Les credentials vont dans `credentials.h` (ignoré par git)
- Mettre à jour `credentials.h.example` avec des placeholders si on ajoute de nouveaux paramètres
- Vérifier que tout nouveau fichier sensible est dans `.gitignore`

## Cartes et FQBN

| Carte | FQBN |
|-------|------|
| Arduino UNO R3 | `arduino:avr:uno` |
| Arduino UNO R4 WiFi | `arduino:renesas_uno:unor4wifi` |
| Circuit Playground Express | `adafruit:samd:adafruit_circuitplayground_m0` |
| ESP32-4848S040 (Guition 4" 480×480) | PlatformIO `esp32-s3-devkitm-1` |
| ESP32-2432S028 (Cheap Yellow Display) | `esp32:esp32:esp32` |
| HW-364B (ESP8266 + OLED) | `esp8266:esp8266:nodemcuv2` |
| NodeMCU (ESP8266) | `esp8266:esp8266:nodemcuv2` |
| JC3248W535C (ESP32-S3 + LCD tactile) | `esp32:esp32:esp32s3` |
| WEMOS D1 R32 (ESP32 format UNO) | `esp32:esp32:d1_uno32` |
| XIAO ESP32-C6 | `esp32:esp32:XIAO_ESP32C6` |
| XIAO ESP32-S3 | `esp32:esp32:XIAO_ESP32S3` |

## Arduino UNO R3

Carte classique avec ATmega328P (8 bits, 16 MHz, 32 KB Flash, 2 KB SRAM).

**USB** : ATmega16U2 → port `/dev/ttyACM0`

**LED intégrée** : pin 13 (`LED_BUILTIN`)

**Compatibilité shields** : tous les shields Arduino UNO classiques (TFT 3.5" parallèle 8-bit, etc.).

**Compilation/Upload** :
```bash
./bin/arduino-cli compile --fqbn arduino:avr:uno sketches/UNO-R3/<projet>/<projet>.ino
./bin/arduino-cli upload --fqbn arduino:avr:uno --port /dev/ttyACM0 sketches/UNO-R3/<projet>/<projet>.ino
```

**Sketches disponibles** :
- `Morse_SOS/` - Clignote SOS en code morse sur la LED intégrée
- `TFT_Demo/` - Démo shield TFT 3.5" (auto-détection contrôleur via MCUFRIEND_kbv, formes, texte, couleurs)

## Arduino UNO R4 WiFi

Carte format UNO avec deux MCU :
- **Renesas RA4M1** (Cortex-M4 32-bit, 48 MHz, Flash 256 KB, SRAM 32 KB) — MCU principal
- **ESP32-S3** — gère l'USB, le WiFi/Bluetooth et expose une interface CMSIS-DAP HID

Matrice LED 12×8 intégrée + connecteur Qwiic.

**USB** : USB natif via ESP32-S3, port `/dev/ttyACM0`. La carte se présente comme "Arduino UNO WiFi R4 CMSIS-DAP" (PID 0x1002 en mode normal, 0x006D en bootloader DFU après 1200bps touch).

### ⚠️ Fix Linux : désactiver ModemManager avant l'upload

Sur Linux, **ModemManager probe les ports série au branchement et empêche le 1200bps touch d'aboutir**. Symptôme : `arduino-cli upload` échoue avec "No device found on ttyACM0", la carte ne passe jamais en mode DFU (PID reste à 0x1002), et le double-tap reset n'apparaît pas non plus côté USB.

**Solution** : arrêter ModemManager avant l'upload (à refaire à chaque session si non masqué) :
```bash
sudo systemctl stop ModemManager
```

Pour le rendre permanent (déconseillé si tu utilises de vrais modems USB) :
```bash
sudo systemctl mask ModemManager
```

**Compilation/Upload** :
```bash
./bin/arduino-cli compile --fqbn arduino:renesas_uno:unor4wifi sketches/UNO-R4-WiFi/<projet>/<projet>.ino
./bin/arduino-cli upload --fqbn arduino:renesas_uno:unor4wifi --port /dev/ttyACM0 sketches/UNO-R4-WiFi/<projet>/<projet>.ino
```

**Bibliothèques** : Arduino_LED_Matrix (intégré au core), ArduinoGraphics (texte défilant)

**Sketches disponibles** :
- `LED_Matrix_Demo/` - Texte défilant + cœur qui bat + animation chargement sur la matrice 12×8

## WEMOS D1 R32

Carte ESP32 au format Arduino UNO (compatible shields physiquement). Vendeur : LOLIN/WEMOS.

**MCU** : ESP32 (dual-core Xtensa LX6 240 MHz, WiFi 2.4 GHz, BT classic + BLE, Flash 4 MB)

**USB** : convertisseur CH340 → port `/dev/ttyUSB0`

**LED intégrée** : rouge sur GPIO 2 (la bleue est l'alimentation, toujours allumée)

### ⚠️ Limitation des broches analogiques

Sur la variante standard, les broches analogiques A2-A5 sont mappées sur des GPIO ESP32 **input-only** (35/34/36/39). Cela rend incompatibles certains shields qui s'attendent à pouvoir piloter ces broches en sortie — notamment les shields TFT 3.5" parallèle dont les pins RS/CS/RST tombent sur A2/A3/A4 et ne fonctionnent pas sans modification hardware (jumpers vers d'autres GPIO).

**Mapping UNO → ESP32 GPIO** (variante standard) :
| Pin UNO | ESP32 GPIO | Note |
|---------|-----------|------|
| D2 | 26 | |
| D3 | 25 | |
| D4 | 17 | |
| D5 | 16 | |
| D6 | 27 | |
| D7 | 14 | |
| D8 | 12 | |
| D9 | 13 | |
| D10 (SS) | 5 | |
| D11 (MOSI) | 23 | |
| D12 (MISO) | 19 | |
| D13 (SCK) | 18 | |
| A0 | 2 | |
| A1 | 4 | |
| A2 | 35 | input only |
| A3 | 34 | input only |
| A4 | 36 | input only |
| A5 | 39 | input only |

### ⚠️ WS2812B + WiFi : level shifter obligatoire pour les grandes bandes

L'ESP32 sort sa data en 3.3 V, mais les WS2812B veulent un VIH ≥ 0.7 × VDD = 3.5 V. Ça marche en conditions calmes (cf. `Matrix_Scroller` qui s'affiche correctement sans WiFi actif), mais dès que le WiFi devient actif les perturbations EM et le ripple sur l'alim ESP32 grignotent la marge de bruit → flickering massif ("sapin de Noël" : pixels parasites random + texte qui clignote entier).

**Symptôme** : flicker absent avec un sketch sans WiFi, présent dès que WiFi est connecté. Empire avec le nombre de LEDs (constaté à 600 LEDs, mais peut apparaître bien avant).

**Les fixes software ne suffisent pas** : `WiFi.setSleep(false)`, FastLED (RMT ou I2S), bump de priorité loop task — au mieux ça atténue, jamais ça ne résout. Le problème est physique.

**Fix hardware** :
- **Diode 1N4001** en série sur le V+ des LEDs (drop ~0.7 V → VDD ≈ 4.3 V → seuil VIH descend à 3.0 V). Essai à 5 centimes.
- **Level shifter 74AHCT125** (ou 74HCT245) entre GPIO data et DIN du premier pixel. La vraie solution Adafruit. Composant à ~1 €. ✅ **Validé sur la matrice 60×10 du CID** : câblé, flicker totalement résolu y compris WiFi actif.

**Compilation/Upload** :
```bash
./bin/arduino-cli compile --fqbn esp32:esp32:d1_uno32 sketches/D1-R32/<projet>/<projet>.ino
./bin/arduino-cli upload --fqbn esp32:esp32:d1_uno32 --port /dev/ttyUSB0 sketches/D1-R32/<projet>/<projet>.ino
```

**Sketches disponibles** :
- `Web_Server/` - Petit serveur HTTP avec contrôle LED + infos système (uptime, RSSI, IP, MAC, heap)
- `NTP_Clock/` - Horloge NTP affichée sur moniteur série, fuseau Europe/Paris avec heure d'été
- `TFT_Shield_Test/` - Test shield TFT 3.5" (échec attendu : pins RS/CS/RST sur GPIO input-only, voir limitation ci-dessus)
- `Matrix_Scroller/` - Texte défilant sur matrice WS2812B 60×10 (serpentin) avec config web (texte, couleur, luminosité, vitesse, intervalle NTP). WiFi non bloquant : l'affichage démarre sans réseau, et après 15 s sans connexion la carte ouvre le point d'accès `Afficheur-CID` (192.168.4.1) avec portail captif — SSID/mot de passe surchargeables via `AP_SSID`/`AP_PASSWORD` dans `credentials.h`. Nécessite un level shifter 3.3 V → 5 V, en place et validé (voir gotcha ci-dessus)

## XIAO ESP32-S3

Carte Seeed Studio XIAO ESP32S3, version de base (pas la Sense : ni caméra, ni micro, ni microSD). Plusieurs exemplaires en stock.

**MCU** : ESP32-S3R8 (dual-core Xtensa LX7 240 MHz, WiFi, BLE 5, PSRAM 8 MB intégrée, Flash 8 MB). Vérifié avec `esptool flash_id`.

**USB** : USB natif → port `/dev/ttyACM0` (même identifiant `303a:1001` que les autres ESP32-S3, d'où l'intérêt de `flash_id` pour savoir quelle carte est branchée : 8 MB de flash ici, 16 MB sur la JC3248W535C).

**LED utilisateur** : GPIO21 (`LED_BUILTIN`), active à l'état bas.

### ⚠️ Antenne externe obligatoire

La XIAO ESP32S3 **n'a pas d'antenne intégrée** : l'antenne souple fournie se clipse sur le connecteur U.FL au dos de la carte. Sans elle, la carte ne voit pas le réseau, même à côté de la box : `WiFi.status()` reste à 1 (`WL_NO_SSID_AVAIL`), ce qui fait d'abord penser à un mauvais SSID.

**Compilation/Upload** (arduino-cli, pour un sketch `.ino`) :
```bash
./bin/arduino-cli compile --fqbn esp32:esp32:XIAO_ESP32S3 sketches/XIAO-ESP32-S3/<projet>/<projet>.ino
./bin/arduino-cli upload --fqbn esp32:esp32:XIAO_ESP32S3 --port /dev/ttyACM0 sketches/XIAO-ESP32-S3/<projet>/<projet>.ino
```

Les projets PlatformIO (carte `seeed_xiao_esp32s3`, même plateforme pioarduino que la JC3248W535C) :
```bash
cd sketches/XIAO-ESP32-S3/<projet>
~/.platformio/penv/bin/pio run -e xiao -t upload
```

**Sketches disponibles** :
- `DS18B20_MQTT/` - (PlatformIO) Sonde DS18B20 sur D0, sans résistance de tirage (pull-up interne, suffisant pour ~1 m de câble), publiée dans Home Assistant par MQTT Discovery (broker `MQTT_*` de `credentials.h`) : mesure toutes les 10 s, publication à 0,2 °C d'écart ou toutes les 5 min, capteur indisponible après 3 lectures invalides. Logique pure dans `lib/temp_logic/` (24 tests natifs). Boîtier imprimable dans `case/`. Voir son `README.md`

## Circuit Playground Express

Carte Adafruit avec 10 NeoPixels, accéléromètre, micro, capteur de température, speaker et pads capacitifs.

**Pads capacitifs** : A1 à A7 uniquement (A0 = speaker, pas capacitif). Seuil au repos ~200-250, utiliser un calibrage automatique.

**Mapping pads → LEDs** (USB en haut) :
| Pad | LEDs |
|-----|------|
| A7 | 3, 4 |
| A1 | 6, 5 |
| A3 | 8, 9 |
| A4 | 0, 1 |

**Compilation** :
```bash
./bin/arduino-cli compile --fqbn adafruit:samd:adafruit_circuitplayground_m0 sketches/CircuitPlayground-Express/<projet>/<projet>.ino
./bin/arduino-cli upload --fqbn adafruit:samd:adafruit_circuitplayground_m0 --port /dev/ttyACM0 sketches/CircuitPlayground-Express/<projet>/<projet>.ino
```

**Sketches disponibles** :
- `AccelDemo/` - Démo de l'accéléromètre
- `LedDemo/` - Animation arc-en-ciel sur les NeoPixels
- `MicroDemo/` - VU-mètre basique avec le microphone
- `TempDemo/` - Démo du capteur de température
- `Sound_VUMeter/` - VU-mètre avancé avec 3 modes d'affichage et peak hold
- `Simon_Game/` - Jeu de mémoire Simon avec pads capacitifs et sons
- `Touch_Test/` - Test des pads capacitifs (valeurs brutes sur série)
- `IR_Decoder/` - Décodeur de télécommande infrarouge (récepteur IR intégré, IRLib2 de `Adafruit_CircuitPlayground`) : protocole, valeur, adresse/commande NEC, flash NeoPixel, tableau C des codes relevés (bouton gauche). Codes de la télécommande de guirlande dans `sketches/common/WMD-2401-8/`

## NodeMCU

Carte NodeMCU 1.0 (ESP-12E Module) basée sur ESP8266.

**MCU** : ESP8266EX (Xtensa LX106 80/160MHz, WiFi, Flash 4MB)

**Pins utiles** :
- A0 : entrée analogique (0-1V, diviseur interne pour 0-3.3V)
- D1 (GPIO5), D2 (GPIO4) : I2C par défaut
- D5-D8 : SPI

**Compilation** :
```bash
./bin/arduino-cli compile --fqbn esp8266:esp8266:nodemcuv2 sketches/NodeMCU/<projet>/<projet>.ino
./bin/arduino-cli upload --fqbn esp8266:esp8266:nodemcuv2 --port /dev/ttyUSB0 sketches/NodeMCU/<projet>/<projet>.ino
```

**Sketches disponibles** :
- `Servo_Potentiometer/` - Contrôle d'un servo-moteur avec un potentiomètre

## HW-364B

Carte ESP8266 avec écran OLED 0.96" intégré (SSD1306).

**Écran bicolore** : 16 pixels jaunes en haut, reste en bleu.

**Pins OLED (I2C software)** :
- SDA → GPIO14 (D5)
- SCL → GPIO12 (D6)
- Adresse : 0x3C

**Sketches disponibles** :
- `OLED_Demo` - Animation basique, uptime
- `WiFi_Scanner` - Scan des réseaux WiFi avec signal
- `NTP_Clock` - Horloge NTP + configuration web (timezone, format)
- `Mini_Dashboard` - Dashboard interactif web ↔ OLED (sliders, toggles, messages)
- `Bitcoin_Ticker` - Cours du Bitcoin en USD via API CoinGecko (maj toutes les 60s)
- `Zigbee_Monitor` - Affichage des capteurs Zigbee via MQTT (Zigbee2MQTT)
- `Outdoor_Temp/` - (PlatformIO, env `hw364b`) Afficheur de la température extérieure : sonde Zigbee SNZB-02LD lue sur `zigbee2mqtt/temperature_exterieure` (retenu, ~450 octets → `setBufferSize(1024)`), compte MQTT dédié `AFFICHEUR_MQTT_*` dans `credentials.h`. Heure NTP, âge de la mesure, alerte si périmée (> 1 h) ou sonde hors ligne. Logique pure dans `lib/outdoor_logic/` (22 tests natifs). Voir son `README.md`

## JC3248W535C

Carte ESP32-S3 avec écran tactile capacitif 3.5" IPS (320×480). Vendeur : Guition / DIYmalls.

**Documentation** :
- [Manuel PDF officiel](https://device.report/m/83db5d9ce65e7142ed6ae1aebe9697ac3d0c9b10640264803888a4397eddb7b1.pdf)
- [Guide de setup F1ATB](https://f1atb.fr/esp32-s3-3-5-inch-capacitive-touch-ips-display-setup/)
- [Repo NorthernMan54/JC3248W535EN](https://github.com/NorthernMan54/JC3248W535EN) - Base technique utilisée

**MCU** : ESP32-S3-WROOM-1 (dual-core Xtensa LX7 240MHz, WiFi, Bluetooth 5, PSRAM 8MB)

**Écran LCD** (contrôleur AXS15231B, interface QSPI) :
| Signal | GPIO |
|--------|------|
| CS | 45 |
| SCK | 47 |
| SDA0 | 21 |
| SDA1 | 48 |
| SDA2 | 40 |
| SDA3 | 39 |
| TE | 38 |
| Backlight | 1 |

**Tactile** (I2C) :
| Signal | GPIO |
|--------|------|
| SDA | 4 |
| SCL | 8 |
| INT | 3 |

**Audio** (I2S via NS4168) :
| Signal | GPIO |
|--------|------|
| BCK | 42 |
| LRCK | 2 |
| DOUT | 41 |

**Carte SD** (MMC) :
| Signal | GPIO |
|--------|------|
| D0 | 13 |
| CLK | 12 |
| CMD | 11 |

**Batterie ADC** : GPIO5

**Framework** : PlatformIO avec pioarduino (Arduino sur ESP-IDF 5.1).

**Compilation/Upload** :
```bash
cd sketches/JC3248W535C/<projet>
pio run                              # Compiler
pio run -t upload                    # Uploader
pio device monitor                   # Monitor série (terminal interactif uniquement)
```

**Bibliothèques** :
- LVGL 8.4 pour l'interface graphique
- Drivers intégrés : esp_lcd_axs15231b, esp_bsp, esp_lcd_touch

### ⚠️ API PRIM : TLS 1.3 obligatoire (libs recompilées)

Depuis le 26/05/2026, `prim.iledefrance-mobilites.fr` n'accepte plus que
**TLS 1.3**, absent des libs précompilées d'arduino-esp32. Sans les libs
recompilées, tout sketch PRIM échoue avec **`HTTP -1`** (handshake
`protocol_version`) — les autres API en TLS 1.2 continuent de marcher, ce qui
rend le diagnostic trompeur.

Vérifier avant de conclure quoi que ce soit sur un `HTTP -1` :
```bash
grep CONFIG_MBEDTLS_SSL_PROTO_TLS1_3 ~/.platformio/packages/framework-arduinoespressif32-libs/esp32s3/sdkconfig
# attendu : CONFIG_MBEDTLS_SSL_PROTO_TLS1_3=y
```

Un `pio pkg update` réécrase ces libs. Procédure de reconstruction et de
réinstallation : [`sketches/common/PRIM_TLS13_libs.md`](sketches/common/PRIM_TLS13_libs.md).

### ⚠️ Watchdog : le TWDT est déjà initialisé à 5 s par le framework

pioarduino démarre le Task WDT à 5 s (`CONFIG_ESP_TASK_WDT_INIT=y`) : un
`esp_task_wdt_init()` seul renvoie `ESP_ERR_INVALID_STATE` et **laisse 5 s**
(panic sur toute opération bloquante plus longue, ex. connexion TLS). Utiliser
`esp_task_wdt_reconfigure()` (repli sur `esp_task_wdt_init()` si
`ESP_ERR_INVALID_STATE`), puis `esp_task_wdt_add(NULL)`. Corrigé dans
`Claude_Dashboard` et `Transit_Tracker` ; `Train_Tracker`/`Bus_Tracker` (dépréciés)
ont encore l'ancien code.

### ⚠️ WiFi : `WiFi.disconnect()` n'interrompt pas une tentative en échec

Dans arduino-esp32 3.x (pioarduino), `WiFi.disconnect()` **ne fait rien tant
que la station n'est pas connectée** (`if (!connected()) return true;` dans
`STAClass::disconnect()`). Or, après un mauvais mot de passe
(`4WAY_HANDSHAKE_TIMEOUT`), le core relance lui-même `connect()` à chaque
déconnexion : la station reste en connexion et **`WiFi.scanNetworks()` échoue
indéfiniment** (`WIFI_SCAN_FAILED`), même une fois le réseau réparé.

Pour abandonner une tentative (avant un scan ou un changement de réseau),
appeler directement `esp_wifi_disconnect()` (`#include <esp_wifi.h>`) : il
coupe aussi une connexion en cours, avec la raison `ASSOC_LEAVE` que le core ne
relance pas. Le scan qui suit peut encore être refusé un court instant : le
retenter après ~1 s. Corrigé dans `Claude_Dashboard`.

**Sketches disponibles** :
- `TouchTest/` - Test du tactile avec affichage des coordonnées en temps réel
- `System_Monitor/` - Dashboard système avec jauges RAM, PSRAM, uptime
- `WiFi_Scanner/` - Scanner WiFi avec liste tactile et signal coloré
- `Bus_Tracker/` - ⚠️ **DÉPRÉCIÉ** → utiliser `Transit_Tracker/` (qui fait bus + train). Suivi des bus via API PRIM Île-de-France Mobilités
- `Train_Tracker/` - ⚠️ **DÉPRÉCIÉ** → utiliser `Transit_Tracker/` (qui fait bus + train). Prochains départs d'une gare Transilien/RER (ligne, mission, voie, retard) via API PRIM. Gare en dur (STATION_ID dans `main.cpp`, format StopArea PRIM)
- `Transit_Tracker/` - **(recommandé)** Fusion Bus + Train + Météo avec onglets (Foch, Eglise, Ecouen, Meteo). Remplace `Bus_Tracker` et `Train_Tracker`. Type `TYPE_BUS`/`TYPE_TRAIN` dans `stops[]` détermine le MonitoringRef (StopPoint:Q vs StopArea:SP) et les champs parsés (mission/voie/retard pour trains). Météo via Open-Meteo (aucune clé API) : bandeau température permanent dans l'en-tête + onglet dédié (conditions, vent, pluie, min/max, 4 créneaux à +1h/+4h/+7h/+10h). Coordonnées dans `WEATHER_LAT`/`WEATHER_LON` (`main.cpp`), rafraîchissement 15 min. L'onglet de repli dépend de l'heure : départs aux heures de pointe (6h30–9h et 17h–20h, `isRushHour()`), météo le reste du temps. L'écran y revient 2 min après une sélection tactile, et bascule seul à l'entrée/sortie des heures de pointe. Les pictogrammes météo sont dessinés en primitives LVGL (pas de fonte d'icônes météo) et les libellés sont sans accents (Montserrat intégrée = ASCII + `°` uniquement)
- `SD_Browser/` - Explorateur de carte SD avec infos techniques
- `Claude_Dashboard/` - Tableau de bord Claude Code : quotas 5h/7j et sessions (projet, modèle, état travaille/attente/question/permission, outil, contexte) d'un ou plusieurs serveurs distants, reçues via Scaleway IoT Hub (plan Shared, MQTT mTLS, sans retain, heartbeat 20 s). `DASH_MQTT_*` (hôte, Device ID, CA/certificat/clé PEM) dans `credentials.h`, conversion des PEM par `tools/pem2credentials.sh`. Multi-sites : jusqu'à 4 réseaux WiFi (`WIFI_SSID`, puis `WIFI_SSID_2`…`_4`), scan asynchrone, le premier réseau déclaré qui est visible est choisi (ordre = priorité, pas le RSSI) ; un réseau visible mais injoignable 30 s (mot de passe, portail captif) est sauté au scan suivant, et la tournée reprend au premier quand tous ont échoué. Bips NS4168 sur attente/question/permission, écran allumé tant qu'une session est listée (sinon veille après 10 min). Un serveur est retiré dès l'arrêt propre de son agent (message vide) et oublié après 1 h sans nouvelles. Agent serveur Python dans `server/` (hooks + statusline + service systemd --user, installé par `install.sh`). Si le 8883 sortant est filtré (cas d'IF-VL-SEC-P1-PRI), l'agent passe en MQTT sur wss : `transport = "websockets"` et `port = 443` dans `[mqtt]` de `~/.config/claude-dash/config.toml`, même certificat et même Device ID ; l'écran reste en 8883. Version poste de travail : `claude-dash-desktop` (même paquet, fenêtre Tk toujours au premier plan, cloche X à la place des bips) s'affiche par X11 déporté sur MobaXterm depuis un onglet SSH dédié ; device Scaleway dédié abonné seulement (`claude-dashboard-sec-p1` sur IF-VL-SEC-P1-PRI), config `~/.config/claude-dash/desktop.toml`, une seule instance. La logique de `lib/dash_model/` y est portée en Python (`server/claude_dash/model.py`) : reporter toute évolution des deux côtés. Si NTP est filtré (WiFi invités), l'écran prend l'heure dans l'en-tête `Date` d'une requête HTTPS (`TIME_HTTPS_HOST`, `www.google.com` par défaut) 10 s après le WiFi, puis toutes les 6 h ; l'état réseau affiche `Heure : OK (HTTPS, NTP filtre)`. Voir son `README.md`

## ESP32-4848S040

Carte ESP32-S3 avec écran tactile capacitif 4" IPS (480×480) et 3 relais. Fabricant : Guition (JCZN/DIYmalls).

**MCU** : ESP32-S3-WROOM-1U-N16R8 (dual-core Xtensa LX7 240MHz, WiFi, BLE 5, Flash 16MB, PSRAM 8MB OPI)

**USB** : CH340 (pas USB CDC natif) → port `/dev/ttyUSB0`

**Écran LCD** (contrôleur ST7701S, interface RGB 16-bit parallèle + SPI pour init) :
| Signal | GPIO |
|--------|------|
| DE | 18 |
| VSYNC | 17 |
| HSYNC | 16 |
| PCLK | 21 |
| R0-R4 | 11, 12, 13, 14, 0 |
| G0-G5 | 8, 20, 3, 46, 9, 10 |
| B0-B4 | 4, 5, 6, 7, 15 |
| Backlight | 38 |
| SPI CS (init) | 39 |
| SPI SCK (init) | 48 |
| SPI MOSI (init) | 47 |

**Tactile** (GT911, I2C) :
| Signal | GPIO |
|--------|------|
| SDA | 19 |
| SCL | 45 |
| INT | -1 (non connecté) |
| Adresse | 0x5D |

**Relais** (3, partagés avec audio I2S — choisir l'un ou l'autre) :
| Relais | GPIO |
|--------|------|
| Relay 1 | 40 |
| Relay 2 | 2 |
| Relay 3 | 1 |

**Carte SD** (SPI, partagé avec display SPI init) :
| Signal | GPIO |
|--------|------|
| CS | 42 |
| MISO | 41 |
| MOSI | 47 |
| SCK | 48 |

**Framework** : PlatformIO avec pioarduino (Arduino sur ESP-IDF 5.1).

**Bibliothèques** : Arduino_GFX (ST7701S), LVGL 8.4, TAMC_GT911

**Compilation/Upload** :
```bash
cd sketches/ESP32-4848S040/<projet>
pio run                              # Compiler
pio run -t upload                    # Uploader
pio device monitor                   # Monitor série (terminal interactif uniquement)
```

**Sketches disponibles** :
- `Display_Test/` - Test écran ST7701S 480×480 (couleurs, dégradé, texte 4 tailles, formes)
- `System_Dashboard/` - Dashboard système avec jauges RAM/PSRAM, WiFi, contrôle 3 relais tactile
- `HA_Wall_Panel/` - Panneau mural Home Assistant : lumières + 3 relais via MQTT Discovery
- `Bus_Tracker/` - Suivi des bus via API PRIM Île-de-France Mobilités

## ESP32-2432S028

Carte ESP32 avec écran tactile TFT 2.8" (320×240), aussi connue sous le nom "Cheap Yellow Display" (CYD).

**Documentation** :
- [Random Nerd Tutorials - CYD Pinout](https://randomnerdtutorials.com/esp32-cheap-yellow-display-cyd-pinout-esp32-2432s028r/)
- [GitHub witnessmenow/ESP32-Cheap-Yellow-Display](https://github.com/witnessmenow/ESP32-Cheap-Yellow-Display)

**MCU** : ESP32-WROOM-32 (dual-core Xtensa 240MHz, WiFi, Bluetooth 4.2, Flash 4MB)

**Écran LCD** (contrôleur ILI9341, SPI HSPI) :
| Signal | GPIO |
|--------|------|
| MOSI | 13 |
| MISO | 12 |
| SCLK | 14 |
| CS | 15 |
| DC | 2 |
| Backlight | 21 |

**Tactile** (contrôleur XPT2046, SPI VSPI) :
| Signal | GPIO |
|--------|------|
| CLK | 25 |
| MOSI | 32 |
| MISO | 39 |
| CS | 33 |
| IRQ | 36 |

**Carte SD** (SPI) :
| Signal | GPIO |
|--------|------|
| SCK | 18 |
| MOSI | 23 |
| MISO | 19 |
| CS | 5 |

**LED RGB** (active LOW) : R=GPIO4, G=GPIO16, B=GPIO17

**Autres** :
- LDR (capteur lumière) : GPIO34
- Speaker : GPIO26
- Bouton BOOT : GPIO0

**Connecteurs extension** :
- P3 : GPIO35 (input only), GPIO22, GPIO21, GND
- CN1 : GPIO22, GPIO27, 3V3, GND

**Bibliothèques recommandées** :
- TFT_eSPI (écran ILI9341)
- XPT2046_Touchscreen (tactile)

**Configuration TFT_eSPI** : Le fichier `User_Setup.h` doit être copié dans la bibliothèque :
```bash
cp sketches/ESP32-2432S028/User_Setup.h ~/Arduino/libraries/TFT_eSPI/User_Setup.h
```

**Compilation** :
```bash
./bin/arduino-cli compile --fqbn esp32:esp32:esp32 sketches/ESP32-2432S028/<projet>/<projet>.ino
./bin/arduino-cli upload --fqbn esp32:esp32:esp32 --port /dev/ttyUSB0 sketches/ESP32-2432S028/<projet>/<projet>.ino
```

**Sketches disponibles** :
- `Display_Test/` - Test de l'écran TFT avec formes, couleurs et texte
- `Touch_Test/` - Test du tactile avec dessin et palette de couleurs
- `RGB_LED_Test/` - Test de la LED RGB avec défilement et effet arc-en-ciel
- `Buzzer_Test/` - Test du speaker GPIO26 (gamme ascendante + thème Mario Bros en boucle)
- `Sound_Test/` - Comparateur de 6 patterns d'alerte audio (sirène, klaxon, SOS morse, etc.) avec sélection tactile
- `Internet_Monitor/` - Moniteur connexion en cascade (WiFi/Box/Net/DNS) avec alerte sonore et boutons silence tactiles
- `Crypto_Tracker/` - Cours des cryptos avec graphique 7j, navigation tactile, rotation auto
