/*
 * Graphics.c
 *
 * Created: 15.03.2016 16:07:54
 *  Author: Pavel
 */ 
#include "main.h"      // ? ПЕРВЫМ!
#include "graphics.h"  // ? затем (он уже включает main.h, но это безопасно)

// ===== Определения глобальных переменных (только здесь!) =====
volatile u16 _perfhi = 0;
volatile u16 _perf = 0;
volatile u16 _powerOffCount;
struct TouchConfig _touchConfig;
struct TouchState _touchState;
struct TouchCal3 _touchCal;

// ===== Таблица инициализации SSD1298 (перенесено из .h) =====
const byte _SSD1298[35*3] PROGMEM =
{
	0x28,0x00,0x06,
	0x00,0x00,0x01,
	0x03,0xae,0xa4,
	0x0c,0x00,0x04,
	0x0d,0x00,0x0c,
	0x0e,0x28,0x00,
	0x1e,0x00,0xb5,
	0x01,0x2b,0x3f,
	0x02,0x06,0x00,
	0x10,0x00,0x00,
	0x11,0x68,0x30,
	0x16,0xef,0x1c,
	0x07,0x03,0x33,
	0x0b,0x00,0x00,
	0x0f,0x00,0x00,
	0x41,0x00,0x00,
	0x42,0x00,0x00,
	0x48,0x00,0x00,
	0x49,0x01,0x3f,
	0x4a,0x00,0x00,
	0x4b,0x00,0x00,
	0x30,0x07,0x07,
	0x31,0x02,0x02,
	0x32,0x02,0x04,
	0x33,0x05,0x02,
	0x34,0x05,0x07,
	0x35,0x02,0x04,
	0x36,0x02,0x04,
	0x37,0x05,0x02,
	0x3a,0x03,0x02,
	0x3b,0x03,0x02,
	0x25,0x80,0x00,
	0x26,0x70,0x00,
	0x20,0xb0,0xeb,
	0x27,0x00,0x7c,
};

