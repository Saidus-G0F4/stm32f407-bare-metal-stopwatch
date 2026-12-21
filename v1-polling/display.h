
#ifndef AFFICHEUR
#define AFFICHEUR
#include "gpio.h"

// Structure pour représenter les configurations des segments pour chaque chiffre
typedef struct {
    uint8_t segments; // Les segments à activer pour afficher le chiffre
} DigitConfig;

// Tableau contenant les configurations des segments pour chaque chiffre (0 à 9)
extern DigitConfig digitConfigs[];
extern DigitConfig digitConfig2[];

void afficherChiffre(int afficheur,int chiffre);

void affect(uint8_t segments);

void delay(void);

void hold(void);

#endif
