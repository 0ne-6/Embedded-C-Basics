#include<LPC21xx.h>

void delay_ms(unsigned int) ;
void delay_sec(unsigned int) ;

#define seg 0x0000FF00					// set pin P0.8 to P0.15 as 7 segments/LEDs
#define seg1 (1<<16)					//pin P0.6 for segment 1
#define seg2 (1<<7) 				//pin P0.7 for segment 2