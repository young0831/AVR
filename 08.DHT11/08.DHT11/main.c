#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include "uart0.h"
#include "dht11.h"

extern void init_uart0(void);
extern void UART0_transmit(uint8_t data);

FILE OUTPUT = FDEV_SETUP_STREAM(UART0_transmit, NULL, _FDEV_SETUP_WRITE);

int main(void) {
	init_uart0();
	stdout = &OUTPUT;
	sei();  // 전역 인터럽트 활성화

	uint8_t data[5] = {0};
	state_define ret;

	while (1) {
		ret = dht11_main(data);  // 온습도 값 읽기

		if (ret == OK) {
			printf("Temp: %d.%dC, Humi: %d.%d%%\n", data[3], data[2], data[1], data[0]);
		}
		else if (ret == TIMEOUT) {
			printf("Temp: %d.%dC, Humi: %d.%d%%\n", data[3], data[2], data[1], data[0]);
		}
		else if (ret == VALUE_ERROR)
		{
			printf("Temp: %d.%dC, Humi: %d.%d%%\n", data[3], data[2], data[1], data[0]);

		}

		_delay_ms(2000);  // 2초 간격으로 측정
	}
}