const byte Verdana_font_11[] PROGMEM = {
	0,   // format
	11,   // fontHeight
	9,   // ascent
	33,   // from
	95,   // count
	59,   // totalWidth/8
	0x00,0x01,0x00,0x04,0x00,0x0B,0x00,0x10,0x00,0x1A,0x00,0x21,0x00,0x22,0x00,0x25,0x00,0x28,0x00,0x2D,0x00,0x34,0x00,0x36,0x00,0x39,0x00,0x3A,0x00,0x3F,0x00,0x44,0x00,0x49,0x00,0x4E,0x00,0x53,0x00,0x59,0x00,0x5E,0x00,0x63,0x00,0x68,0x00,0x6D,0x00,0x72,0x00,0x73,0x00,0x75,0x00,0x7B,0x00,0x82,0x00,
	0x88,0x00,0x8C,0x00,0x94,0x00,0x9A,0x00,0xA0,0x00,0xA7,0x00,0xAE,0x00,0xB3,0x00,0xB8,0x00,0xBF,0x00,0xC5,0x00,0xC8,0x00,0xCC,0x00,0xD2,0x00,0xD7,0x00,0xDE,0x00,0xE4,0x00,0xEB,0x00,0xF0,0x00,0xF7,0x00,0xFD,0x01,0x03,0x01,0x0A,0x01,0x10,0x01,0x16,0x01,0x1F,0x01,0x25,0x01,0x2C,0x01,0x32,0x01,0x35,
	0x01,0x3A,0x01,0x3D,0x01,0x44,0x01,0x4B,0x01,0x4D,0x01,0x52,0x01,0x57,0x01,0x5C,0x01,0x61,0x01,0x66,0x01,0x6A,0x01,0x6F,0x01,0x74,0x01,0x75,0x01,0x78,0x01,0x7D,0x01,0x7E,0x01,0x87,0x01,0x8C,0x01,0x91,0x01,0x96,0x01,0x9B,0x01,0x9F,0x01,0xA3,0x01,0xA7,0x01,0xAC,0x01,0xB1,0x01,0xB8,0x01,0xBD,0x01,
	0xC2,0x01,0xC6,0x01,0xCB,0x01,0xCC,0x01,0xD1,0x01,0xD8,0x01,0xD8,    // Col ends
	0x50,0x04,0x00,0x00,0x4C,0x20,0x00,0x02,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3C,0x38,0x00,0x10,0x20,0x00,0x80,0xC1,0x09,0x84,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x7C,0x00,    // Line 0
	0xD1,0x44,0x62,0x18,0x52,0xA8,0x00,0x02,0xE2,0x39,0xC1,0x7C,0xDF,0x73,0x80,0x00,0x00,0xE3,0xE3,0x3C,0x3D,0xF3,0xFF,0x3D,0x0F,0x78,0x61,0x8F,0x13,0x9E,0x39,0xE3,0xDF,0xE1,0x86,0x23,0x0C,0x1F,0xE4,0x08,0x80,0x08,0x20,0x00,0x81,0x01,0x00,0x84,0x00,0x00,0x00,0x00,0x08,0x00,0x00,0x00,0x00,0x92,0x00,    // Line 1
	0xD1,0x4F,0x92,0x24,0x52,0x70,0x80,0x05,0x1E,0x46,0x23,0x41,0x01,0x8C,0x40,0x00,0x00,0x14,0x13,0x22,0x43,0x0A,0x10,0x43,0x0A,0x18,0xA1,0x8F,0x14,0x51,0x45,0x14,0x22,0x21,0x86,0x23,0x0A,0x20,0x62,0x09,0x40,0x00,0x20,0x00,0x81,0x01,0x00,0x84,0x00,0x00,0x00,0x00,0x08,0x00,0x00,0x00,0x00,0x92,0x00,    // Line 2
	0x87,0xF4,0x94,0x24,0x21,0xA8,0x80,0x05,0x12,0x04,0x25,0x42,0x02,0x8C,0x68,0x60,0x30,0x19,0xD4,0xA2,0x81,0x06,0x10,0x81,0x0A,0x19,0x21,0x56,0x98,0x31,0x83,0x14,0x02,0x21,0x85,0x54,0x91,0x40,0xA2,0x0A,0x20,0x03,0xBC,0xE7,0xBB,0xDF,0xEB,0x8F,0xDD,0xE7,0x79,0xF6,0xFF,0x18,0xC9,0x8C,0x7C,0x92,0x00,    // Line 3
	0x82,0x94,0x64,0x19,0x21,0x20,0x80,0x09,0x12,0x08,0xC9,0x7B,0xC2,0x74,0x69,0x9F,0xCC,0x2A,0x54,0xBE,0x81,0x07,0xFE,0x81,0xFA,0x1A,0x21,0x56,0x98,0x31,0x83,0x13,0x02,0x21,0x49,0x54,0x60,0x81,0x21,0x0C,0x10,0x00,0x63,0x18,0xC5,0x23,0x19,0x96,0x23,0x18,0xC6,0x39,0x09,0x18,0xC9,0x52,0x84,0x92,0x31,    // Line 4
	0x82,0x8E,0x09,0xA5,0x21,0x07,0xF3,0x89,0x12,0x10,0x31,0x06,0x24,0x8B,0xC6,0x00,0x03,0x4A,0x54,0xA1,0x81,0x06,0x10,0x8F,0x0A,0x1E,0x21,0x26,0x58,0x3E,0x83,0xE0,0xC2,0x21,0x49,0x54,0x60,0x82,0x21,0x08,0x00,0x03,0xE3,0x08,0xFD,0x23,0x19,0xA6,0x23,0x18,0xC6,0x31,0x89,0x15,0x55,0x22,0x8B,0x11,0xC9,    // Line 5
	0x8F,0xC5,0x0A,0x62,0x21,0x00,0x80,0x11,0x12,0x20,0x3F,0x86,0x24,0x88,0x41,0x9F,0xCC,0x4A,0x5F,0xE1,0x81,0x06,0x10,0x83,0x0A,0x19,0x21,0x26,0x58,0x30,0x83,0x20,0x22,0x21,0x49,0x54,0x90,0x84,0x20,0x88,0x00,0x04,0x63,0x08,0xC1,0x23,0x19,0xE6,0x23,0x18,0xC6,0x30,0x69,0x15,0x55,0x22,0x90,0x92,0x46,    // Line 6
	0x05,0x05,0x12,0x63,0x21,0x00,0x84,0x51,0x12,0x42,0x21,0x46,0x28,0x88,0xA8,0x60,0x30,0x09,0xA8,0x61,0x43,0x0A,0x10,0x43,0x0A,0x18,0xA1,0x06,0x34,0x50,0x45,0x14,0x22,0x21,0x30,0x89,0x08,0x88,0x20,0x88,0x00,0x04,0x63,0x18,0xC5,0x23,0x19,0x96,0x23,0x18,0xC6,0x30,0x29,0x12,0x22,0x51,0x20,0x92,0x00,    // Line 7
	0x85,0x1E,0x11,0x9C,0x92,0x00,0x84,0x60,0xEF,0xFD,0xC1,0x39,0xC8,0x73,0x28,0x00,0x00,0x44,0x08,0x7E,0x3D,0xF3,0xF0,0x3D,0x0F,0xE8,0x7F,0x06,0x33,0x90,0x39,0x0B,0xC2,0x1E,0x30,0x89,0x08,0x8F,0xE0,0x48,0x00,0x03,0xFC,0xE7,0xB9,0x1F,0x19,0x8E,0x23,0x17,0x79,0xF1,0xC6,0xF2,0x22,0x89,0x3C,0x92,0x00,    // Line 8
	0x00,0x04,0x00,0x00,0x12,0x00,0x04,0x20,0x00,0x00,0x00,0x00,0x00,0x00,0x08,0x00,0x00,0x03,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x08,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x20,0x48,0x00,0x00,0x00,0x00,0x00,0x02,0x01,0x00,0x00,0x00,0x40,0x20,0x00,0x00,0x00,0x01,0x00,0x92,0x00,    // Line 9
	0x00,0x04,0x00,0x00,0x0C,0x00,0x08,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x06,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x38,0x38,0x0F,0xE0,0x00,0x00,0x00,0x1C,0x06,0x00,0x00,0x00,0x40,0x20,0x00,0x00,0x00,0x02,0x00,0x7C,0x00,    // Line 10
};

