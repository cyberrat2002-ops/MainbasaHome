/*
 * Graphics.h
 * Created: 15.03.2016 16:08:32
 * Author: Pavel
 */ 

#ifndef GRAPHICS_H_
#define GRAPHICS_H_

// ===== Включаем main.h ПЕРВЫМ (все общие определения оттуда) =====
#include "main.h"

// ===== Графика-специфичные прототипы (дополнительные) =====
void WriteLcdRegAddress(uint16_t addr);
void WriteLcdReg(uint16_t addr, uint16_t data);
uint16_t ReadLcdReg(uint16_t addr);

// Макрос доступа к шрифту из PROGMEM
#ifdef pgm_read_byte
#define FNT(_x) pgm_read_byte(Verdana_font_11 + (_x))
#else
#define FNT(_x) Verdana_font_11[_x]
#endif

// ===== Данные шрифта и инициализации LCD (extern) =====
extern const byte Verdana_font_11[] PROGMEM;
extern const byte _SSD1298[] PROGMEM;

// ===== Вспомогательные функции (если используются) =====
void quicksort(int arr[], int left, int right);
//#define bound(_x,_min,_max) ((_x) < (_min) ? (_min) : (((_x) > (_max)) ? (_max) : (_x)))

#endif /* GRAPHICS_H_ */