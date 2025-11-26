#include "MK10D10.h"
#include "main.h"

//#define MCG_C2_RANGE0_MASK 0x30u
//#define MCG_C2_EREFS0_MASK 0x04u
/**************************************************************************/
/*                                                                        */
/*   D E F I N I T I O N S                                                */
/*                                                                        */
/**************************************************************************/
const uint32_t PWM_PERIOD_11_87KHZ = 2048;
const uint32_t PWM_PERIOD_15_62KHZ = 1500;		
const uint32_t PWM_PERIOD_16_97KHZ = 1411;					
const uint32_t PWM_PERIOD_18_02KHZ = 1333;		
const uint32_t PWM_PERIOD_19_05KHZ = 1263;			
const uint32_t PWM_PERIOD_20_16KHZ = 1200;		
const uint32_t PWM_PERIOD_20_96KHZ = 1142;		
const uint32_t PWM_PERIOD_21_92KHZ = 1090;		
const uint32_t PWM_PERIOD_22_98KHZ = 1043;		
const uint32_t PWM_PERIOD_23_75KHZ = 1024;		// cpu @ 24MHz

const uint32_t PWM_DUTY_CYCLE = 2048;


void SystemInit(void)
{
    // Enable Clock to PORTA,PORTD and FTM0
    SIM_SCGC5 |= SIM_SCGC5_PORTA_MASK;  // Enable clock to PORTA
    SIM_SCGC5 |= SIM_SCGC5_PORTD_MASK;  // Enable clock to PORTD
    SIM_SCGC6 |= SIM_SCGC6_FTM0_MASK;   // Enable clock to FTM0
 
    // If a CLK source other than FEI (FLL Engaged Internal) is necessary such as PLL, configure it here.
    // Assume external oscillator with a crystal of 8 MHz is used for PLL setup
 
    // Enable external oscillator
    OSC_CR = OSC_CR_ERCLKEN_MASK;  // Enable External Reference Clock
 
    // Configure MCG for PLL
    //MCG_C2 = MCG_C2_RANGE(1) | MCG_C2_EREFS_MASK; // Set range to high, external crystal
    MCG_C2 =  (MCG_C2_RANGE0_MASK | MCG_C2_EREFS0_MASK); 
    // Select external clock as input to the FLL or PLL (this is usually needed for high precision)
    MCG_C1 = MCG_C1_CLKS(2) | MCG_C1_FRDIV(3);  // External Reference Clock (using 8 MHz crystal)
 
    // Wait for the Reference to switch to the external clock
    while ((MCG_S & MCG_S_OSCINIT0_MASK) == 0) {}
    while ((MCG_S & MCG_S_IREFST_MASK) != 0) {}
    while ((MCG_S & MCG_S_CLKST_MASK) != MCG_S_CLKST(2)) {}
 
    // Configure PLLC
    MCG_C5 = MCG_C5_PRDIV0(3);  // PLL External Reference Divider, divide 8 MHz by 3 = 2.666 MHz
    MCG_C6 = MCG_C6_PLLS_MASK | MCG_C6_VDIV0(24); // Set VDIV0 to 24 for a 48 MHz PLL clock
 
    // Wait for PLL to be locked
    while (!(MCG_S & MCG_S_LOCK0_MASK)) {}
 
    // Switch MCG Control to use PLL as the source
    MCG_C1 &= ~MCG_C1_CLKS_MASK; // Use PLL as the Clock source
 
    // Validate status to confirm the PLL is being used
    while ((MCG_S & MCG_S_CLKST_MASK) != MCG_S_CLKST(3)) {}
 
    // Configure SIM CLK divider
    SIM_CLKDIV1 = SIM_CLKDIV1_OUTDIV1(0) | SIM_CLKDIV1_OUTDIV4(1); // Core clock=48MHz, Bus clock=24MHz
 
    // Now the system is set at 48 MHz core and 24 MHz bus clock
}

