#include"header.h"

typedef unsigned char u8 ;
typedef unsigned int u16 ;

#define LED 0x0000000F ;
#define R0 (1<<4)
#define R1 (1<<5)
#define R2 (1<<6)
#define R3 (1<<7)
#define C0 (IOPIN0 & (1<<16))
#define C1 (IOPIN0 & (1<<17))
#define C2 (IOPIN0 & (1<<18))
#define C3 (IOPIN0 & (1<<19))

char a[10] = {0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90} ;

u8 keypad[4][4] = {{'1','2','3','4'},
									 {'5','6','7','8'},
									 {'9','A','B','C'},
									 {'+','-','*','/'}} ;

	/*    colscan() -> returns 1 when NO key is pressed  
		                 returns 0 when key is pressed           */
u8 colscan()
{
	if(C0&&C1&&C2&&C3)										
		return(1) ;													// All columns are HIGH
	else
		return(0) ;													// One column became low
}

u8 keyscan()
{
u8 row=0, col=0 ;
IODIR0 |= (R0|R1|R2|R3) ;								//Set Rows = OUTPUT Direction
IOCLR0 = (R0|R1|R2|R3) ;								//Initially LOW => 0

	while(colscan()) ;										//Wait until any column becomes LOW (until a key is pressed)
	
		while(1)
		{
			IOCLR0 = R0 ;											//Make (Row 0)R0 = LOW
			IOSET0 = (R1|R2|R3) ;							//Make other Rows = High
			if(!colscan())										
			{
				row=0 ;													//If column goes LOW -> key is in row 0
				break ;													//You found the row now check which column is Low to know which key pressed hence break and come out of the while and check column conditions
			}
			
			IOCLR0 = R1 ;											//Make (Row 1)R1 = LOW
			IOSET0 = (R0|R2|R3) ;							//Make other Rows = High
			if(!colscan())
			{
				row=1 ;													//If column goes LOW -> key is in row 1
				break ;													//You found the row now check which column is Low to know which key pressed hence break and come out of the while and check column conditions

			}
			
			IOCLR0 = R2 ;											//Make (Row 2)R2 = LOW
			IOSET0 = (R0|R1|R3) ;							//Make other Rows = High
			if(!colscan())
			{
				row=2 ;													//If column goes LOW -> key is in row 2
				break ;													//You found the row now check which column is Low to know which key pressed hence break and come out of the while and check column conditions

			}
			
			IOCLR0 = R3 ;											//Make (Row 3)R3 = LOW
			IOSET0 = (R0|R1|R2) ;							//Make other Rows = High
			if(!colscan())
			{
				row=3 ;													//If column goes LOW -> key is in row 3
				break ;													//You found the row now check which column is Low to know which key pressed hence break and come out of the while and check column conditions

			}
		}
		
		if(C0==0)
			col=0;														// Col 0 is low
		else if(C1==0)
			col=1;														// Col 1 is low
		else if(C2==0)
			col=2;														// Col 2 is low
		else if(C3==0)
			col=3;														// Col 3 is low
		
																				/*		Key is pressed
																							Column becomes LOW
																							colscan() returns 0
																							!colscan() = 1
																							Loop runs       
																				*/
	while(!colscan()) ;										// wait until the key is released so that one key press is detected only once, without this -> the MCU continuously prints the same key multiple times until the switch is released 
																				/*		User releases the key 
																							Column goes HIGH
																							colscan() returns 1
																							!colscan() = 0
																							Loop exits
																				*/
	return keypad[row][col] ;
	}

	
u8 key ;
															
int main()
{
PINSEL0 |= 0x00000000 ;
PINSEL1 |= 0x00000000 ;
	
IODIR0 |= LED ;
IODIR0 |= (R0|R1|R2|R3);     // rows output
IODIR0 &= ~((1<<16)|(1<<17)|(1<<18)|(1<<19)); // columns input
	
while(1)
{
	u8 key = keyscan() ;
	IOCLR0 = LED;
  IOSET0 = key & 0x0F;   // show lower 4 bits
}
}