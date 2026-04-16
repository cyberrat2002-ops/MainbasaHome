/*
 * MainBasa.c
 *
 * Created: 15.03.2016 16:07:16
 *  Author: Pavel
 */ 

#include <avr/io.h>
#include <avr/pgmspace.h>
#include <avr/interrupt.h>
#include "main.h"
#include "nrf24.h"

//volatile u16 _perfhi = 0;        // старшая часть 32-битного счётчика
//volatile u16 _perf = 0;          // младшая часть счётчика
//volatile u16 _powerOffCount;     // таймер автоотключения

uint8_t tx_address[5] = {0xD7,0xD7,0xD7,0xD7,0xD7};
uint8_t rx_address[5] = {0xE7,0xE7,0xE7,0xE7,0xE7};
	
	struct TouchData _mytouch;
	
struct TouchData _touchdata;

/*struct TouchState
{
	struct TouchData last;
	u32 changed;
};*/

//struct TouchConfig _touchConfig;
//struct TouchState _touchState;
u8 _initFlags = 0;

// ===== Глобальные переменные =====
tButton g_menuButtons[5];
struct TouchData g_touch;

// ===== Callback-функции для кнопок (пример) =====
void Btn_F1_Handler(void) { DrawStringLen("F1!", 100, 100, BLUE); }
void Btn_F2_Handler(void) { DrawStringLen("F2!", 100, 100, GREEN); }
void Btn_F3_Handler(void) { DrawStringLen("F3!", 100, 100, RED); }
void Btn_F4_Handler(void) { DrawStringLen("F4!", 100, 100, MAGENTA); }
void Btn_F5_Handler(void) { DrawStringLen("F5!", 100, 100, CYAN); }


// Показать мишень в указанной позиции
void DrawCalibTarget(int x, int y)
{
	Clear(WHITE);
	Circle(x, y, 15, RED, 0);      // внешнее кольцо
	Circle(x, y, 10, RED, 0);
	Circle(x, y, 3,  RED, 1);      // заполненный центр
    DrawStringLen("Touch the dot", 60, 150, BLACK);
    DrawStringLen("to calibrate", 70, 165, BLACK);
}

// Основная функция калибровки
void CalibrateTouch()
{
	struct TouchConfig cfg;
	struct TouchData td;
	
	// --- Точка 1: верх-лево ---
	DrawCalibTarget(20, 20);
	while(1)
	{
		if (GetTouch(&td) && td.pressure > 50)  // ждём надёжного касания
		{
			cfg.x0 = td.x;  // сырые ADC!
			cfg.y0 = td.y;
			_delay_ms(200); // антидребезг
			break;
		}
	}
	
	// --- Точка 2: низ-право ---
	DrawCalibTarget(220, 300);
	while(1)
	{
		if (GetTouch(&td) && td.pressure > 50)
		{
			cfg.x1 = td.x;
			cfg.y1 = td.y;
			_delay_ms(200);
			break;
		}
	}
	
	// --- Сохраняем в EEPROM ---
	Storage_Write('T', sizeof(struct TouchConfig), &cfg);
	
	// --- Применяем сразу ---
	_touchConfig = cfg;
	
	// --- Подтверждение ---
	Clear(GREEN);
	DrawStringLen("Calibrated!", 80, 150, BLACK);
	_delay_ms(1000);
	Clear(RED);  // возврат к основному экрану
}

// ===== Инициализация =====
void App_Init(void)
{
	Init();  // ваша системная инициализация
	
	// Калибровка тача (загрузит или запустит)
	Touch_Init_Cal3();
	
	// Создаём меню
	Menu_Buttons_Create(g_menuButtons);
	
	// Назначаем обработчики (опционально)
	g_menuButtons[0].onPress = Btn_F1_Handler;
	g_menuButtons[1].onPress = Btn_F2_Handler;
	g_menuButtons[2].onPress = Btn_F3_Handler;
	g_menuButtons[3].onPress = Btn_F4_Handler;
	g_menuButtons[4].onPress = Btn_F5_Handler;
	

	
	// Основной экран
	Clear(WHITE);
	DrawStringLen("Touch Menu Demo", 50, 20, BLACK);
	DrawStringLen("Press buttons below", 40, 45, DARKGRAY);
		// Рисуем меню один раз
		Menu_DrawAll(g_menuButtons, 5, -1);
}


