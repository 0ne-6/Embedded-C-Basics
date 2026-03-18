/* LED Blinking with Delay and Usage of Volatile Keyword */


#include<LPC21xx.h>
void delay_ms(unsigned int) ;

#define LED (1<<2)   //2nd pin set to for LED

int main()
{
	PINSEL0 = 0x00 ;
	IODIR0 |= LED ;   //set o/p direction for Port 0 pin 2 i.e, P0.2
	
	while(1)
	{
		IOCLR0 = LED ;  //clear P0.2(make P0.2 as 0), LED ON, in Active Low 
		
		delay_ms(500);
		
		IOSET0 = LED ;  //set P0.2(make P0.2 as 1), LED OFF, in Active Low
		
		delay_ms(500) ;
	}
}

 void delay_ms(unsigned int ms)
 {
	volatile unsigned int i ;					//important to declare i as volatile 
	for(; ms>0 ; ms--) 							//formula - loop count = (clock Freq./1000)/cycles_per_iteration, 1sec=1000ms
	for(i=12000 ; i>0 ; i-- );			//12000 because each iteration of the loop takes a little more than 1 clock cyle to execute 			
	//if i not declared as volatile compiler might think this loop is not doing anything as it is a dummy loop and might remove it during Optimization process
 }
