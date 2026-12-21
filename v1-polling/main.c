#include "display.h"

void gpio_init(){
gpio_act(17);
	for (uint8_t i=0; i<12;i++) gpio_mod(GPIOE,i,GPIO_MODE_OUTPUT); // On met les 12 premieres pines en OUTPUT
	// Mettre en mode input la pine 0 du GPIOA 
	gpio_mod(GPIOA,0,GPIO_MODE_INPUT);
	//On met les 8 pines des afficheurs a 1 pour etre eteintes
	for (uint8_t i=0;i<8;i++) gpio_set(GPIOE,i);	
}

int main(){
	gpio_init();
	int dz_sec,u_sec,dm_sec,cent_sec;
	_etat0:
	// Reinitialisation des valeurs 
	 dz_sec = u_sec= dm_sec = cent_sec =0;
	while (1){
		afficherChiffre(1,0);
		afficherChiffre(2,0);
		afficherChiffre(3,0);
		afficherChiffre(4,0);
		if (gpio_read(GPIOA,0)==1) goto _etat1;
		else goto _etat0;
		
	_etat1:
			// Code pour que le chrono marche normalement
			
				// On donne les relations entre les unites 
				cent_sec ++;
				cent_sec %= 10;									          					// if (cent_sec == 10){
				dm_sec +=(cent_sec == 0);									   					// 	cent_sec = 0;
				dm_sec %= 10;																							// 	dm_sec ++;
				u_sec +=(cent_sec==0 && dm_sec==0);											// 	if(dm_sec == 10){
				u_sec %=10;																							// 	dm_sec = 0;
				dz_sec +=(cent_sec==0 && dm_sec==0 && u_sec==0);				// 		u_sec ++;
				dz_sec %=10;																							// 		if(u_sec == 10){
																																// 			u_sec = 0;
																																// 			dz_sec ++;
																																	// 			if(dz_sec == 10) dz_sec =0;
																																								// 	}
																																						// 	}
																																				// }
				
				// Affichage des valeurs 
				afficherChiffre(1,dz_sec);
				afficherChiffre(2,u_sec);
				afficherChiffre(3,dm_sec);
				afficherChiffre(4,cent_sec);
				if (gpio_read(GPIOA,0)==1) goto _etat1;
				else goto _etat2;
		
				_etat2:

				// Code pour que le chrono marche normalement
			
				// On donne les relations entre les unites 
				cent_sec ++;
				cent_sec %= 10;									          					// if (cent_sec == 10){
				dm_sec +=(cent_sec == 0);									   					// 	cent_sec = 0;
				dm_sec %= 10;																							// 	dm_sec ++;
				u_sec +=(cent_sec==0 && dm_sec==0);											// 	if(dm_sec == 10){
				u_sec %=10;																							// 	dm_sec = 0;
				dz_sec +=(cent_sec==0 && dm_sec==0 && u_sec==0);				// 		u_sec ++;
				dz_sec %=10;																							// 		if(u_sec == 10){
																																// 			u_sec = 0;
																																// 			dz_sec ++;
																																	// 			if(dz_sec == 10) dz_sec =0;
																																								// 	}
																																						// 	}
																																				// }
				
				// Affichage des valeurs 
				afficherChiffre(1,dz_sec);
				afficherChiffre(2,u_sec);
				afficherChiffre(3,dm_sec);
				afficherChiffre(4,cent_sec);
				if (gpio_read(GPIOA,0)==0) goto _etat2;
				else goto _etat3;
	
				_etat3:
				afficherChiffre(1,dz_sec);
				afficherChiffre(2,u_sec);
				afficherChiffre(3,dm_sec);
				afficherChiffre(4,cent_sec);
					if (gpio_read(GPIOA,0)==1) goto _etat3;
					else goto _etat4;
					_etat4:
				afficherChiffre(1,dz_sec);
				afficherChiffre(2,u_sec);
				afficherChiffre(3,dm_sec);
				afficherChiffre(4,cent_sec);
					if (gpio_read(GPIOA,0)==0) goto _etat4;
						else goto _etat5;
						_etat5:
						afficherChiffre(1,0);
						afficherChiffre(2,0);
						afficherChiffre(3,0);
						afficherChiffre(4,0);
		if (gpio_read(GPIOA,0)==1) goto _etat5;
		else goto _etat0;

	}
return 0;
}