int main(void)
{
	App_Init();
	nrf24_init();
	nrf24_config(111,5);
	// Set the device addresses
	nrf24_tx_address(tx_address);
	nrf24_rx_address(rx_address);
	
while(1)
{
	struct TouchData td;
	
	if (GetTouch(&td))  // касание есть?
	{
		// ?? ОТЛАДОЧНЫЙ ВЫВОД:
		
		DrawNumBG(td.x, 5, 5, BLACK, WHITE);
		DrawNumBG(td.y, 50, 5, BLACK, WHITE);
		DrawNumBG(td.pressure, 100, 5, BLACK, WHITE);  // давление
		
		// Проверка: попадает ли в область меню?
		if (td.y >= 265 && td.y < 320)
		{
			Rectangle(5, 180, 120, 20, WHITE);  // верхний левый угол
			DrawStringLen("IN MENU", 5, 180, GREEN);
			
			// Проверяем каждую кнопку вручную
			for (uint8_t i = 0; i < 5; i++)
			{
				if (Button_HitTest(&g_menuButtons[i], td.x, td.y))
				{
					DrawNumBG(i, 100, 100, BLACK, WHITE);  // показать ID кнопки
					_delay_ms(200);
					break;
				}
			}
		}
		else
		{    Rectangle(5, 180, 120, 20, WHITE);  // верхний левый угол
			DrawStringLen("OUTSIDE", 5, 180, RED);
		}
		
		// Стандартный обработчик
		uint8_t btn = Button_Menu_Handler(g_menuButtons, 5, &td);
		if (btn < 5)
		{
			_delay_ms(150);
			DrawNumBG(btn, 100, 50, BLACK, WHITE);  // дублируем ID выше
		}
	}
	
	_delay_ms(20);
}
	
	while(1)
	{
		struct TouchData td;
		if (GetTouch(&td))
		{
			uint8_t btn = Button_Menu_Handler(g_menuButtons, 5, &td);
			if (btn < 5)
			{
				_delay_ms(150);
				DrawNumBG(btn, 100, 100, BLUE, WHITE);
			}
		}
		_delay_ms(20);
	}
	/*
	
	uint8_t data_array[5];	
//	u8 pp=0;
//	struct TouchData _mytouch;
//	const unsigned char _l[] PROGMEM = "Cyber_RAT";
	char bigstr[] = "*RAT*";
//	char name[16];
	u8 pp=0;

	App_Init();
	
	while(1)
	{
		// Читаем тач
		if (GetTouch(&g_touch))
		{
			// Обрабатываем меню
			uint8_t btnId = Button_Menu_Handler(g_menuButtons, 5, &g_touch);
			
			if (btnId < 5)  // кнопка нажата
			{
				// Небольшая задержка для антидребезга
				_delay_ms(150);
				
				// Вызываем callback если есть
				if (g_menuButtons[btnId].onPress)
				g_menuButtons[btnId].onPress();
				
				// Или обработка по ID:
				switch(btnId) {
					case 0:  break; //F1
					case 1: break;//F2
					case 2:  break;//F3
					case 3: break;//F4
					case 4: break;//F5
				}
			}
		}
		
		// Другие задачи...
		_delay_ms(20);  // небольшой idle для стабильности
	}
	
	Init();
	
		Clear(WHITE);
		DrawStringLen("Touch Test", 70, 10, BLACK);
		
		while(1)
		{
			pp=GetTouch(&_mytouch);
			if (pp) {
				Clear(GREEN);
				DrawNum(_mytouch.x,0,0 );
				DrawNum(_mytouch.y,0,20 );
				DrawNum(pp,0,40 );
				//Circle(120, 160, 5, BLUE, 1);
				_delay_ms(150);}
			
			int x = ReadX();
			int y = ReadY();
			  Rectangle(10, 40, 40, 25, WHITE);
			DrawNum(x, 10, 40);
			Rectangle(10, 70, 40, 25, WHITE);
			DrawNum(y, 10, 70);
			_delay_ms(200);
			
			// Простой выход по долгому нажатию (опционально)
			// if (button_pressed) break;
		}
	

	nrf24_init();
	// Channel #111 , payload length: 5 
    nrf24_config(111,5);
    // Set the device addresses 
    nrf24_tx_address(tx_address);
    nrf24_rx_address(rx_address);

	Clear(RED);
		
	DrawCharDot(20,20,'F',0xF05F);
	uint16_t len = strlen(bigstr); 
	DotDrawStr(bigstr, len, 10, 30,BLUE, 1, RED);
	_delay_ms(500);
	
    while(1)
    {
		if(nrf24_dataReady()) {
			data_array[0] =0;data_array[1] =0;data_array[2] =0;data_array[3] =0;data_array[4] =0;
            nrf24_getData(data_array);// data_array_temp=data_array[3];
				
			// что-то делаем с пришедшими данными	
				
			nrf24_powerUpRx();  }			//тут мы сбросим буффер приемника (если приходили пакеты пока выполнялось действие
			
			
		
        //TODO:: Please write your application code 
		pp=GetTouch(&_mytouch);
		if (pp) {
			Clear(GREEN);
		DrawNum(_mytouch.x,0,0 );
		DrawNum(_mytouch.y,0,20 );
		DrawNum(pp,0,40 );
		Circle(120, 160, 5, BLUE, 1);
		_delay_ms(50);	
		
		}		
		
		
		
    } */
}


