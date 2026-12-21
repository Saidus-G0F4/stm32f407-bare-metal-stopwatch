#include "stopwatch.h"

static uint8_t codeSegment[] = {
		0x40, // 0
    0x79, // 1
    0x24, // 2
    0x30, // 3
    0x19, // 4
    0x12, // 5
    0x02, // 6
    0x78, // 7
    0x00, // 8
    0x10};
static uint8_t pinSegment[] = {0,1,2,3,4,5,6,7};
static uint8_t pinAnode[] = {8,9,10,11};
void init_aff(){
	gpio_act(17);
	for (uint8_t i=0;i<12;i++) gpio_mod(GPIOE,i,GPIO_MODE_OUTPUT);
	for (uint8_t i=0;i<4;i++) gpio_write(GPIOE,pinAnode[i],0);
	for (uint8_t i=0;i<8;i++) gpio_write(GPIOE,pinSegment[i],1);
	gpio_mod(GPIOA,0,GPIO_MODE_INPUT);
}

void aff_off(){
	for (uint8_t i=0;i<4;i++) gpio_write(GPIOE,pinAnode[i],0);
	for (uint8_t i=0;i<8;i++) gpio_write(GPIOE,pinSegment[i],1);
}

void afficherChiffre(int afficheur, int valeur){
	aff_off();
	for(uint8_t i=0;i<8;i++) gpio_write(GPIOE,pinSegment[i],(codeSegment[valeur]>>i)&1);
	gpio_write(GPIOE,pinAnode[afficheur],1);
}

void Chronos(int nombre){
	int quotien = nombre;
	int reste = 0;
	for (int i=3;i>=0;i--){
	reste = quotien % 10;
	quotien /= 10;
	digits[i] = reste;
	}
}

void init_Systick(){
 SysTick->LOAD = 16000 -1;
	SysTick->CTRL |= 7;
	SysTick->VAL = 0;
}	
	
void SysTick_Handler(){
afficherChiffre(afficheurActuel,digits[afficheurActuel]);
	afficheurActuel = (afficheurActuel + 1) % 4; 
	imps++;
	if(imps == 100){
	imps =0;
	situation =(situation + gpio_read(GPIOA,0)) %4;
	}
	switch(situation){
		case 0:	setEtatChrono(INACTIV);
			break;
		case 1:	setEtatChrono(COUNT);
			break;
		case 2:	setEtatChrono(PAUSE);
			break;
		case 3:	setEtatChrono(RESET);
			break;
	}
	switch (etatChrono){
		case INACTIV:
			aff_off();
			break;
		case COUNT:
			miliSec++;
			if (miliSec == 1000){
				miliSec =0;
				digits[3] ++;
				if (digits[3] == 10){
					digits[3] = 0;
					digits[2] ++;
					if (digits[2] == 6){
					digits[2] = 0;
					digits[1] ++;
						if (digits[1] == 10){
					digits[1] = 0;
					digits[0] ++;
							if (digits[0] == 6){
					digits[0] = 0;
										}
									}
								}
							}
						}
			break;
		case PAUSE:
			
			break;
		case RESET:
			for (int i =0;i<4;i++) digits[i] = 0;
			break;
	}

}

	void delay(int nbre){
	tempo = nbre;
		while (tempo>0){}
}

void setEtatChrono(EtatChronoType etat){
etatChrono = etat;
}