// ===== Кусочно-линейное преобразование =====
int mapp_3point(int raw, int* raw_pts, int* screen_pts, int range)
{
	// Находим сегмент
	if (raw <= raw_pts[1])
	{
		// Левый/верхний сегмент: [0] ? [1]
		if (raw_pts[1] == raw_pts[0]) return screen_pts[0];
		return screen_pts[0] + (int)((long)(raw - raw_pts[0]) *
		(screen_pts[1] - screen_pts[0]) /
		(raw_pts[1] - raw_pts[0]));
	}
	else
	{
		// Правый/нижний сегмент: [1] ? [2]
		if (raw_pts[2] == raw_pts[1]) return screen_pts[2];
		return screen_pts[1] + (int)((long)(raw - raw_pts[1]) *
		(screen_pts[2] - screen_pts[1]) /
		(raw_pts[2] - raw_pts[1]));
	}
}

// ===== Рисование мишени калибровки =====
static void DrawCalibCross(int x, int y, const char* label)
{
	Clear(WHITE);
	
	// Крест
	Rectangle(x-15, y-2, 30, 4, RED);   // горизонталь
	Rectangle(x-2, y-15, 4, 30, RED);   // вертикаль
	
	// Круги
	Circle(x, y, 12, BLUE, 0);
	Circle(x, y, 6, BLUE, 0);
	Circle(x, y, 2, BLUE, 1);
	
	// Подпись
	if (label)
	DrawStringLen(label, x - 35, y + 25, BLACK);
	
	DrawStringLen("Touch center", 60, 290, DARKGRAY);
}
/*
// ===== Сбор одного сэмпла с медианным фильтром =====
static int GetTouchMedian(int (*ReadAxis)(void), uint8_t count)
{
	int samples[5];
	uint8_t valid = 0;
	
	while (valid < count && valid < 5)
	{
		int val = ReadAxis();
		// Фильтр: только валидные значения АЦП
		if (val >= 0 && val <= 1023)
		samples[valid++] = val;
		_delay_ms(10);
	}
	
	if (valid == 0) return 512;  // fallback
	
	// Сортировка для медианы
	for (uint8_t i = 0; i < valid-1; i++)
	for (uint8_t j = i+1; j < valid; j++)
	if (samples[i] > samples[j])
	{
		int t = samples[i];
		samples[i] = samples[j];
		samples[j] = t;
	}
	
	return samples[valid/2];  // медиана
}
*/
// ===== Полная калибровка по 3 точкам =====
void Touch_Calibrate_3Point(void)
{
	struct TouchData td;
	
	// Точки калибровки на экране
	const int cal_x_screen[3] = {20, 120, 220};
	const int cal_y_screen[3] = {20, 160, 300};
	const char* labels[3] = {"TOP-LEFT", "CENTER", "BOTTOM-RIGHT"};
	
	for (uint8_t i = 0; i < 3; i++)
	{
		DrawCalibCross(cal_x_screen[i], cal_y_screen[i], labels[i]);
		
		uint8_t valid = 0;
		int x_sum[5] = {0}, y_sum[5] = {0};
		
		// Собираем 5 валидных сэмплов
		while (valid < 5)
		{
			if (GetTouch(&td) && td.pressure > 50)
			{
				// Читаем СЫРЫЕ значения (до калибровки!)
				x_sum[valid] = ReadX();
				y_sum[valid] = ReadY();
				valid++;
				_delay_ms(100);  // антидребезг
			}
		}
		
		// Медиана из 5 сэмплов
		// (простая сортировка для 5 элементов)
		for (uint8_t a = 0; a < 4; a++)
		for (uint8_t b = a+1; b < 5; b++)
		{
			if (x_sum[a] > x_sum[b]) { int t=x_sum[a]; x_sum[a]=x_sum[b]; x_sum[b]=t; }
			if (y_sum[a] > y_sum[b]) { int t=y_sum[a]; y_sum[a]=y_sum[b]; y_sum[b]=t; }
		}
		
		_touchCal.x_raw[i] = x_sum[2];  // медиана
		_touchCal.y_raw[i] = y_sum[2];
		_touchCal.x_screen[i] = cal_x_screen[i];
		_touchCal.y_screen[i] = cal_y_screen[i];
	}
	
	// Сохраняем в EEPROM
	_touchCal.valid = 1;
	Storage_Write('K', sizeof(struct TouchCal3), &_touchCal);
	
	// Подтверждение
	Clear(GREEN);
	DrawStringLen("Calibration OK!", 50, 140, BLACK);
	DrawStringLen("Tap to continue", 55, 170, BLACK);
	
	// Ждём касания для продолжения
	while(1) { if (GetTouch(&td) && td.pressure > 50) { _delay_ms(200); break; } }
}