#define POWER_OFF_COUNT ((int)(5*60*30.5))	// 5 minutes

ISR(TIMER1_OVF_vect)	// (clk div 8)/65536 ~30.5hz
{

    if (++_perf == 0)	// rollover perf counter every 35 minutes or so
      ++_perfhi;

//	if (!--_powerOffCount)
//	{
//		if (!USBConnected())
//			Hardware.PowerOff();	// Only power off if not connected to USB
//		_powerOffCount = POWER_OFF_COUNT;
//	}

//      if (_blStep) ;
//      BacklightTask();
}

// ===== Рисование кнопки =====
void Button_Draw(tButton* btn, uint8_t pressed)
{
	uint16_t bg = pressed ? GRAY(200) : btn->bgColor;
	uint16_t border = pressed ? RED : btn->border;
	
	// Фон
	Rectangle(btn->x, btn->y, btn->w, btn->h, bg);
	
	// Рамка
	Rectangle(btn->x, btn->y, btn->w, 2, border);           // top
	Rectangle(btn->x, btn->y+btn->h-2, btn->w, 2, border);  // bottom
	Rectangle(btn->x, btn->y, 2, btn->h, border);           // left
	Rectangle(btn->x+btn->w-2, btn->y, 2, btn->h, border);  // right
	
	// Текст по центру
 int tw = MeasureString(btn->text, strlen(btn->text));
	int tx = btn->x + (btn->w - tw) / 2;
	int ty = btn->y + (btn->h - FNT(1)) / 2;  // FNT(1) = высота шрифта
	
	DrawStringLen(btn->text, tx, ty, btn->color);
}

// ===== Проверка попадания в кнопку =====
uint8_t Button_HitTest(tButton* btn, int x, int y)
{
	return (x >= btn->x && x < btn->x + btn->w &&
	y >= btn->y && y < btn->y + btn->h);
}

// ===== Создание меню из 5 кнопок =====
void Menu_Buttons_Create(tButton* menu)
{
	// Параметры меню
	const int menu_y = 265;      // Y начала меню
	const int btn_h = 50;        // высота кнопки
	const int btn_w = 46;        // ширина кнопки
	const int gap = 2;           // отступ между кнопками
	const int margin = 1;        // отступ от края экрана
	
	// Тексты кнопок
	const char* labels[5] = {"Open", "Close", "Bagaz", "Alarm", "Off"};
	
	for (uint8_t i = 0; i < 5; i++)
	{
		menu[i].id = i;
		menu[i].x = margin + i * (btn_w + gap);
		menu[i].y = menu_y;
		menu[i].w = btn_w;
		menu[i].h = btn_h;
		menu[i].text = labels[i];
		menu[i].color = BLACK;
		menu[i].bgColor = GRAY(240);  // светло-серый
		menu[i].border = GRAY(128);   // серая рамка
		menu[i].onPress = NULL;       // задать при необходимости
	}
}

// ===== Отрисовка всего меню =====
void Menu_DrawAll(tButton* menu, uint8_t count, int8_t pressedIdx)
{
	for (uint8_t i = 0; i < count; i++)
	{
		uint8_t pressed = (i == pressedIdx) ? 1 : 0;
		Button_Draw(&menu[i], pressed);
	}
}

