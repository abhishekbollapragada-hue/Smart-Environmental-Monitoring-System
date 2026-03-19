#include "headers.h"

#define FOSC      12000000
#define CCCLK  	  5*FOSC
#define PPCLK  	  CCCLK/4
#define PREINT_VAL ((PPCLK/32768)-1)
#define PREFRAC_VAL (PPCLK - ((PREINT_VAL + 1) * 32768))

f32 Temp_v;
u8 Smoke_v;

int main()
{
	
		InitRTC();
		InitGLCD();
		Interrupt_Enable();
		Initkpm();
		Init_Temp();
		Init_Smoke();
		PREINT=PREINT_VAL;
		PREFRAC=PREFRAC_VAL;
		CCR=0x01; 
	
    GLCD_Fill_Screen(CLEAR);
    CmdGLCD(COL_ADDR); 
    ChipSelect(CHIP_1);
	
	
	ShowImage_PSPK();
	StrGLCD(PAGE6,COL_ADDR,0,(S8)"         PSPK     "); 
	StrGLCD(PAGE7,COL_ADDR,0,(S8)"      NITHIN RAJ  "); 
	delay_s(1);
	GLCD_Fill_Screen(0);
	
	GLCD_Fill_Screen(0);
	StrGLCD(PAGE3,COL_ADDR,0,(S8)"  WEATHER MONITORING  "); 
  StrGLCD(PAGE4,COL_ADDR,0,(S8)"  *****  CLOCK *****  "); 
	delay_ms(500);
	GLCD_Fill_Screen(0);
	ShowImage(1);
	delay_ms(200);
	GLCD_Fill_Screen(0);
	
	
	while(1)
	{
    StrGLCD(PAGE0,COL_ADDR,0,(S8)"  WEATHER MONITORING  "); 
    StrGLCD(PAGE1,COL_ADDR,0,(S8)"  *****  CLOCK *****  "); 
		
		Temp_v=Temp();
		
			StrGLCD(PAGE3,COL_ADDR,0,(S8)"TEMPERATURE :"); 
			FloatGLCD(PAGE3,COL_ADDR+15,64,(Temp_v*4),1);   
		
		if(Smoke())
		{
			StrGLCD(PAGE4,COL_ADDR,0,(S8)"SMOKE :            ");
			StrGLCD(PAGE4,COL_ADDR,0,(S8)"SMOKE :      DANGER");   
		}
		else
		{
			StrGLCD(PAGE4,COL_ADDR,0,(S8)"SMOKE :             ");
			StrGLCD(PAGE4,COL_ADDR,0,(S8)"SMOKE :     NO SMOKE");  
		}
		
		TIME_RTC();
		delay_s(1);
	}
}
