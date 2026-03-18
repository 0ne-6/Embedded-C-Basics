#include"header.h"

char b[10] = {0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90} ;

int main()
{
unsigned char i,j,k; 
PINSEL0 = 0x00000000 ;							//make all the pins as GPIO
PINSEL1 = 0x00000000 ;
IODIR0 = seg|seg1|seg2 ; 								//set pin P0.8 to P0.15 as output

	while(1)
	{
		for(i=0;i<=9;i++)
		{
			
			for(j=0;j<=9;j++)
			{			
				IOSET0 = b[i]<<8 ;
				IOSET0 = seg1 ;
				delay_ms(150) ;
				IOCLR0 = seg1 ;				//clear the previous data on the segment 
				delay_ms(10) ;
				IOCLR0 = 0xFF00 ;
			
				IOSET0 = b[j]<<8 ;
				IOSET0 = seg2 ;
				delay_ms(150) ;
				IOCLR0 = seg2 ;
				delay_ms(10) ;
//				for(int k=0;k<255;k++);
//				for(int k=0;k<255;k++);
				IOCLR0 = 0xFF00 ;
		  	}		

			} 

		} 
		 
	}