// ===== Обработчик меню (вызывать в главном цикле) =====
// Возвращает ID нажатой кнопки или 255 если нет нажатия
uint8_t Button_Menu_Handler(tButton* menu, uint8_t count, struct TouchData* td)
{
	static int8_t lastPressed = -1;
	
	// Нет касания — сброс
	if (!td->pressure)
	{
		// Если было нажатие, перерисовать кнопку в нормальное состояние
		if (lastPressed >= 0 && lastPressed < count)
		{
			Button_Draw(&menu[lastPressed], 0);
			lastPressed = -1;
		}
		return 255;
	}
	
	// Ищем кнопку под пальцем
	for (uint8_t i = 0; i < count; i++)
	{
		if (Button_HitTest(&menu[i], td->x, td->y))
		{
			// Визуальный отклик при первом попадании
			if (lastPressed != i)
			{
				// Сброс предыдущей
				if (lastPressed >= 0 && lastPressed < count)
				Button_Draw(&menu[lastPressed], 0);
				
				// Подсветка текущей
				Button_Draw(&menu[i], 1);
				lastPressed = i;
			}
			return i;  // кнопка нажата
		}
	}
	
	// Касание вне кнопок — сброс подсветки
	if (lastPressed >= 0 && lastPressed < count)
	{
		Button_Draw(&menu[lastPressed], 0);
		lastPressed = -1;
	}
	
	return 255;  // нет нажатия на кнопку
}


ulong GetPerfCounter()
{
    ushort a = TCNT1;
    ulong p = _perf;
    ushort b = TCNT1;
    if (b < a)
        p++;    // rolled over
    return (p << 16) + b;
}

//	Milliseconds
ulong GetTicks()
{
	ulong t = GetPerfCounter();
	return t/2000;
}

//  12/8 = 1.5 mhz ticks, ~22hz rollover at 12
//  16/8 = 2 mhz ticks, ~30hz rollover at 16
void Timer_Init()
{
    TCCR1A = 0;
    TCCR1B = 2;           // prescaler to divide clock by 8 (starts timer counting)
    TCNT1 = 0;            // clear timer1 counter
    TIFR |= 1<<TOV1;     // clear the overflow flag
    TIMSK |= 1<<TOIE1;   // enable timer1 overflow interrupts
}


//================================================================
//================================================================
//	Battery


/*
int Hardware_::GetBatteryMillivolts()
{
//	DDRF &= 0x7F;
//    PORTF &= 0x7F;
	long d = 0; //ReadADC(1);
	d *= 1652;
	return d >> 8;	//Battery divider scaled to millivolts from reference
}
*/
//====================================================================
//====================================================================
//  Touch stuff

void ADC_Init()
{
    ADMUX = 1<<REFS0;
	ADCSRA = (1 << ADEN) | (6 << ADPS0); //Enable ADC, 64 pre-scale
}

int ReadADC(uint8_t ch)
{
	int a;
  // Clear ADMUX's bottom 5 bits (MUX4:0)
  ADMUX &= ~ 0x1F;

  ADMUX |= ch & 0x1F;
            
  ADCSRA |= 1 << ADEN;
  ADCSRA |= 1<<ADSC;
  while(!(ADCSRA & 0x10));		// throw away first conversion
  a = ((ADCL)| ((ADCH)<<8)); // 10-bit conversion;
  ADCSRA |= 1<<ADSC;
  while(!(ADCSRA & 0x10));
  a = ((ADCL)| ((ADCH)<<8)); // 10-bit conversion;
  ADCSRA &= ~(1 << ADEN);

  return a;
}
/*
int ReadADC(uint8_t ch)
{
	// Выбор канала
	ADMUX = (ADMUX & 0xE0) | (ch & 0x1F);
	
	// Запуск
	ADCSRA |= (1 << ADSC);
	
	// Ждём завершения (ADSC сбрасывается сам)
	while (ADCSRA & (1 << ADSC));
	
	// Чтение: СНАЧАЛА ADCL!
	uint16_t low = ADCL;
	uint16_t high = ADCH;
	
	return (int)(low | (high << 8));
}*/

