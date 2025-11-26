/*
 * timer.c
 *
 *  Created on: Oct 14, 2025
 *      Author: 320277882
 */


#include "MK10D10.h"


/**************************************************************************/
/*                                                                        */
/*   V A R I A B L E S                                                    */
/*                                                                        */
/**************************************************************************/
static unsigned int time1ms;

/**************************************************************************/
/*                                                                        */
/*   F U N C T I O N S                                                    */
/*                                                                        */
/**************************************************************************/
/**************************************************************************/
/*                                                                        */
/*   Function:       TimerInit                                            */
/*                                                                        */
/*   Description:    Timer initialization                                 */
/*                                                                        */
/*   Parameter:      unsigned long - CPU clock frequency                  */
/*                   unsigned int - minimum number of timer ticks per     */
/*                                  millisecond                           */
/*                                                                        */
/*   Returns:        void                                                 */
/*                                                                        */
/**************************************************************************/
void TimerInit(void)
{
	time1ms     = 0x5DBE; 						// number of ticks in 1 ms when PIT runs at 24MHz
    
	SIM_SCGC6  	|= SIM_SCGC6_PIT_MASK;			// enable clock to PIT module
    PIT_MCR 	 = PIT_MCR_MDIS_MASK;			// disable PIT clock before setting up registers
    
    PIT_LDVAL0 	 = 0xFFFFFFFF; 					// Load value - PIT will cyclically count down from (2^32-1) to 0
    PIT_LDVAL1 	 = 0x00B71717;					// Load value - 500 ms for Blinking of Red Led
    PIT_LDVAL2	 = 0x5DBE;						// Load value - 1 ms for CMS Timer
    
	PIT_MCR    	&= ~PIT_MCR_MDIS_MASK;			// enable clock to PIT module
	PIT_TCTRL0 	|= PIT_TCTRL_TEN_MASK;    		// No Timer interrupt // Enable PIT timer
}

