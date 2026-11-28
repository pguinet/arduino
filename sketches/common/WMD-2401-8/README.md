# Télécommande IR WMD-2401-8

Télécommande infrarouge 24 touches livrée avec une guirlande LED.

![Télécommande WMD-2401-8](telecommande.jpg)

- **Protocole** : NEC 32 bits, porteuse 38 kHz
- **Adresse** : `0x00F7` (NEC étendu sur 16 bits)
- **Touche maintenue** : trame de répétition NEC standard (`REPEAT_CODE` dans IRLib2)

Les 24 codes ont été relevés le 28/11/2026 avec
[`IR_Decoder`](../../CircuitPlayground-Express/IR_Decoder/) sur la Circuit
Playground Express. Ce sont les codes des télécommandes génériques 24 touches
de la famille `0xF7xxxx`.

## Codes

Valeurs au format IRLib2 (bibliothèque `Adafruit_CircuitPlayground`), dans la
disposition de la télécommande :

| Ligne | Col. 1 | Col. 2 | Col. 3 | Col. 4 |
|---|---|---|---|---|
| 1 | luminosité − `0x00F700FF` | luminosité + `0x00F7807F` | OFF `0x00F740BF` | ON `0x00F7C03F` |
| 2 | R `0x00F720DF` | G `0x00F7A05F` | B `0x00F7609F` | W `0x00F7E01F` |
| 3 | violet `0x00F710EF` | orange `0x00F7906F` | jaune `0x00F750AF` | cyan `0x00F7D02F` |
| 4 | vitesse + `0x00F730CF` | réglages `0x00F7B04F` | changement `0x00F7708F` | musique + `0x00F7F00F` |
| 5 | vitesse − `0x00F708F7` | palette `0x00F78877` | cycle `0x00F748B7` | musique − `0x00F7C837` |
| 6 | minuterie 4 h `0x00F728D7` | minuterie 8 h `0x00F7A857` | MODE1 `0x00F76897` | MODE2 `0x00F7E817` |

L'association code ↔ touche suit l'ordre de saisie (ligne par ligne, de gauche
à droite) ; elle reste à confirmer en pilotant la guirlande.

## Utilisation

Les constantes sont dans [`WMD_2401_8.h`](WMD_2401_8.h). Comme pour
`credentials.h`, le lier dans le sketch par un symlink à chemin absolu :

```bash
cd sketches/<Carte>/<Sketch>
ln -s /chemin/absolu/vers/sketches/common/WMD-2401-8/WMD_2401_8.h WMD_2401_8.h
```

Envoi avec la Circuit Playground Express :

```cpp
#include "WMD_2401_8.h"
CircuitPlayground.irSend.send(NEC, WMD_ON, 32);
```

Avec une autre bibliothèque (IRremote, IRremoteESP8266…), l'ordre des bits
peut différer : IRremote 3+ attend par exemple l'adresse et la commande
séparément, en LSB first. Vérifier avec un décodeur avant de réutiliser ces
valeurs telles quelles.