// ===== Инициализация калибровки =====
void Touch_Init_Cal3(void)
{
	_touchCal.valid = 0;
	
	// Пробуем загрузить из EEPROM
	if (Storage_Read('K', sizeof(struct TouchCal3), &_touchCal))
	{
		if (_touchCal.valid == 1)
		return;  // калибровка загружена
	}
	
	// Нет калибровки — запускаем
	Touch_Calibrate_3Point();
}

// ===== Преобразование координат с учётом калибровки =====
void Touch_ApplyCalibration(struct TouchData* td)
{
	if (!_touchCal.valid) return;
	
	// X: piecewise linear
	td->x = mapp_3point(td->x, _touchCal.x_raw, _touchCal.x_screen, 240);
	
	// Y: piecewise linear + ИНВЕРСИЯ (верх=0, низ=320)
	td->y = mapp_3point(td->y, _touchCal.y_raw, _touchCal.y_screen, 320);
	
	// Клиппинг
	if (td->x < 0) td->x = 0;
	if (td->x > 240) td->x = 240;
	if (td->y < 0) td->y = 0;
	if (td->y > 320) td->y = 320;
}

// ===== Модифицированная GetTouch() =====
u8 GetTouch(struct TouchData* e)
{
	e->pressure = TouchOversample(&e->x, &e->y);
	
	// Дебанс (ваш существующий код)
	if ((e->pressure == 0) != (_touchState.last.pressure == 0))
	{
		u32 t = GetPerfCounter();
		if ((t - _touchState.changed) < 10*2000L)
		*e = _touchState.last;
		else
		_touchState.changed = t;
	}
	_touchState.last = *e;
	
	if (e->pressure)
	{
		Touch_ApplyCalibration(e);  // ? применяем калибровку
	}
	
	DATAOUT;
	return e->pressure;
}