void quicksort(int arr[], int left, int right)
{
    int i = left, j = right;
    int tmp;
    int pivot = arr[(left + right) >> 1];

    while (i <= j) {
        while (arr[i] < pivot)
            i++;
        while (arr[j] > pivot)
            j--;
        if (i <= j)
        {
            tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    }

    if (left < j)
        quicksort(arr, left, j);
    if (i < right)
        quicksort(arr, i, right);
}

int filter(int* d)
{
    quicksort(d,0,4);	// 5 samples
	return d[2] << 2;	// *4
}

//  BOARD1
//  PORTA2 D11 X+ 8
//  PORTA3 D10 Y+ 4
//  PORTA1 D9 X-  2
//  PORTA0 D8 Y-  1


int mapp(long v, long a, long b, long range)
{
    b -= a;
    return (int)(((v - a)*range + (b>>1))/b);
}

#define MAX_EEPROM 512
int Storage_Read(int key, int len, void* data)
{
	u8 hdr[2];
	int i;
	for (i = 0; i < MAX_EEPROM;)	// 
	{
		eeprom_read_block(hdr,(void*)i,2);
		if (hdr[0] == 0xFF)
			break;
		if (key == hdr[0])
		{
			len = min(hdr[1],len);
			eeprom_read_block(data,(void*)(i+2),len);
			return 1;
		}
		i += 2 + hdr[1];
	}
	return 0;
}

int Storage_Write(int key, int len, void* data)
{
	u8 hdr[2];
	int i;
	for (i = 0; i < MAX_EEPROM;)	// 
	{
		eeprom_read_block(hdr,(void*)i,2);
		if (hdr[0] == 0xFF)
			break;
		if (hdr[0] == key && len <= hdr[1])
			break;
		i += 2 + hdr[1];
	}
	if (i + 2 + key > MAX_EEPROM)
		return 0;

	hdr[0] = key;
	hdr[1] = len;
	eeprom_write_block(hdr,(void*)i,2);
	eeprom_write_block(data,(void*)(i+2),len);
	return 1;
}

//	Read Pressure on board 2
 void ReadZ(int* z1, int* z2)
{
    DDRA |= (1<<PA0)|(1<<PA3);        // XP = 0
	DDRA &=~((1<<PA1)|(1<<PA2));
    PORTA |= (1<<PA3);
	PORTA &=~((1<<PA0)|(1<<PA1)|(1<<PA2));       // YM = 1
    _delay_ms(2);
    *z1 = ReadADC(1);	// Measure z1 (Read YP ADC)
    *z2 = ReadADC(2);	// Measure z2 (Read XM ADC)
}


 int ReadX()
{
	// Ось X активна: X+=PA0, X-=PA2
	DDRA |= (1<<PA0)|(1<<PA2);         // PA0, PA2 = выходы
	DDRA &= ~((1<<PA1)|(1<<PA3));      // PA1, PA3 = входы (Y+, Y-)
	PORTA |= (1<<PA0);                 // X+ = 1
	PORTA &= ~(1<<PA2);                // X- = 0
	PORTA &= ~((1<<PA1)|(1<<PA3));     // Y линии в Hi-Z
	_delay_ms(2);
	return ReadADC(1);                 // Читаем Y+ (PA1 = ADC1)
}

 int ReadY()
{
	// Ось Y активна: Y+=PA1, Y-=PA3
	DDRA |= (1<<PA1)|(1<<PA3);         // PA1, PA3 = выходы
	DDRA &= ~((1<<PA0)|(1<<PA2));      // PA0, PA2 = входы (X+, X-)
	PORTA |= (1<<PA1);                 // Y+ = 1
	PORTA &= ~(1<<PA3);                // Y- = 0
	PORTA &= ~((1<<PA0)|(1<<PA2));     // X линии в Hi-Z
	_delay_ms(2);
	return ReadADC(0);                 // Читаем X+ (PA0 = ADC0)
}
/*
static int ReadX()
{
    DDRA |= (1<<PA0)|(1<<PA2);        // XM = 0
    DDRA &=~((1<<PA1)|(1<<PA3));
	PORTA |= (1<<PA0);
	PORTA &=~((1<<PA1)|(1<<PA2)|(1<<PA3));
//   DDRA = 8;        // XP = 1
 //   PORTA = 8;

    return ReadADC(1);	// Measure X (Read YP ADC)
}

static int ReadY()
{
	DDRA |= (1<<PA1)|(1<<PA3);        // YP = 1
	DDRA &=~((1<<PA0)|(1<<PA2));
    PORTA |= (1<<PA1);
	PORTA &=~((1<<PA0)|(1<<PA2)|(1<<PA3));
//    DDRA = 1;        // YM = 0
//    PORTA = 0;
    return ReadADC(0);    // Measure Y (Read XP ADC)
}
*/
void TestTouch(int* s)
{
	s[0] = ReadX();
	s[1] = ReadY();
	ReadZ(&s[2],&s[3]);
}

//	Get a single valid sample
u8 TouchSample(int* xx, int* yy)
{
	int z1,z2,x;
	ReadZ(&z1,&z2);	// left edge

	//	z2 = 0, z1 = 1
	//	As pressure increases z2->z1 (1-z2/z1)*x
	//	(z1-z2)*x/z1 measures resistance
	if (z2 < 8)
		return 0;	// not touching

	x = ReadX();
	int t = (long)z2*x/z1;
	t += abs(512-x)>>3;	// horrible hack to make it slightly more linear across x
	t -= 84;
	if (t <= 0)
		return 0;
	t += t;

	*yy = ReadY();
	*xx = x;
	if (t > 255)
		t = 255;
	return t;	// Range to 0..255
}

void slowsort(int* s, u8 k)
{
	for (u8 i = 0; i < k-1; i++)
	{
		for (u8 j = i+1; j < k; j++)
		{
			if (s[i] > s[j])
			{
				int t = s[i];
				s[i] = s[j];
				s[j] = t;
			}
		}
	}
}


int median5(int* s)
{
	for (u8 i = 0; i < 3; i++)
	{
		for (u8 j = i+1; j < 5; j++)
		{
			if (s[i] > s[j])
			{
				int t = s[i];
				s[i] = s[j];
				s[j] = t;
			}
		}
	}
	return s[2];
}

//	Get the median 0f 5 valid samples
u8 TouchOversample(int* xx, int *yy)
{
#define MEDIAN_COUNT 5
	u8 i = MEDIAN_COUNT*2;	// get 5 valid samples from 10 reads
	u8 s = 0;
	int x[MEDIAN_COUNT];
	int y[MEDIAN_COUNT];
	int z[MEDIAN_COUNT];
	while (i--)
	{
		u8 p = TouchSample(x+s,y+s);
		if (p)
		{
			z[s] = p;
			if (++s == MEDIAN_COUNT)	// got 5 valid samples?
			{
				*xx = median5(x);
				*yy = median5(y);
				return median5(z);
			}
		}
	}
	return 0;
}



void Touch_Init()
{
	
	_touchConfig.x0 = 150;	// calibration defaults
	_touchConfig.y0 = 110;
	_touchConfig.x1 = 830;
	_touchConfig.y1 = 890;
	_touchState.changed = 0;
	if (!Storage_Read('T', sizeof(struct TouchConfig), &_touchConfig))
	{
		// Первый запуск — предложить калибровку
		CalibrateTouch();
	
	}
//	Storage_Read('T',sizeof(struct TouchConfig),&_touchConfig);

}

//	Called to calibrate TouchConfig
void TouchCalibrate(struct TouchConfig* config)
{
	_touchConfig = *config;  // ? прямое присваивание структуры
	Storage_Write('T', sizeof(struct TouchConfig), &_touchConfig);
}
/*
void TouchCalibrate(int* config)
{
	_touchConfig = *((struct TouchConfig*)config);
	Storage_Write('T',sizeof(struct TouchConfig),&_touchConfig);
}
*/


void TouchLast(struct TouchData* t)
{
	*t = _touchState.last;
}
/*
u8 GetTouch(struct TouchData* e)
{

//	struct TouchState& st = _touchState;
	e->pressure = TouchOversample(&e->x,&e->y);

	// Debounce
	if ((e->pressure == 0) != (_touchState.last.pressure == 0))
	{
		u32 t = GetPerfCounter();
		u32 elapsed = t - _touchState.changed;
		if (elapsed < 10*2000L)			// 10ms debounce factor
			*e = _touchState.last;				// copy old state
		else
			_touchState.changed = t;	// State has been the same for 5 ms
	}
	_touchState.last = *e;

	if (e->pressure)
	{
		//TouchConfig& t = _touchConfig;
		e->x = mapp(e->x,_touchConfig.x0,_touchConfig.x1,240);
		e->y = mapp(e->y,_touchConfig.y0,_touchConfig.y1,320);
	//	_powerOffCount = POWER_OFF_COUNT;	// reset auto off
	}
	DATAOUT;      
	return e->pressure;
}

*/
void Init()
{
	BOARD_INIT();
	Timer_Init();
	ADC_Init();

	sei();
	LCD_Init();
	//	Touch_Init();
}