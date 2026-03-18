/* Delay Function for millisecond */
#include"header.h"
void delay_ms(unsigned int ms)
{
	T0TCR = 0x02 ;  		//reset the timer0
	T0PR = 14999 ;			//Prescare Register, 1ms tick (15MHz ~ 15000PCLK(T0PC value)), counts clock cycles that must pass before main counter increments by 1 or max value that T0PC can reach
	T0PC = T0TC = 0 ;		//Prescale Counter actually not required as line no 5 automatically resets the timer, which clears the T0TC & T0PC counters
	//T0PC automatically counts PCLK cycles, after T0PC reaches T0PR, T0TC increments by 1 and T0PC rests to 0
	T0TCR = 0x01 ;			//start the timer counter
	while(T0TC<ms) ;		//wait till the required delay is achieved 
	T0TCR = 0x00 ;			//Reset the Timer, i.e., T0PC and T0TC
}

void delay_sec(unsigned int sec)
{
	T0TCR = 0x02 ;
	T0PR = 14999999 ;
	T0TCR = 0x01 ;
	while(T0TC<sec);
	T0TCR = 0x00 ;
}