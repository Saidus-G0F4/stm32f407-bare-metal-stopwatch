#include "gpio.h"

void gpio_mod(GPIO_TypeDef* port,uint8_t pin,uint8_t mode){
port->MODER |= (mode <<(2*pin));
}

void gpio_set(GPIO_TypeDef* port, uint8_t pin){
port->BSRR = (1<< pin);
}

void gpio_reset(GPIO_TypeDef* port, uint8_t pin){
port->BSRR = (1<< (16+ pin));
}

uint8_t gpio_read(GPIO_TypeDef* port, uint8_t pin){
	return port->IDR &= ((1<<pin)>>pin);
}

void gpio_write(GPIO_TypeDef* port,uint8_t pin,uint8_t valeur){
if(valeur ==1){//si en a un 1
port->ODR|=(1<<pin);
}else{//si en a un 0
port->ODR&=~(1<<+pin);
}
}

void gpio_act(uint16_t mask ){
RCC->AHB1ENR |= mask;
}
