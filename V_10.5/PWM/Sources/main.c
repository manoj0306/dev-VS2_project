#include "MK10D10.h"
#include "main.h"


int main(void)
{
	uint32_t timer_counter = 0;
	uint8_t pwm_start_flag = 0;
	uint8_t gpio_set_flag = 0;
	//enableInterrupts;									// Enabling all interrupts
	//enable_irq(INT_PIT2 - 16);							// Enabling interrupt of PIT2- 1ms CMS timer
	
	//SystemInit_1khz_PTD6();  	 // Initialize System // 1Kz
	//InitializePWM_1khz_PTD6();  // Initialize PWM
//		SystemInit();  // 20Khz
//		Port_Initialize();    //Setup PWM on pins 58, 59, 133, 136
		//PWM_start();
	 SetClock(); // old code
	 InitPorts();

 
    while (1) 
    {
    	timer_counter++;
    	//16ms = 7fff and 30ms = ffff
    	// 32 counts = 7usec
    	// 16 = 3.5usec 
    	// if(timer_counter == 0xfffE) // period = 60 ms
    	if(timer_counter >= 0x1fffC00) // period = 16.3seconds
    	{
    		timer_counter = 0;
    		pwm_start_flag = 1;
    		GPIOC_PTOR = D15_LED_PTC7;   // PTC7 (D15,Yellow Service)
    		GPIOC_PTOR = D16_LED_PTC8;   // PTC8 // toggle (D14,RED Self test)
    		GPIOC_PCOR = D17_LED_PTC9;	 // PTC9 // Clear (D16, Yellow CAN Bus)
    		
    		//GPIOD_PTOR = (1 << 9);   // PTD9   en_vert_bf
    		GPIOD_PTOR = (1 << 12);  // PTD12  dir_tilt_bf
    		//GPIOD_PTOR = (1 << 13);  // PTD13  en_tilt_bf
    		PWM_stop();
    	}
    	if((pwm_start_flag) && (timer_counter == 0xfffe))  // 30ms delay
    	{
    		//gpio_set_flag = 1;
			//timer_counter = 0;
			pwm_start_flag = 0;	
			PWM_start(); //PTD6,PTD7  pwm_tilt_bf , pwm_vert_bf
    		//GPIOD_PSOR = (1 << 8);  // PTD8 dir_vert_bf
    	}
    }
}
