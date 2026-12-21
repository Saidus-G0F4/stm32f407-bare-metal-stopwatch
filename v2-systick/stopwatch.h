#ifndef HEADER_A
#define HEADER_A
#include "gpio.h"

#include "stopwatch.h"

typedef enum{
	INACTIV,
	COUNT,
	PAUSE,
	RESET,
} EtatChronoType;

static uint8_t digits[]={0,0,0,0};
static uint8_t afficheurActuel = 0;
static uint32_t tempo ;
static EtatChronoType etatChrono;
static uint16_t imps=0;
static uint8_t situation =0;
static uint16_t miliSec =0;
void init_aff(void);

void aff_off(void);

void afficherChiffre(int afficheur, int valeur);

void Chronos(int nombre);

void init_Systick(void);

void SysTick_Handler(void);

void delay(int nbre);

void setEtatChrono(EtatChronoType etat);

#endif
