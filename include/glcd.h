#ifndef _GLCD_H_
#define _GLCD_H_

#include "headers.h"


extern void InitGLCD(void);
extern void CmdGLCD(u8); 
extern void CharGLCD(u8 page, u8 hposi,u8 ch);
extern void WriteGLCD(u8);
extern void StrGLCD(u8 page, u8 hposi,int,s8 *);
extern void ChipSelect(u8);
extern void GLCD_Fill_Screen(u8);
extern void IntGLCD(u8 page, u8 hposi,int, s32 num);
extern void FloatGLCD(u8 page, u8 hposi,int,f32 val,u8);
extern s8 *itoa(u32 num);
extern void ShowImage(u32 );
extern void ShowImage_PSPK(void);
extern void GLCD_Fill_Line(u8,int);

#endif