int DrawChar(int xx, int yy, int c, int color)
{
	 //byte* f = Verdana_font_11;
    if (c == 32)
        return FNT(1)>>2;  // Space is 1/4 font height (yuk);

    int i = c - FNT(3);
    if (i < 0 || i >= FNT(4)) return 0;

    int src = 0;
	int width = FNT(0);
	int height = FNT(1);
	if (width)
	{
		src = (6*8) + width*i;
	} else {
		int ci = 6 + i * 2;
		width = (FNT(ci) << 8) | FNT(ci + 1);   // simplify
		if (i > 0)
		{
			src = (FNT(ci - 2) << 8) | FNT(ci - 1);
			width -= src;
		}
		src += (6 + 2 * FNT(4)) * 8;    // start of pixels (roll into cols)
	}
    
    //  clip?
    byte mask = 0x80 >> (src & 7);  // Mask at start of line
    int end = (src+width) >> 3;     // number of bytes read
    src >>= 3;
    int makeup = FNT(5) - (end + 1 - src);
    for (byte y = 0; y < (byte)height; y++)
    {
        byte p = FNT(src++);
        byte m = mask;
        for (byte x = 0; x < (byte)width; x++)
        {
            if (p & m)
				Rectangle(x+xx,y+yy,1,1,color);
               //Graphics_::SetPixel(x + xx, y + yy);
            m >>= 1;
            if (m == 0)
            {
                p = FNT(src++);
                if (p == 0 && (width-x) <= 8)   // early out
                    break;
                m = 0x80;
            }
        }
        src += makeup;
    }
    return width;
}





int DrawCharDot(int xx, int yy, int c, int color)
{
	 //byte* f = Verdana_font_11;
    if (c == 32)
        return FNT(1)>>2;  // Space is 1/4 font height (yuk);

    int i = c - FNT(3);
    if (i < 0 || i >= FNT(4)) return 0;

    int src = 0;
	int width = FNT(0);
	int height = FNT(1);
	if (width)
	{
		src = (6*8) + width*i;
	} else {
		int ci = 6 + i * 2;
		width = (FNT(ci) << 8) | FNT(ci + 1);   // simplify
		if (i > 0)
		{
			src = (FNT(ci - 2) << 8) | FNT(ci - 1);
			width -= src;
		}
		src += (6 + 2 * FNT(4)) * 8;    // start of pixels (roll into cols)
	}
    
    //  clip?
    byte mask = 0x80 >> (src & 7);  // Mask at start of line
    int end = (src+width) >> 3;     // number of bytes read
    src >>= 3;
    int makeup = FNT(5) - (end + 1 - src);
    for (byte y = 0; y < (byte)height; y++)
    {
        byte p = FNT(src++);
        byte m = mask;
        for (byte x = 0; x < (byte)width; x++)
        {
            if (p & m)
					DotProc(x+xx,y+yy,color);
               //Graphics_::SetPixel(x + xx, y + yy);
            m >>= 1;
            if (m == 0)
            {
                p = FNT(src++);
                if (p == 0 && (width-x) <= 8)   // early out
                    break;
                m = 0x80;
            }
        }
        src += makeup;
    }
    return width;
}


