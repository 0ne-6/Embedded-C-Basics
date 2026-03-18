
#include<LPC21xx.h>

#define LED 0xFF 

#define SW (IOPIN0 & (1<<8))			//IOPIN0 reads the actual voltage level, tells whether the pin is high or low 
//i.e., whether the switch is pressed or not, masking extracts only the required pin, otherwise IOPIN0 reads the entire 32-bits 
//when IOPIN0 = low then 0x000 & 0x100, IOPIN0 = high then 0x100 & 0x100 

int main()
{
PINSEL0 = 0x00 ;
IODIR0 |= LED ;			//set the direction to o/p, i.e., make those pins as 1
while(1)
	{
		if(SW==0)
			IOCLR0 = LED ;		//LED ON
		else 
			IOSET0 = LED ;		//LED OFF
	}
}
