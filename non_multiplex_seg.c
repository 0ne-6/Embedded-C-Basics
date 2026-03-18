#include"header.h"

#define seg 0x0000ff00					// set pin P0.8 to P0.15 as 7 segments/LEDs

char a[10] = {0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90} ;

int main()
{
unsigned char i; 
PINSEL0 = 0x00000000 ;							//make all the pins as GPIO

IODIR0 = seg ; 								//set pin P0.8 to P0.15 as output

	while(1)
	{
		for(i=0;i<10;i++)
		{
			IOSET0 = a[i]<<8 ;
			delay_ms(500) ;
			IOCLR0 = 0xFF00 ;				//clear the previous data on the segment 
		} 
		 
	}
}