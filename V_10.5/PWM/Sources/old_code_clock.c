
#include "MK10D10.h"
#include "main.h"

/**************************************************************************/
/*                                                                        */
/*   Function:       SetClock	                                     	  */
/*                                                                        */
/*   Description:    Clock related settings				                  */
/*                                                                        */
/*   Parameter:      void                                                 */
/*                                                                        */
/*   Returns:        void                                                 */
/*                                                                        */
/**************************************************************************/
void SetClock(void)
{
	/***************************************************/
	/* Enable clock gating to ports, SPI module, set   */
	/* divide value for bus clock, flash clock 	       */
	/* The system clock is 48 MHz. Setting the divide  */
	/* value to 2 sets the bus clock to 24 MHz. The    */
	/* divide value of 3 sets the flash clock to 16MHz */
	/***************************************************/
	SIM_CLKDIV1 |= SIM_CLKDIV1_OUTDIV2(1) 	| SIM_CLKDIV1_OUTDIV3(1) | SIM_CLKDIV1_OUTDIV4(3);
	SIM_SCGC5 	|= SIM_SCGC5_PORTA_MASK 	| SIM_SCGC5_PORTB_MASK 	 | SIM_SCGC5_PORTC_MASK
											| SIM_SCGC5_PORTD_MASK 	 | SIM_SCGC5_PORTE_MASK;
	SIM_SOPT1 	|= SIM_SOPT1_OSC32KSEL(2);
	SIM_SOPT2 	|= SIM_SOPT2_PLLFLLSEL_MASK | SIM_SOPT2_FBSL(3);
	SIM_SCGC6 	|= SIM_SCGC6_RTC_MASK		| SIM_SCGC6_SPI0_MASK;

	/***************************************************/
	/* Select the external clock and configure the PLL */
	/***************************************************/

	MCG_C1		|= MCG_C1_FRDIV(2);
	MCG_C1 		&= ~MCG_C1_IREFS_MASK;

	MCG_C2 		|= MCG_C2_RANGE0(1) 		| MCG_C2_HGO0_MASK 		| MCG_C2_EREFS0_MASK;
	MCG_C2 		&= ~MCG_C2_LOCRE0_MASK;

	MCG_C3 		 = MCG_C3_SCTRIM_MASK;
	MCG_C4 		|= MCG_C4_FCTRIM(0xFu);
	MCG_C5 		|= MCG_C5_PRDIV0(1);
	MCG_C6 		|= MCG_C6_PLLS_MASK;

	MCG_S 		|= MCG_S_LOCK0_MASK 		| MCG_S_PLLST_MASK 		| MCG_S_CLKST(3)
											| MCG_S_OSCINIT0_MASK;
	MCG_S 		&= ~ MCG_S_IREFST_MASK;

	MCG_SC 		|= MCG_SC_ATMS_MASK;
	MCG_SC 		&= ~MCG_SC_FCRDIV_MASK;

	MCG_ATCVH	 = MCG_ATCVH_ATCVH(0x1Fu);
	MCG_ATCVL	 = MCG_ATCVL_ATCVL(0x80u);

	/***************************************************/
	/* Enable the external reference clock			   */
	/***************************************************/

	OSC_CR 		|= OSC_CR_ERCLKEN_MASK 		| OSC_CR_EREFSTEN_MASK;
}

