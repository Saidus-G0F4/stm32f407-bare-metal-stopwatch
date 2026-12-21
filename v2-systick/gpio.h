#ifndef GPIO_A
#define GPIO_A
#include "stm32f407xx.h"
#include <stdint.h>

#define GPIO_MODE_INPUT 00
#define GPIO_MODE_OUTPUT 01
#define GPIO_MODE_ALT 10
#define GPIO_MODE_ANALOG 11

void gpio_mod(GPIO_TypeDef* port, uint8_t pin, uint8_t mode);
void gpio_set(GPIO_TypeDef* port, uint8_t pin);
void gpio_set(GPIO_TypeDef* port, uint8_t pin);
void gpio_reset(GPIO_TypeDef* port, uint8_t);
uint8_t gpio_read(GPIO_TypeDef * port, uint8_t pin);
void gpio_write(GPIO_TypeDef * port, uint8_t pin, uint8_t valeur);
void gpio_act(uint16_t mask);
void gpio_init(void);

#endif
