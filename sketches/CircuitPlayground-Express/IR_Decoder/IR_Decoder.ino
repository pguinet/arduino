/*
 * IR_Decoder - Circuit Playground Express
 *
 * Décodeur de télécommande infrarouge (protocole NEC et autres protocoles
 * gérés par IRLib2) avec le récepteur IR intégré de la carte.
 *
 * - Chaque touche reçue est affichée sur le port série : protocole,
 *   valeur (à réutiliser telle quelle avec irSend.send()), nombre de bits
 *   et, pour le NEC, découpage en octets avec vérification des compléments.
 * - Les NeoPixels flashent : vert = nouveau code, cyan = code déjà vu,
 *   bleu = répétition (touche maintenue), rouge = signal non décodé.
 * - Les codes distincts sont mémorisés (jusqu'à MAX_CODES).
 *   Bouton gauche : affiche la liste sous forme de tableau C prêt à copier.
 *   Bouton droit  : vide la liste.
 * - Les signaux non décodés reçus moins de TAIL_IGNORE_MS après une trame
 *   valide (fin de trame de répétition) sont ignorés.
 *
 * Codes relevés : sketches/common/WMD-2401-8/ (télécommande de guirlande).
 *
 * Moniteur série à 115200 bauds.
 *
 * Board: Adafruit Circuit Playground Express
 * FQBN: adafruit:samd:adafruit_circuitplayground_m0
 *
 * @dependencies Adafruit_CircuitPlayground
 */

#include <Adafruit_CircuitPlayground.h>

#if !defined(ARDUINO_SAMD_CIRCUITPLAYGROUND_EXPRESS)
#error "Le récepteur IR n'existe que sur la Circuit Playground Express"
#endif

const uint8_t MAX_CODES = 48;
const uint16_t FLASH_MS = 150;
const uint16_t DEBOUNCE_MS = 50;
// Un signal non décodé reçu peu après une trame valide est en général la
// trame de répétition attrapée en cours de route (le récepteur redémarre
// après l'affichage) : on l'ignore pour ne pas encombrer le moniteur.
const uint16_t TAIL_IGNORE_MS = 200;

struct Code {
  uint8_t protocol;
  uint8_t bits;
  uint32_t value;
};

Code codes[MAX_CODES];
uint8_t codeCount = 0;

uint32_t flashUntil = 0;
uint32_t lastValidMs = 0;
bool haveValid = false;
bool lastWasRepeat = false;
bool leftWasPressed = false;
bool rightWasPressed = false;

// ---------------------------------------------------------------------------
// Affichage

void printHex(uint32_t v, uint8_t digits) {
  char buf[11];
  snprintf(buf, sizeof(buf), "0x%0*lX", digits, (unsigned long)v);
  Serial.print(buf);
}

void flash(uint8_t r, uint8_t g, uint8_t b) {
  for (uint8_t i = 0; i < 10; i++) {
    CircuitPlayground.setPixelColor(i, r, g, b);
  }
  flashUntil = millis() + FLASH_MS;
}

// NEC tel que décodé par IRLib2 : 32 bits, octets [A][~A][C][~C] (ou une
// adresse étendue sur 16 bits si le 2e octet n'est pas le complément du 1er).
void printNecDetails(uint32_t v) {
  uint8_t b3 = v >> 24;
  uint8_t b2 = v >> 16;
  uint8_t b1 = v >> 8;
  uint8_t b0 = v;

  Serial.print(F("  adresse  : "));
  if ((uint8_t)~b3 == b2) {
    printHex(b3, 2);
    Serial.println(F(" (8 bits, complément OK)"));
  } else {
    printHex((uint16_t)(v >> 16), 4);
    Serial.println(F(" (16 bits, NEC étendu)"));
  }

  Serial.print(F("  commande : "));
  printHex(b1, 2);
  Serial.println((uint8_t)~b1 == b0 ? F(" (complément OK)")
                                    : F(" (complément INVALIDE)"));
}

void printTable() {
  Serial.println();
  Serial.print(F("// "));
  Serial.print(codeCount);
  Serial.println(F(" code(s) relevé(s), dans l'ordre de réception"));
  Serial.println(F("const uint32_t IR_CODES[] = {"));
  for (uint8_t i = 0; i < codeCount; i++) {
    Serial.print(F("  "));
    printHex(codes[i].value, 8);
    Serial.print(F(",  // #"));
    Serial.print(i + 1);
    Serial.print(' ');
    Serial.print(Pnames(codes[i].protocol));
    Serial.print(F(", "));
    Serial.print(codes[i].bits);
    Serial.println(F(" bits"));
  }
  Serial.println(F("};"));
  Serial.println();
}

