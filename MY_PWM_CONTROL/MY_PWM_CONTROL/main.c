#define  F_CPU 16000000UL  
#include <avr/io.h>
#include <util/delay.h>  
#include <avr/interrupt.h>
#include <stdio.h>      

#include "uart0.h"
#include "fnd.h"

extern int fnd_main(void);
extern void init_fnd(void);
extern void init_uart0(void);
extern void UART0_transmit(uint8_t data);

volatile int msec_count = 0;
volatile int count_sec = 0;
extern volatile int sec_count;
extern volatile uint8_t turn_on;
extern volatile uint8_t start_button;

ISR(TIMER0_OVF_vect)
{
    TCNT0 = 6; // 1ms마다 인터럽트 발생
    msec_count++;

    if (msec_count >= 5)
    {
        fnd_main(); // 5ms마다 실행
        msec_count = 0;
    }

    if (turn_on && start_button)
    {
        if (count_sec >= 2000)
        {
            count_sec = 0;
            sec_count--;
        }
        count_sec++;
    }
}

int main(void)
{
    init_timer0();
    init_fnd();
    sei();
    
    DDRA = 0xff;
    PORTA = 0x00;

    while(1)
    {
        // 주요 동작 추가 가능
    }

    return 0;
}

void init_timer0(void)
{
    TCNT0 = 6; // 1ms 주기 설정
    TCCR0 |= 1 << CS02 | 0 << CS01 | 0 << CS00;
    TIMSK |= 1 << TOIE0;
}
