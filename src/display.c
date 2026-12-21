#include "display.h"

DigitConfig digitConfigs[] = {
    {0b11000000}, // 0
    {0b11111001}, // 1
    {0b10100100}, // 2
    {0b10110000}, // 3
    {0b10011001}, // 4
    {0b10010010}, // 5
    {0b10000010}, // 6
    {0b11111000}, // 7
    {0b10000000}, // 8
    {0b10010000}, // 9
};

DigitConfig digitConfig2[] = {
    {0b01000000}, // 0
    {0b01111001}, // 1
    {0b00100100}, // 2
    {0b00110000}, // 3
    {0b00011001}, // 4
    {0b00010010}, // 5
    {0b00000010}, // 6
    {0b01111000}, // 7
    {0b00000000}, // 8
    {0b00010000}, // 9
};

 void delay(){
 for(int i=0 ; i<2000 ; i++);
 }
 

void affect(uint8_t segments){
for(uint8_t i=0;i<8;i++){
						if ((segments & (1<<i))==0) gpio_reset(GPIOE,i);
							else gpio_set(GPIOE,i);
						}
}

 
void afficherChiffre(int afficheur,int chiffre) {
		uint8_t segment = digitConfigs[chiffre].segments;
		uint8_t seg2 = digitConfig2[chiffre].segments;
    switch (afficheur) {
        case 1:
            // Code pour activer/désactiver les broches pour le premier afficheur
						gpio_set(GPIOE,8);
						affect(segment);
						delay();
						gpio_reset(GPIOE,8);
						for (uint8_t i=0;i<8;i++) gpio_set(GPIOE,i); // Desactiver les 8 broches apres leur utilisation
            break;
        case 2:
            // Code pour le deuxième afficheur
						gpio_set(GPIOE,9);
						affect(seg2);
						delay();
						gpio_reset(GPIOE,9);
						for (uint8_t i=0;i<8;i++) gpio_set(GPIOE,i);
            break;
        case 3:
            // Code pour le deuxième afficheur
						gpio_set(GPIOE,10);
						affect(segment);
						delay();
						gpio_reset(GPIOE,10);
						for (uint8_t i=0;i<8;i++) gpio_set(GPIOE,i);
						break;
				        case 4:
            // Code pour le deuxième afficheur
						gpio_set(GPIOE,11);
						affect(segment);
						delay();
						gpio_reset(GPIOE,11);
						for (uint8_t i=0;i<8;i++) gpio_set(GPIOE,i);
						break;		
						
    }
}


void hold(){
for (int i=0;i<100;i++);
}
