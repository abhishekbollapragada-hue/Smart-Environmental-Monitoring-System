#ifndef _GLCD_DEFINES_H_
#define _GLCD_DEFINES_H_


#define GLCD_DATA 8

#define GLCD_RS 16
#define GLCD_RW 17
#define GLCD_EN 18
#define GLCD_RST 19
#define GLCD_CS1 20
#define GLCD_CS2 21

#define PAGE0 0xB8
#define PAGE1 0xB9
#define PAGE2 0xBA
#define PAGE3 0xBB
#define PAGE4 0xBC
#define PAGE5 0xBD
#define PAGE6 0xBE
#define PAGE7 0xBF

#define COL_ADDR 0x40

#define NONE 0
#define CHIP_1 1
#define CHIP_2 2
#define CHIP_1_2 3

#define CLEAR 0x00
#define FILL  0xFF

#define GLCD_DISPLAY_OFF 0x3E
#define GLCD_DISPLAY_ON 0x3F
#define GLCD_DISPLAY_START_LINE 0xC0

#endif
