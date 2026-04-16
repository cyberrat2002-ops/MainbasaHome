/*
 * main.h
 *
 * Created: 16.03.2016 6:29:09
 *  Author: Pavel
 */ 


#ifndef MAIN_H_
#define MAIN_H_

#include <inttypes.h>
#include <avr/pgmspace.h>
#include <avr/eeprom.h>
#include <avr/interrupt.h>
#define F_CPU 16000000UL
#include <util/delay.h>
#include <stdio.h>
#include <string.h>

#ifndef byte
typedef unsigned char byte;
typedef unsigned short ushort;
typedef unsigned long ulong;
#endif

#ifndef uchar
typedef unsigned char uchar;
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

u16 _perfhi = 0;
u16 _perf = 0;
u16 _powerOffCount;

struct TouchData
{
    int x;
    int y;
	int pressure;
};



void LCD_Init();
void Clear(int color);
void Circle(int cx, int cy, int radius, int color, char fill);
int DrawChar(int xx, int yy, int c, int color);
int DrawCharDot(int xx, int yy, int c, int color);
int DrawString(const char* s, int len, int x, int y, int color);
int DrawStringLen(const char* s, int x, int y, int color);
void Rectangle(int x, int y, int width, int height, int color);
void DotDrawStr(const char* s, int len, int x, int y, int dotColor, char erase, int bgColor);
void DrawNum(int v, int x, int y);
void DrawText(const char* s, int x, int y);
u8 GetTouch(struct TouchData* e);
void Init();
Storage_Write('T', sizeof(struct TouchConfig), &cfg);

#define TOCOLOR(_r,_g,_b) ((((_r) & 0xF8) << 8) | (((_g) & 0xFC) << 3) | (((_b) & 0xF8) >> 3))
#define GRAY(_g) (TOCOLOR(_g,_g,_g))
#define RED		(TOCOLOR(0xFF,0x00,0x00))
#define GREEN	(TOCOLOR(0x00,0xFF,0x00))
#define BLUE	(TOCOLOR(0x00,0x00,0xFF))
#define BLACK   (TOCOLOR(0x00,0x00,0x00))
#define WHITE   (TOCOLOR(0xFF,0xFF,0xFF))

u16	ToColor(u8 r, u8 g, u8 b); 


#ifndef abs
#define abs(_x) ((_x) < 0 ? -(_x) : (_x))
#endif
#define CONST_PCHAR const prog_char*
#define ROMSTRING(_s) extern const char _s[] PROGMEM

#ifndef max
#define max(_a,_b) (((_a) > (_b)) ? (_a) : (_b))
#define min(_a,_b) (((_a) < (_b)) ? (_a) : (_b))
#endif



//  LCD
#define CONTROLPORT PORTA
#define CONTROLDDR DDRA

#define DATALDDR DDRD
#define DATALPORT PORTD

#define DATAHDDR DDRC
#define DATAHPORT PORTC

#define DATALPIN PIND
#define DATAHPIN PINC

#define CS 6
#define RS 7
#define WR 5
#define RD 4

//  PORTB
//  0 - 
//  1 - 
//  2 - LCD RESET ==============================
//  3 - 
//  4 - 
//  5 - 
//  6 - 
//  7 - 

#define RESET0 cbi(PORTB,2)
#define RESET1 sbi(PORTB,2)


// PORTB pin numbers
//
#define SS    3
#define MOSI  5
#define MISO  6
#define SCK    7

// Macros for setting slave select
#define SPI_SS_HIGH()  PORTB |= _BV(SS)
#define SPI_SS_LOW()   PORTB &= ~_BV(SS)
#define MMCS_START()
#define MMCS_STOP()

#define MMC_SS_LOW()   PORTB &= ~_BV(SS) // Select MMC card
#define MMC_SS_HIGH()  PORTB |= _BV(SS)

// set MISO as input
#define BOARD_INIT() PORTB = 0xFF; DDRB = ~_BV(MISO);




//======================================================================
//======================================================================

//  BOARD1 and BOARD2

#define DATAOUT     DATALDDR = 0xFF;  DATAHDDR = 0xFF; // Output
#define DATAIN      DATALDDR = 0x00;  DATAHDDR = 0x00; // Input

#define sbi(port,bitnum)		port |= _BV(bitnum)
#define cbi(port,bitnum)		port &= ~(_BV(bitnum))

#endif /* MAIN_H_ */