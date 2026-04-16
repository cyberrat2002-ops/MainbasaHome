/*
 * main.h
 * Created: 16.03.2016 6:29:09
 * Author: Pavel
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

// ===== Типы данных =====
#ifndef byte
typedef unsigned char byte;
typedef unsigned short ushort;
typedef unsigned long ulong;
#endif
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

// ===== Структуры (перед extern!) =====
struct TouchData { int x; int y; int pressure; };
struct TouchConfig { int x0; int y0; int x1; int y1; };
struct TouchCal3 {
    int x_raw[3], y_raw[3], x_screen[3], y_screen[3];
    uint8_t valid;
};
struct TouchState { struct TouchData last; uint32_t changed; };

// ===== Структура кнопки =====
typedef struct {
    int16_t x, y, w, h;
    const char* text;
    uint16_t color, bgColor, border;
    void (*onPress)(void);
    uint8_t id;
} tButton;

// ===== Глобальные переменные (extern) =====
extern volatile u16 _perfhi, _perf, _powerOffCount;
extern struct TouchConfig _touchConfig;
extern struct TouchState _touchState;
extern struct TouchCal3 _touchCal;
extern tButton g_menuButtons[5];

// ===== Цвета (RGB565) =====
#define TOCOLOR(_r,_g,_b) ((((_r)&0xF8)<<8)|(((_g)&0xFC)<<3)|(((_b)&0xF8)>>3))
#define GRAY(_g) TOCOLOR(_g,_g,_g)
#define RED TOCOLOR(255,0,0)
#define GREEN TOCOLOR(0,255,0)
#define BLUE TOCOLOR(0,0,255)
#define BLACK TOCOLOR(0,0,0)
#define WHITE TOCOLOR(255,255,255)
#define YELLOW TOCOLOR(255,255,0)
#define DARKGRAY GRAY(128)
#define MAGENTA TOCOLOR(255,0,255)
#define CYAN TOCOLOR(0,255,255)

// ===== Утилиты =====
#ifndef abs
#define abs(_x) ((_x)<0?-(_x):(_x))
#endif
#ifndef max
#define max(_a,_b) (((_a)>(_b))?(_a):(_b))
#define min(_a,_b) (((_a)<(_b))?(_a):(_b))
#endif
#define bound(_x,_min,_max) ((_x)<(_min)?(_min):(((_x)>(_max))?(_max):(_x)))

// ===== Порты LCD =====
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

// ===== Макросы управления =====
#define RESET0 cbi(PORTB,2)
#define RESET1 sbi(PORTB,2)
#define DATAOUT DATALDDR=0xFF;DATAHDDR=0xFF
#define DATAIN  DATALDDR=0x00;DATAHDDR=0x00
#define sbi(port,bitnum) port|=_BV(bitnum)
#define cbi(port,bitnum) port&=~_BV(bitnum)

// ===== LCD control macros (ВАЖНО!) =====
#define CS0 cbi(CONTROLPORT,CS)
#define CS1 sbi(CONTROLPORT,CS)
#define RS0 cbi(CONTROLPORT,RS)
#define RS1 sbi(CONTROLPORT,RS)
#define RD0 cbi(CONTROLPORT,RD)
#define RD1 sbi(CONTROLPORT,RD)
#define WR0 cbi(CONTROLPORT,WR)
#define WR1 sbi(CONTROLPORT,WR)

// ===== LCD registers =====
#define LCD_ENTRY_MOD   0x11
#define LCD_RW_GRAM     0x22
#define LCD_GRAM_HOR_AD 0x4E
#define LCD_GRAM_VER_AD 0x4F

// ===== SPI/MMC =====
#define SS 3
#define MOSI 5
#define MISO 6
#define SCK 7
#define SPI_SS_HIGH() PORTB|=_BV(SS)
#define SPI_SS_LOW()  PORTB&=~_BV(SS)
#define MMC_SS_LOW()  PORTB&=~_BV(SS)
#define MMC_SS_HIGH() PORTB|=_BV(SS)
#define BOARD_INIT() PORTB=0xFF;DDRB=~_BV(MISO)

// ===== Прототипы: LCD низкий уровень =====
void WriteLcdRegAddress(uint16_t addr);
void WriteLcdReg(uint16_t addr, uint16_t data);
uint16_t ReadLcdReg(uint16_t addr);
void LCD_Init(void);
void LCD_SetBounds(int x,int y,int width,int height);
void LCD_Fill(int color,u32 count);
void LCD_Blit(const u8* data,u32 count);
void LCD_BlitIndexed(const u8* data,const u8* palette,u32 count);
void LCD_Scroll(int y);
int LCD_Width(void);
int LCD_Height(void);

// ===== Прототипы: Графика =====
void Clear(int color);
void Circle(int cx,int cy,int radius,int color,char fill);
void Rectangle(int x,int y,int width,int height,int color);
void SetPixel(int x,int y,int color);
int DrawChar(int xx,int yy,int c,int color);
int DrawCharDot(int xx,int yy,int c,int color);
int DrawString(const char* s,int len,int x,int y,int color);
int DrawStringLen(const char* s,int x,int y,int color);
int MeasureChar(int c);
int MeasureString(const char* s, int len);
void DotDrawStr(const char* s,int len,int x,int y,int dotColor,u8 erase,int bgColor);
void DotProc(int x,int y,int color);
void DrawNum(int v,int x,int y);  // ← 3 аргумента!
void DrawNumBG(int v, int x, int y, int fgColor, int bgColor);
void DrawText(const char* s,int x,int y);
u16 ToColor(u8 r,u8 g,u8 b);

// ===== Макрос шрифта (был в graphics.h) =====
#ifdef pgm_read_byte
#define FNT(_x) pgm_read_byte(Verdana_font_11 + (_x))
#else
#define FNT(_x) Verdana_font_11[_x]
#endif
extern const byte Verdana_font_11[] PROGMEM;

// ===== Прототипы: Тач (сырые) =====
int ReadX(void);
int ReadY(void);
void ReadZ(int* z1,int* z2);

// ===== Прототипы: Тач (обработанные) =====
u8 TouchOversample(int* xx,int* yy);
u8 GetTouch(struct TouchData* e);
void Touch_Init(void);
void TouchCalibrate(struct TouchConfig* config);

// ===== Прототипы: Калибровка 3 точки =====
void Touch_Init_Cal3(void);
void Touch_Calibrate_3Point(void);
void Touch_ApplyCalibration(struct TouchData* td);
int mapp_3point(int raw,int* raw_pts,int* screen_pts,int range);

// ===== Прототипы: Кнопки =====
void Button_Draw(tButton* btn,uint8_t pressed);
uint8_t Button_HitTest(tButton* btn,int x,int y);
void Menu_Buttons_Create(tButton* menu);
void Menu_DrawAll(tButton* menu,uint8_t count,int8_t pressedIdx);
uint8_t Button_Menu_Handler(tButton* menu,uint8_t count,struct TouchData* td);

// ===== Прототипы: EEPROM / Системные =====
int Storage_Read(int key,int len,void* data);
int Storage_Write(int key,int len,void* data);
void Init(void);
void Timer_Init(void);
ulong GetPerfCounter(void);
ulong GetTicks(void);
void CalibrateTouch(void);
void quicksort(int arr[],int left,int right);

#endif /* MAIN_H_ */