int MeasureChar(int c)
{
	if (FNT(0))
		return FNT(0);		// monospaced font
    if (c == 32)
        return FNT(1)>>2;  // Space is 1/4 font height (yuk);

    int i = c - FNT(3);
    if (i < 0 || i >= FNT(4)) return 0;

    int ci = 6 + i * 2;
    int width = (FNT(ci) << 8) | FNT(ci + 1);   // simplify
    int src = 0;
    if (i > 0)
    {
        src = (FNT(ci - 2) << 8) | FNT(ci - 1);
        width -= src;
    }
	return width;
}





int Width()
{
	return LCD_Width();
}

int Height()
{
	return LCD_Height();
}

void OpenBounds()
{
	LCD_SetBounds(0,0,LCD_Width(),LCD_Height());
}

void SetBounds(int x, int y, int width, int height)
{
	LCD_SetBounds(x,y,width,height);
}

void Fill(int color, u32 count)
{
	LCD_Fill(color,count);
}

void Blit(const u8* data, u32 count)
{
	LCD_Blit(data,count);
}

void BlitIndexed(const u8* data, const u8* palette, u32 count)
{
	LCD_BlitIndexed(data,palette,count);
}

void Scroll(int y)
{
	LCD_Scroll(y);
}

void Clear(int color)
{
	Rectangle(0,0,Width(),Height(),color);
	Scroll(0);
}


int MeasureString(const char* s, int len)
{
	int x = 0;
	while (len--)
		x += MeasureChar(*s++) + 1;
	return x;
}

int DrawString(const char* s, int len, int x, int y, int color)
{
    for (int i = 0; i < len; i++)
        x += DrawChar(x,y,s[i],color) + 1;
	return x;
}

int DrawStringLen(const char* s, int x, int y, int color)
{
    return DrawString(s,strlen(s),x,y,color);
}


void Rectangle(int x, int y, int width, int height, int color)
{
	// Clip
    int right = x + width;
    int bottom = y + height;
    right = min(right,(int)Width());
    bottom = min(bottom,(int)Height());
    x = max(x,0);
    y = max(y,0);
    width = right - x;
    height = bottom - y;
    if (width <= 0 || height <= 0)
        return;
        
    SetBounds(x,y,width,height);
    Fill(color,(u32)width*height);
}

void Draw4(int cx, int cy, int x, int y, int color)
{
	SetPixel(cx + x, cy + y,color);
	if (x != 0) SetPixel(cx - x, cy + y,color);
	if (y != 0) SetPixel(cx + x, cy - y,color);
	SetPixel(cx - x, cy - y,color);
}

void Draw8(int cx, int cy, int x, int y, int color, u8 fill)
{
	if (fill)
	{
		Rectangle(cx-y,cy-x,y<<1,1,color);
		Rectangle(cx-x,cy-y,x<<1,1,color);
		Rectangle(cx-x,cy+y,x<<1,1,color);
		Rectangle(cx-y,cy+x,y<<1,1,color);
	} else {
		Draw4(cx, cy, x, y, color);
		if (x != y)
			Draw4(cx, cy, y, x, color);
	}
}

//	Octant circle drawing
void Circle(int cx, int cy, int radius, int color, char fill)
{
	int error = -radius;
	int x = radius;
	int y = 0;

//	draws in 4 strips from top down and middle up + reflection about y
	while (x >= y)
	{
		Draw8(cx, cy, x, y,color,fill);
		error += y;
		++y;
		error += y;
		if (error >= 0)
		{
			--x;
			error -= x<<1;
		}
	}
}

