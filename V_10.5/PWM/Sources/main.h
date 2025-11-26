/*
 * main.h
 *
 *  Created on: Oct 13, 2025
 *      Author: 320277882
 */

#ifndef MAIN_H_
#define MAIN_H_

//#define GPIOD_PDDR		 (*(volatile uint32_t *)0x400FF0D4u)
//#define GPIOD_PSOR         (*(volatile uint32_t *)0x400FF0C4u)
//#define GPIOD_PCOR         (*(volatile uint32_t *)0x400FF0C8u)
//#define GPIOD_PTOR         (*(volatile uint32_t *)0x400FF0CCu)
/* Enable and disable interrupts */

#define enableInterrupts 	asm("CPSIE i")
#define disableInterrupts 	asm("CPSID i")

#define D15_LED_PTC7			(1  << 7)
#define D16_LED_PTC8			(1  << 8)
#define D17_LED_PTC9			(1  << 9)
#define D18_LED_PTC10			(1  << 10)

extern void SystemInit_1khz_PTD6(void);
extern void InitializePWM_1khz_PTD6(void);
extern void SystemInit(void);
extern void Port_Initialize();
extern void InitPorts(void);
extern void SetClock(void);
extern void PWM_start();
extern void PWM_stop();
void enable_irq (int16_t irq);

#endif /* MAIN_H_ */