/**************************************************************************/
/*                                                                        */
/*   F U N C T I O N S                                                    */
/*                                                                        */
/**************************************************************************/
/**************************************************************************/
/*                                                                        */
/*   Function:       InitPorts                                            */
/*                                                                        */
/*   Description:    Initialize the ports		                          */
/*                                                                        */
/*   Parameter:      void                                                 */
/*                                                                        */
/*   Returns:        void                                                 */
/*                                                                        */
/**************************************************************************/
void InitPorts(void)
{
//	/***********/
//	/* Port A */
//	/***********/
//
//	PORTA_PCR25 	= (0|PORT_PCR_MUX(1)|PORT_PCR_PE_MASK|PORT_PCR_PS_MASK);	// config1
//	PORTA_PCR29	 	= (0|PORT_PCR_MUX(1)|PORT_PCR_PE_MASK|PORT_PCR_PS_MASK);	// service2
//
//	// Set Data Direction Register for Port A
//	GPIOA_PDDR 		= GPIO_PDDR_PDD((0  << 25) | (0  << 29));
//
//	/***********/
//	/* Port B */
//	/***********/
//
//	PORTB_PCR9  	= (0|PORT_PCR_MUX(1)|PORT_PCR_PE_MASK|PORT_PCR_PS_MASK);	// CAN0
//	PORTB_PCR10  	= (0|PORT_PCR_MUX(1)|PORT_PCR_PE_MASK|PORT_PCR_PS_MASK);	// CAN1
//	PORTB_PCR11  	= (0|PORT_PCR_MUX(1)|PORT_PCR_PE_MASK|PORT_PCR_PS_MASK);	// CAN2
//
//	PORTB_PCR18 	= PORT_PCR_MUX(2) | PORT_PCR_PE_MASK | PORT_PCR_PS_MASK; 	// TXD_CAN_TILT flexCAN0
//	PORTB_PCR19 	= PORT_PCR_MUX(2) | PORT_PCR_PE_MASK | PORT_PCR_PS_MASK; 	// RXD_CAN_TILT flexCAN0
//
//	// Set Data Direction Register for Port B
//
//	//GPIOB_PDDR		= GPIO_PDDR_PDD (DIR_MASK_PB_BIT_9  | DIR_MASK_PB_BIT_10 	| DIR_MASK_PB_BIT_11);
//
//	/***********/
//	/* Port C */
//	/***********/
//	PORTC_PCR7  	= (0|PORT_PCR_MUX(1));										// SERVICE_LED
//	PORTC_PCR8 	  	= (0|PORT_PCR_MUX(1));										// SELFTEST_LED
//	PORTC_PCR9 	 	= (0|PORT_PCR_MUX(1));										// CAN_VERT_LED
//	PORTC_PCR10 	= (0|PORT_PCR_MUX(1));										// CAN_TILT_LED
//	PORTC_PCR11 	= (0|PORT_PCR_MUX(1));										// CTRL_READY_LED
//	PORTC_PCR16 	= PORT_PCR_MUX(2) | PORT_PCR_PE_MASK | PORT_PCR_PS_MASK; 	// RXD_CAN_VERT flexCAN1
//	PORTC_PCR17 	= PORT_PCR_MUX(2) | PORT_PCR_PE_MASK | PORT_PCR_PS_MASK; 	// TXD_CAN_VERT flexCAN1
//
//	// Set Data Direction Register for Port C
//	GPIOC_PDDR 		= GPIO_PDDR_PDD(7 	| 8
//							 	  | 9 	| 10
//							 	  | 11);
//
//	GPIOC_PDOR &= ~(1 << 10);										// Keep CAN_TILT_LED always off
//
//	/***********/
//	/* Port E  */
//	/***********/
//	PORTE_PCR16	= (0|PORT_PCR_MUX(2));										// Output SPI CS
//	PORTE_PCR17	= (0|PORT_PCR_MUX(2));										// Output SPI SCLK
//	PORTE_PCR18	= (0|PORT_PCR_MUX(2));										// Output SPI MOSI
//	PORTE_PCR19 = (0|PORT_PCR_MUX(2));										// Input SPI MISO
	
	Port_Initialize();
	
	GPIOD_PCOR = (1 << 9);   // PTD9   en_vert_bf
	//GPIOD_PTOR = (1 << 12);  // PTD12  dir_tilt_bf
	GPIOD_PCOR = (1 << 13);  // PTD13  en_tilt_bf
}