void SetPixel(int x, int y, int color)
{
	Rectangle(x,y,1,1,color);
}

int cmp(const byte* d, const char* s)
{
    while (*s)
        if (*d++ != *s++)
            return 0;
    return 1;
}



void LCD_Fill(int color, u32 count32)
{
	u8 a = color >> 8;
	u8 b = color;
    DATAOUT;
    DATAHPORT = a;
    DATALPORT = b;
    
    byte slow = count32 & 0x07;
    if (slow)
    {
        do {
            WR0;
            WR1;
        } while (--slow);
    }
    
    // x8 unrolled
	int count = count32 >> 3;
    if (count)
    {
        byte w1 = CONTROLPORT;
        byte w0 = w1 & ~(1 << WR);
        do {
            CONTROLPORT = w0;
            CONTROLPORT = w1;
            CONTROLPORT = w0;
            CONTROLPORT = w1;
            CONTROLPORT = w0;
            CONTROLPORT = w1;
            CONTROLPORT = w0;
            CONTROLPORT = w1;

            CONTROLPORT = w0;
            CONTROLPORT = w1;
            CONTROLPORT = w0;
            CONTROLPORT = w1;
            CONTROLPORT = w0;
            CONTROLPORT = w1;
            CONTROLPORT = w0;
            CONTROLPORT = w1;
        } while (--count);
    }
}


void LCD_SetBounds(int x, int y, int width, int height)
{
    WriteLcdReg(0x44,((x + width - 1) << 8) | x);   //  Horizontal RAM start and end address
    WriteLcdReg(0x45,y);                            //  Vertical RAM start address
    WriteLcdReg(0x46,y + height-1);                 //  Vertical RAM end address
	WriteLcdReg(LCD_GRAM_HOR_AD,x);  //  GDDRAM X
    WriteLcdReg(LCD_GRAM_VER_AD,y);  //  GDDRAM Y
    WriteLcdRegAddress(LCD_RW_GRAM);
}

void LCD_Scroll(int y)
{
    while (y < 0)
        y += 320;
    while (y >= 320)
        y -= 320;
    WriteLcdReg(0x41,y);
}





int LCD_Width()
{
    return 240;
}

int LCD_Height()
{
    return 320;
}


//	Nasty Dot text drawing hack
#define DOTSCALE 2
//typedef void (*CharProc)(int x, int y, int width, int height, int color);
//int DrawChar(int xx, int yy, int c, CharProc proc);

void DotDrawStr(const char* s, int len, int x, int y, int dotColor, u8 erase, int bgColor)
{
	if (erase)
		Rectangle(x*DOTSCALE*2 - DOTSCALE,y*DOTSCALE*2 - DOTSCALE,len*DOTSCALE*2*7,DOTSCALE*2*10,bgColor);
	for (u8 i = 0; i < len; i++)
		x += DrawCharDot(x,y,s[i],dotColor) + 1;
}


void DotProc(int x, int y, int color)
{
	x *= DOTSCALE*2;
	y *= DOTSCALE*2;
	Circle(x,y,DOTSCALE,color,1);
}


u16 ToColor(u8 r, u8 g, u8 b)
{
	return TOCOLOR(r,g,b);
}


void DrawText(const char* s, int x, int y)
	{
	//	Rectangle(x,y,100,16,0xFFFF);
		DrawStringLen(s,x+2,y+2,0);
	}

void DrawNum(int v, int x, int y)
	{
		char s[16];
		//sprintf(&s,sizeof(buffer),"<percent>d",paperino); 
		sprintf(s,"%u",v);
		DrawText(s,x,y);
	}