// ---------------------------------------------------------------------------
// Mémorisation

// Renvoie le numéro (1..n) du code s'il est connu, 0 sinon.
uint8_t findCode(uint8_t protocol, uint32_t value) {
  for (uint8_t i = 0; i < codeCount; i++) {
    if (codes[i].protocol == protocol && codes[i].value == value) {
      return i + 1;
    }
  }
  return 0;
}

// Renvoie le numéro attribué, 0 si la liste est pleine.
uint8_t addCode(uint8_t protocol, uint8_t bits, uint32_t value) {
  if (codeCount >= MAX_CODES) return 0;
  codes[codeCount] = {protocol, bits, value};
  return ++codeCount;
}

// ---------------------------------------------------------------------------
// Réception

void handleSignal() {
  IRdecode &dec = CircuitPlayground.irDecoder;

  uint32_t now = millis();

  if (!dec.decode()) {
    if (haveValid && now - lastValidMs < TAIL_IGNORE_MS) return;
    lastWasRepeat = false;
    Serial.println(F("? Signal non décodé (protocole inconnu ou bruit)"));
    flash(40, 0, 0);
    return;
  }
  haveValid = true;
  lastValidMs = now;

  if (dec.value == REPEAT_CODE) {
    // Une seule ligne par série de répétitions, pour ne pas inonder le moniteur.
    if (!lastWasRepeat) Serial.println(F("  ... répétition (touche maintenue)"));
    lastWasRepeat = true;
    flash(0, 0, 40);
    return;
  }
  lastWasRepeat = false;

  uint8_t num = findCode(dec.protocolNum, dec.value);
  bool isNew = (num == 0);
  if (isNew) num = addCode(dec.protocolNum, dec.bits, dec.value);

  Serial.print(isNew ? F("NOUVEAU ") : F("connu   "));
  if (num) {
    Serial.print('#');
    Serial.print(num);
  } else {
    Serial.print(F("(liste pleine)"));
  }
  Serial.print(F("  "));
  Serial.print(Pnames(dec.protocolNum));
  Serial.print(F("  valeur "));
  printHex(dec.value, 8);
  Serial.print(F("  "));
  Serial.print(dec.bits);
  Serial.println(F(" bits"));

  if (dec.protocolNum == NEC && dec.bits == 32) {
    printNecDetails(dec.value);
  }

  if (isNew) {
    flash(0, 40, 0);
  } else {
    flash(0, 30, 30);
  }
}

// ---------------------------------------------------------------------------
// Boutons

// Détection de front montant avec anti-rebond simple.
bool pressed(bool now, bool &was) {
  bool edge = now && !was;
  was = now;
  if (edge) delay(DEBOUNCE_MS);
  return edge;
}

void handleButtons() {
  if (pressed(CircuitPlayground.leftButton(), leftWasPressed)) {
    printTable();
  }
  if (pressed(CircuitPlayground.rightButton(), rightWasPressed)) {
    codeCount = 0;
    Serial.println(F("Liste des codes vidée."));
    flash(30, 20, 0);
  }
}

// ---------------------------------------------------------------------------

void setup() {
  CircuitPlayground.begin();
  CircuitPlayground.setBrightness(30);
  CircuitPlayground.clearPixels();

  Serial.begin(115200);
  uint32_t start = millis();
  while (!Serial && millis() - start < 3000) delay(10);

  CircuitPlayground.irReceiver.enableIRIn();

  Serial.println(F("IR_Decoder - Circuit Playground Express"));
  Serial.println(F("Vise le récepteur IR (à côté du bouton reset) et appuie sur les touches."));
  Serial.println(F("Bouton gauche : liste des codes | Bouton droit : vider la liste"));
  Serial.println();
}

void loop() {
  if (CircuitPlayground.irReceiver.getResults()) {
    handleSignal();
    CircuitPlayground.irReceiver.enableIRIn();
  }

  handleButtons();

  if (flashUntil && (int32_t)(millis() - flashUntil) >= 0) {
    CircuitPlayground.clearPixels();
    flashUntil = 0;
  }
}