void Port_Initialize()
{
	//Enable clock to FTM0 module
	SIM_SCGC6 |= SIM_SCGC6_FTM0_MASK;
	
	//Enable clocks to PORTA and PORTC 
	SIM_SCGC5 |= SIM_SCGC5_PORTA_MASK | SIM_SCGC5_PORTC_MASK |  SIM_SCGC5_PORTD_MASK;;

	//Pin muxing for FTM0
	PORTA_PCR6 = PORT_PCR_MUX(3); // ALT3 for FTM0_CH3 - Pin 58
	PORTA_PCR7 = PORT_PCR_MUX(3); // ALT3 for FTM0_CH4 - Pin 59
	PORTD_PCR6 = PORT_PCR_MUX(4); // ALT4 for FTM0_CH6 - Pin 133
	PORTD_PCR7 = PORT_PCR_MUX(4); // ALT4 for FTM0_CH7 - Pin 136 

	PORTC_PCR7  	= (0|PORT_PCR_MUX(1));										// SERVICE_LED
	PORTC_PCR8 	  	= (0|PORT_PCR_MUX(1));										// SELFTEST_LED
	PORTC_PCR9 	 	= (0|PORT_PCR_MUX(1));										// CAN_VERT_LED
	PORTC_PCR10 	= (0|PORT_PCR_MUX(1));										// CAN_TILT_LED
	PORTC_PCR11 	= (0|PORT_PCR_MUX(1));										// CTRL_READY_LED
	
	 // Port Data Direction Register (GPIOC_PDDR)
	// Set Data Direction Register for Port C
	GPIOC_PDDR 		= GPIO_PDDR_PDD(D15_LED_PTC7 | D16_LED_PTC8 | D17_LED_PTC9);
	
	PORTD_PCR8 = PORT_PCR_MUX(1);  // PTD8 dir_vert_bf
    GPIOD_PDDR |= (1 << 8);        // Port Data Direction Register (GPIOD_PDDR)
    
	PORTD_PCR9 = PORT_PCR_MUX(1);  // PTD9 en_vert_bf
    GPIOD_PDDR |= (1 << 9);
    
	PORTD_PCR12 = PORT_PCR_MUX(1);  // PTD12 dir_tilt_bf
    GPIOD_PDDR |= (1 << 12);
    
    PORTD_PCR13 = PORT_PCR_MUX(1);  // PTD13 en_tilt_bf
    GPIOD_PDDR |= (1 << 13);

}

void PWM_start()
{
	//Disable write protection for FTM
	FTM0_MODE |= FTM_MODE_WPDIS_MASK;
	
	//MOD value = (bus clock/ prescaler * pwm freq ) - 1 = (24000000/(1*20000)) - 1 = 1200 -1 = 1199
	FTM0_MOD = PWM_PERIOD_20_16KHZ;
	
	//Configure edge-aligned PWM 
	FTM0_C3SC = FTM_CnSC_MSB_MASK | FTM_CnSC_ELSB_MASK; // CH3
	FTM0_C4SC = FTM_CnSC_MSB_MASK | FTM_CnSC_ELSB_MASK; // CH4
	FTM0_C6SC = FTM_CnSC_MSB_MASK | FTM_CnSC_ELSB_MASK; // CH6
	FTM0_C7SC = FTM_CnSC_MSB_MASK | FTM_CnSC_ELSB_MASK; // CH7
	
	//Set duty cycle to 50%
	FTM0_C3V = (PWM_PERIOD_20_16KHZ / 2);
	FTM0_C4V = (PWM_PERIOD_20_16KHZ / 2);
	FTM0_C6V = (PWM_PERIOD_20_16KHZ / 2);
	FTM0_C7V = (PWM_PERIOD_20_16KHZ / 2);
	
//	//Set duty cycle to 20%
//	FTM0_C3V = (PWM_PERIOD_20_16KHZ / 5);
//	FTM0_C4V = (PWM_PERIOD_20_16KHZ / 5);
//	FTM0_C6V = (PWM_PERIOD_20_16KHZ / 5);
//	FTM0_C7V = (PWM_PERIOD_20_16KHZ / 5);
	
	//Start FTM0: Bus clock, prescaler = 1
	//FTM0_SC = FTM_SC_CLKS(1) | FTM_SC_PS(0);;;
	FTM0_SC    = FTM_SC_CLKS(1);                           // Clock FTM0 from Bus Clock
}

void PWM_stop(void)
{
    // Stop FTM0 clock (disables PWM generation)
    FTM0_SC &= ~FTM_SC_CLKS_MASK;

    // Disable PWM mode on channels
    FTM0_C3SC &= ~(FTM_CnSC_ELSA_MASK | FTM_CnSC_ELSB_MASK | FTM_CnSC_MSB_MASK | FTM_CnSC_MSA_MASK);
    FTM0_C4SC &= ~(FTM_CnSC_ELSA_MASK | FTM_CnSC_ELSB_MASK | FTM_CnSC_MSB_MASK | FTM_CnSC_MSA_MASK);
    FTM0_C6SC &= ~(FTM_CnSC_ELSA_MASK | FTM_CnSC_ELSB_MASK | FTM_CnSC_MSB_MASK | FTM_CnSC_MSA_MASK);
    FTM0_C7SC &= ~(FTM_CnSC_ELSA_MASK | FTM_CnSC_ELSB_MASK | FTM_CnSC_MSB_MASK | FTM_CnSC_MSA_MASK);

    // Force duty cycle = 0 (safe)
    FTM0_C3V = 0;
    FTM0_C4V = 0;
    FTM0_C6V = 0;
    FTM0_C7V = 0;
}