void DrawNumBG(int v, int x, int y, int fgColor, int bgColor)
{
	char s[16];
	
	// 1. Формируем строку
	sprintf(s, "%u", v);
	
	// 2. Измеряем ширину текста (чтобы очистить ровно столько, сколько нужно)
	int textWidth = MeasureString(s, strlen(s));
	int textHeight = FNT(1);  // высота шрифта
	
	// 3. Очищаем область под текст (с небольшим запасом по ширине)
	Rectangle(x, y, textWidth + 2, textHeight, bgColor);
	
	// 4. Рисуем текст нужным цветом
	//    DrawStringLen использует цвет из параметра
	DrawStringLen(s, x, y, fgColor);
}




void LCD_Blit(const byte* d, u32 count)
{
    DATAOUT;
    byte w1 = CONTROLPORT;
    byte w0 = w1 & ~(1 << WR);

    byte slow = count & 0x03;
    if (slow)
    {
        do {
            DATAHPORT = d[0];
            DATALPORT = d[1];
            CONTROLPORT = w0;
            CONTROLPORT = w1;
            d+=2;
        } while (--slow);
    }
    
    // x4 unrolled
    count >>= 2;
    if (count)
    {
		int c = count;
        byte w1 = CONTROLPORT;
        byte w0 = w1 & ~(1 << WR);
        do {
            DATAHPORT = d[0];
            DATALPORT = d[1];
            CONTROLPORT = w0;
            CONTROLPORT = w1;
            DATAHPORT = d[2];
            DATALPORT = d[3];
            CONTROLPORT = w0;
            CONTROLPORT = w1;
            DATAHPORT = d[4];
            DATALPORT = d[5];
            CONTROLPORT = w0;
            CONTROLPORT = w1;
            DATAHPORT = d[6];
            DATALPORT = d[7];
            CONTROLPORT = w0;
            CONTROLPORT = w1;
            d += 8;
        } while (--c);
    }
}

void LCD_BlitIndexed(const byte* d, const byte* palette, u32 count32)
{
    byte w1 = CONTROLPORT;
    byte w0 = w1 & ~(1 << WR);
	int count = count32;	// Will never overflow

    // Looks fussy but it attempts to be fast
    while (count)
    {
        byte c = 255;
        if (count < c)
            c = count;
        byte p = d[0];
        byte i = 0;
        do
        {
            const byte* b = palette + p*2;
            DATAHPORT = b[0];
            DATALPORT = b[1];
            byte n;
            do
            {
                CONTROLPORT = w0;
                CONTROLPORT = w1;
                n = d[++i];
            } while (p == n && i < c);
            p = n;
        } while (i < c);
        count -= c;
        d += c;
    }
}


void WriteLcdRegAddress(uint16_t addr)
{
    DATAOUT;
    DATALPORT = (uint8_t)addr; 
    DATAHPORT = (uint8_t)(addr >> 8); // always zero
    CS0;  // Select chip
    RS0;  // A0 address
    WR0;
    WR1;
    RS1;  // Written address
}

void WriteLcdReg(uint16_t addr, uint16_t data)
{
    WriteLcdRegAddress(addr);
    DATALPORT = (uint8_t)data;
    DATAHPORT = (uint8_t)(data >> 8);
    WR0;
    WR1;
    CS1;
    DATAIN;  // Release Data bus
}
            
uint16_t ReadLcdReg(uint16_t addr)
{
    uint16_t result;
    WriteLcdRegAddress(addr);
    DATAIN;  // Release Data bus
    RD0;
    RD0;
    RD0;
    result = DATAHPIN;
    result = (result << 8) | DATALPIN;
    RD1;
    CS1;
    return result;
}




void LCD_Init()
{
    CS1;
    RS1;
    WR1;
    RD1;
    RESET1;
    CONTROLDDR |= _BV(CS) | _BV(RS) | _BV(WR) | _BV(RD);

    CS0;
    RESET0;
    _delay_ms(1);
    RESET1;
    _delay_ms(120);
    
    byte count = sizeof(_SSD1298)/3;
    const byte* b = _SSD1298;
    while (count--)
    {
        byte r = pgm_read_byte(b++);
        int hi = pgm_read_byte(b++);
        WriteLcdReg(r,(hi << 8) | pgm_read_byte(b++));
    }
 }