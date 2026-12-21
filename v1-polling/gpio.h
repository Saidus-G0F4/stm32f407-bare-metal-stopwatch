#include <stdio.h>
#include "stm32f407xx.h"

#ifndef GPIO_E 
#define GPIO_E

#define GPIO_MODE_INPUT 00
#define GPIO_MODE_OUTPUT 01
#define GPIO_MODE_ALT 10
#define GPIO_MODE_ANALOG 11



void gpio_mod(GPIO_TypeDef* port, uint8_t pin, uint8_t mode);

void gpio_set(GPIO_TypeDef* port, uint8_t pin);

void gpio_set(GPIO_TypeDef* port, uint8_t pin);

void gpio_reset(GPIO_TypeDef* port, uint8_t);

uint8_t gpio_read(GPIO_TypeDef * port, uint8_t pin);

void gpio_act(uint16_t mask);

void gpio_init(void);

#endif
