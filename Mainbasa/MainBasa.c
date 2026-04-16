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

uint8_t tx_address[5] = {0xD7,0xD7,0xD7,0xD7,0xD7};
uint8_t rx_address[5] = {0xE7,0xE7,0xE7,0xE7,0xE7};
	

int main(void)
{
	uint8_t data_array[5];	
//	u8 pp=0;
//	struct TouchData _mytouch;
//	const unsigned char _l[] PROGMEM = "Cyber_RAT";
	char bigstr[] = "*RAT*";
//	char name[16];
	u8 pp=0;
	struct TouchData _mytouch;
	
	
	Init();

	nrf24_init();
	/* Channel #7 , payload length: 5 */
    nrf24_config(7,5);
    /* Set the device addresses */
    nrf24_tx_address(tx_address);
    nrf24_rx_address(rx_address);

	
	
	Clear(12345);
	_delay_ms(500);
	_delay_ms(500);
	_delay_ms(500);
	Clear(RED);
	
	
	
	DrawCharDot(20,20,'F',0xF05F);
	int len = strlen(bigstr); 
	DotDrawStr(bigstr, len, 30, 30,BLUE, 1, RED);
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
		
		
		
    }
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
  // Clear ADMUX's bottom 5 bits (MUX4:0)
  ADMUX &= ~ 0x1F;

  ADMUX |= ch & 0x1F;
            
  ADCSRA |= 1 << ADEN;
  ADCSRA |= 1<<ADSC;
  while(!(ADCSRA & 0x10));		// throw away first conversion
  
  ADCSRA |= 1<<ADSC;
  while(!(ADCSRA & 0x10));
  int a = ((ADCL)| ((ADCH)<<8)); // 10-bit conversion;
  ADCSRA &= ~(1 << ADEN);

  return a;
}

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

//  BOARD2
//  DB4 PORTB4  ADC11   X+ 0x10
//  DB5 PORTB5  ADC12   Y+ 0x20
//  DB14 PORTD6 ADC9    X- 0x40
//  DB15 PORTD7 ADC10   Y- 0x80

struct TouchConfig
{
	int x0;
	int y0;
	int x1;
	int y1;
};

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
static void ReadZ(int* z1, int* z2)
{
    DDRA |= (1<<PA0)|(1<<PA3);        // XP = 0
	DDRA &=~((1<<PA1)|(1<<PA2));
    PORTA |= (1<<PA3);
	PORTA &=~((1<<PA0)|(1<<PA1)|(1<<PA2));       // YM = 1
    
    *z1 = ReadADC(1);	// Measure z1 (Read YP ADC)
    *z2 = ReadADC(2);	// Measure z2 (Read XM ADC)
}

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

struct TouchData _touchdata;

struct TouchState
{
    struct TouchData last;
	u32 changed;
};

struct TouchConfig _touchConfig;
struct TouchState _touchState;
u8 _initFlags = 0;

void Touch_Init()
{
	
	_touchConfig.x0 = 150;	// calibration defaults
	_touchConfig.y0 = 110;
	_touchConfig.x1 = 830;
	_touchConfig.y1 = 890;
	_touchState.changed = 0;
	Storage_Read('T',sizeof(struct TouchConfig),&_touchConfig);
//	_powerOffCount = POWER_OFF_COUNT;
}

//	Called to calibrate TouchConfig
void TouchCalibrate(int* config)
{
	_touchConfig = *((struct TouchConfig*)config);
	Storage_Write('T',sizeof(struct TouchConfig),&_touchConfig);
}



void TouchLast(struct TouchData* t)
{
	*t = _touchState.last;
}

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
		_powerOffCount = POWER_OFF_COUNT;	// reset auto off
	}
	DATAOUT;      
	return e->pressure;
}


void Init()
{
	BOARD_INIT();
	Timer_Init();
	ADC_Init();
	Touch_Init();
	sei();
	LCD_Init();
}