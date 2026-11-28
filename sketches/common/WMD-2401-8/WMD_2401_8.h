/*
 * WMD_2401_8.h - Codes de la télécommande IR WMD-2401-8 (guirlande LED)
 *
 * Télécommande infrarouge 24 touches, protocole NEC 32 bits, adresse 0x00F7.
 * Codes relevés avec IR_Decoder sur la Circuit Playground Express.
 *
 * Les valeurs sont au format IRLib2 (bibliothèque Adafruit_CircuitPlayground) :
 *   CircuitPlayground.irSend.send(NEC, WMD_ON, 32);
 *
 * Disposition : voir README.md et telecommande.jpg dans ce dossier.
 * Pour l'utiliser dans un sketch, créer un symlink à chemin absolu :
 *   ln -s /chemin/absolu/vers/sketches/common/WMD-2401-8/WMD_2401_8.h WMD_2401_8.h
 */

#ifndef WMD_2401_8_H
#define WMD_2401_8_H

#include <stdint.h>

// Ligne 1 : luminosité et marche/arrêt
const uint32_t WMD_BRIGHTNESS_DOWN = 0x00F700FF;
const uint32_t WMD_BRIGHTNESS_UP   = 0x00F7807F;
const uint32_t WMD_OFF             = 0x00F740BF;
const uint32_t WMD_ON              = 0x00F7C03F;

// Ligne 2 : couleurs primaires et blanc
const uint32_t WMD_RED             = 0x00F720DF;
const uint32_t WMD_GREEN           = 0x00F7A05F;
const uint32_t WMD_BLUE            = 0x00F7609F;
const uint32_t WMD_WHITE           = 0x00F7E01F;

// Ligne 3 : couleurs intermédiaires
const uint32_t WMD_PURPLE          = 0x00F710EF;
const uint32_t WMD_ORANGE          = 0x00F7906F;
const uint32_t WMD_YELLOW          = 0x00F750AF;
const uint32_t WMD_CYAN            = 0x00F7D02F;

// Ligne 4 : effets
const uint32_t WMD_SPEED_UP        = 0x00F730CF;
const uint32_t WMD_SETTINGS        = 0x00F7B04F;
const uint32_t WMD_SWITCH          = 0x00F7708F;
const uint32_t WMD_MUSIC_UP        = 0x00F7F00F;

// Ligne 5 : effets
const uint32_t WMD_SPEED_DOWN      = 0x00F708F7;
const uint32_t WMD_PALETTE         = 0x00F78877;
const uint32_t WMD_CYCLE           = 0x00F748B7;
const uint32_t WMD_MUSIC_DOWN      = 0x00F7C837;

// Ligne 6 : minuteries et modes
const uint32_t WMD_TIMER_4H        = 0x00F728D7;
const uint32_t WMD_TIMER_8H        = 0x00F7A857;
const uint32_t WMD_MODE1           = 0x00F76897;
const uint32_t WMD_MODE2           = 0x00F7E817;

#endif  // WMD_2401_8_H
