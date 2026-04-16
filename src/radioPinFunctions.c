/*
* ----------------------------------------------------------------------------
* “THE COFFEEWARE LICENSE” (Revision 1):
* <ihsan@kehribar.me> wrote this file. As long as you retain this notice you
* can do whatever you want with this stuff. If we meet some day, and you think
* this stuff is worth it, you can buy me a coffee in return.
* -----------------------------------------------------------------------------
* Please define your platform spesific functions in this file ...
* -----------------------------------------------------------------------------
*/
#include <avr/io.h>
#include <stdint.h>

// === Макросы для работы с битами ===
#define set_bit(reg, bit)   ((reg) |= (1 << (bit)))
#define clr_bit(reg, bit)   ((reg) &= ~(1 << (bit)))
#define check_bit(reg, bit) ((reg) & (1 << (bit)))

// === Конфигурация пинов NRF24 ===
// Порт B
#define NRF_CE_PORT   PORTB
#define NRF_CE_DDR    DDRB
#define NRF_CE_PIN    PINB
#define NRF_CE_BIT    1

#define NRF_CSN_PORT  PORTB
#define NRF_CSN_DDR   DDRB
#define NRF_CSN_PIN   PINB
#define NRF_CSN_BIT   3

#define NRF_SCK_PORT  PORTB
#define NRF_SCK_DDR   DDRB
#define NRF_SCK_PIN   PINB
#define NRF_SCK_BIT   7

#define NRF_MOSI_PORT PORTB
#define NRF_MOSI_DDR  DDRB
#define NRF_MOSI_PIN  PINB
#define NRF_MOSI_BIT  5

#define NRF_MISO_PORT PORTB
#define NRF_MISO_DDR  DDRB
#define NRF_MISO_PIN  PINB
#define NRF_MISO_BIT  6

// === Макросы для операций с пинами ===
#define NRF_CE_WRITE(state)     ((state) ? set_bit(NRF_CE_PORT, NRF_CE_BIT) : clr_bit(NRF_CE_PORT, NRF_CE_BIT))
#define NRF_CSN_WRITE(state)    ((state) ? set_bit(NRF_CSN_PORT, NRF_CSN_BIT) : clr_bit(NRF_CSN_PORT, NRF_CSN_BIT))
#define NRF_SCK_WRITE(state)    ((state) ? set_bit(NRF_SCK_PORT, NRF_SCK_BIT) : clr_bit(NRF_SCK_PORT, NRF_SCK_BIT))
#define NRF_MOSI_WRITE(state)   ((state) ? set_bit(NRF_MOSI_PORT, NRF_MOSI_BIT) : clr_bit(NRF_MOSI_PORT, NRF_MOSI_BIT))
#define NRF_MISO_READ()         (check_bit(NRF_MISO_PIN, NRF_MISO_BIT) ? 1 : 0)

// === Инициализация пинов ===
void nrf24_setupPins()
{
	set_bit(NRF_CE_DDR,   NRF_CE_BIT);   // CE output
	set_bit(NRF_CSN_DDR,  NRF_CSN_BIT);  // CSN output
	set_bit(NRF_SCK_DDR,  NRF_SCK_BIT);  // SCK output
	set_bit(NRF_MOSI_DDR, NRF_MOSI_BIT); // MOSI output
	clr_bit(NRF_MISO_DDR, NRF_MISO_BIT); // MISO input
}

// === Функции чтения/записи (теперь однострочные!) ===
void nrf24_ce_digitalWrite(uint8_t state)     { NRF_CE_WRITE(state); }
void nrf24_csn_digitalWrite(uint8_t state)    { NRF_CSN_WRITE(state); }
void nrf24_sck_digitalWrite(uint8_t state)    { NRF_SCK_WRITE(state); }
void nrf24_mosi_digitalWrite(uint8_t state)   { NRF_MOSI_WRITE(state); }
uint8_t nrf24_miso_digitalRead()              { return NRF_MISO_READ(); }
	
	/*
#include <avr/io.h>

#define set_bit(reg,bit) reg |= (1<<bit)
#define clr_bit(reg,bit) reg &= ~(1<<bit)
#define check_bit(reg,bit) (reg&(1<<bit))


void nrf24_setupPins()
{
    set_bit(DDRB,1); // CE output  pb1
    set_bit(DDRB,3); // CSN output pb3
    set_bit(DDRB,7); // SCK output pb7
    set_bit(DDRB,5); // MOSI output pb5
    clr_bit(DDRB,6); // MISO input pb6
}

void nrf24_ce_digitalWrite(uint8_t state)
{
    if(state)
    {
        set_bit(PORTB,1);
    }
    else
    {
        clr_bit(PORTB,1);
    }
}

void nrf24_csn_digitalWrite(uint8_t state)
{
    if(state)
    {
        set_bit(PORTB,3);
    }
    else
    {
        clr_bit(PORTB,3);
    }
}

void nrf24_sck_digitalWrite(uint8_t state)
{
    if(state)
    {
        set_bit(PORTB,7);
    }
    else
    {
        clr_bit(PORTB,7);
    }
}

void nrf24_mosi_digitalWrite(uint8_t state)
{
    if(state)
    {
        set_bit(PORTB,5);
    }
    else
    {
        clr_bit(PORTB,5);
    }
}

uint8_t nrf24_miso_digitalRead()
{
    return check_bit(PINB,6);
}

*/