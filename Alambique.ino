#include <Adafruit_NeoPixel.h>

#define PIN_HALL   2
#define PIN_LED    6
#define NB_LEDS    20

Adafruit_NeoPixel strip(NB_LEDS, PIN_LED, NEO_GRB + NEO_KHZ800);

bool aimantDetecte = false;
bool etatPrecedent = false;

int nbLedsAllumees = 0;                // combien de LEDs sont actuellement allumées
unsigned long precedentMillis = 0;
int delaiAnimation = 50;               // délai entre chaque LED en ms

void setup() {
  pinMode(PIN_HALL, INPUT);

  Serial.begin(9600);
  Serial.println("Test capteur Hall A3144 + LM393");

  strip.begin();
  strip.show();
}

void loop() {
  lireCapteur();
  gererAnimation(delaiAnimation);
}

void lireCapteur() {
  int etatBrut = digitalRead(PIN_HALL);

  // Adapter ici si ton module est inversé
  aimantDetecte = (etatBrut == LOW);

  if (aimantDetecte != etatPrecedent) {
    etatPrecedent = aimantDetecte;

    if (aimantDetecte) {
      Serial.println(">>> AIMANT DETECTE");
    } else {
      Serial.println(">>> AIMANT RETIRE");
    }
  }
}

void gererAnimation(int delaiMs) {
  unsigned long maintenant = millis();

  if (maintenant - precedentMillis < (unsigned long)delaiMs) {
    return;
  }

  precedentMillis = maintenant;

  if (aimantDetecte) {
    // Allumer une LED de plus
    if (nbLedsAllumees < NB_LEDS) {
      strip.setPixelColor(nbLedsAllumees, strip.Color(0, 150, 0));
      nbLedsAllumees++;
      strip.show();

      Serial.print("Allumage LED : ");
      Serial.println(nbLedsAllumees);
    }
  } else {
    // Eteindre une LED immédiatement dès retrait de l'aimant
    if (nbLedsAllumees > 0) {
      nbLedsAllumees--;
      strip.setPixelColor(nbLedsAllumees, 0);
      strip.show();

      Serial.print("Extinction LED : ");
      Serial.println(nbLedsAllumees);
    }
  }
}