#include <Adafruit_NeoPixel.h>

#define PIN_HALL   2
#define PIN_LED    6
#define NB_LEDS    20

Adafruit_NeoPixel strip(NB_LEDS, PIN_LED, NEO_GRB + NEO_KHZ800);

bool aimantDetecte = false;
bool etatPrecedent = false;

void setup() {
  pinMode(PIN_HALL, INPUT);

  Serial.begin(9600);
  Serial.println("Test capteur Hall A3144 + LM393");

  strip.begin();
  strip.show();
}

void loop() {
  int etatBrut = digitalRead(PIN_HALL);

  // Affichage brut (optionnel, peut spammer)
  Serial.print("Etat brut capteur: ");
  Serial.println(etatBrut);

  // LOW = aimant détecté (à vérifier selon ton module)
  aimantDetecte = (etatBrut == LOW);

if (aimantDetecte != etatPrecedent) {
  etatPrecedent = aimantDetecte;

  if (aimantDetecte) {
    Serial.println(">>> AIMANT DETECTE");
    animationChenille(true, 50);   // allumage progressif
  } else {
    Serial.println(">>> AIMANT RETIRE");
    animationChenille(false, 50);  // extinction progressive
  }
}

  delay(200); // ralentit l'affichage série
}

void allumerRuban(uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < NB_LEDS; i++) {
    strip.setPixelColor(i, strip.Color(r, g, b));
  }
  strip.show();
}

void eteindreRuban() {
  for (int i = 0; i < NB_LEDS; i++) {
    strip.setPixelColor(i, 0);
  }
  strip.show();
}

void animationChenille(bool allumer, int delaiMs) {
  if (allumer) {
    // Allume une LED après l'autre
    for (int i = 0; i < NB_LEDS; i++) {
      strip.setPixelColor(i, strip.Color(0, 150, 0)); // vert
      strip.show();
      delay(delaiMs);
    }
  } else {
    // Éteint une LED après l'autre (dans le même sens)
    for (int i = 0; i < NB_LEDS; i++) {
      strip.setPixelColor(i, 0);
      strip.show();
      delay(delaiMs);
    }
  }
}