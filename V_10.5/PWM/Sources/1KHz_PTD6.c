
#include "MK10D10.h"


void SystemInit_1khz_PTD6(void)
{
    // Enable Clock to PORTA and FTM0
    SIM_SCGC5 |= SIM_SCGC5_PORTD_MASK;  // Enable clock to PORTD
    SIM_SCGC6 |= SIM_SCGC6_FTM0_MASK;   // Enable clock to FTM0
 
    // If a CLK source other than FEI (FLL Engaged Internal) is necessary such as PLL, configure it here.
    // Assume external oscillator with a crystal of 8 MHz is used for PLL setup
 
    // Enable external oscillator
    OSC_CR = OSC_CR_ERCLKEN_MASK;  // Enable External Reference Clock
 
    // Configure MCG for PLL
    MCG_C2 = (MCG_C2_RANGE0_MASK | MCG_C2_EREFS0_MASK); // Set range to high, external crystal
 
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
volatile uint32_t i;
void delay(uint32_t ms)
{
	for(i=0; i<ms * 100000; i++)
	{
		//__asm("NOP");
		//__NOP;
	}
}

void InitializePWM_1khz_PTD6(void)
{
    // Enable clock to FTM0 module
    SIM_SCGC6 |= SIM_SCGC6_FTM0_MASK;
 
//    // Enable clock to PORTA
//    SIM_SCGC5 |= SIM_SCGC5_PORTA_MASK;

    // Enable clock to PORTD
    SIM_SCGC5 |= SIM_SCGC5_PORTD_MASK;
    
    // Disable write protection for FTM
    FTM0_MODE |= FTM_MODE_WPDIS_MASK;
 
    // Calculate MOD value for desired frequency
    // System clock is 48 MHz, prescaler is 128: effective clock is 48MHz / 128 = 375 kHz
    // Desired frequency is 1khz kHz: MOD = (375000 / 19500) - 1 = 18.2308 ~ 18
    FTM0_MOD = 374;  // Set the period corresponding to 1 kHz PWM frequency
    
//    FTM0_MOD = 1263; //TOOK REF FROM BASELINE CODE
 
    // Configure FTM0 for edge-aligned PWM on channel 3 (PTA6 is usually mapped to FTM0_CH3)
    FTM0_C6SC = FTM_CnSC_MSB_MASK | FTM_CnSC_ELSB_MASK;
    
 
    // Set the duty cycle - example: 50%
    FTM0_C6V = 187;  // 50% duty cycle
//    FTM0_C6V = 631; //TOOK REF FROM BASELINE CODE
   
    // Configure FTM0 for edge-aligned PWM on channel 3 (PTA7 is usually mapped to FTM0_CH4)
//    FTM0_C4SC = FTM_CnSC_MSB_MASK | FTM_CnSC_ELSB_MASK;
    
    // Set the duty cycle - example: 50%
//    FTM0_C4V = 9;// 50% duty cycle
 
    // Select the clock source for FTM and set the prescaler
    FTM0_SC = FTM_SC_CLKS(1) | FTM_SC_PS(7);  // System clock, prescaler = 128
 
    // Configure PORTD, pin 6 for FTM0 Channel 3 output (alternate function)
    PORTD_PCR6 = PORT_PCR_MUX(4);  // Set PTD6 to FTM0_CH3 (ALT3) 133 PIN
//    PORTA_PCR7 = PORT_PCR_MUX(3); // SET PTA7 TO 
} 
