#include "def.h"
void init_fnd(void);
int fnd_main(void);
void fnd_display(void);

extern volatile int ultrasonic_dis;
uint32_t ms_count=0;
int fnd_main(void)
{
	fnd_display();
	_delay_ms(1);
	return 0;
} 

void fnd_display(void)
{
	uint8_t fnd_font[] = {(uint8_t)~0xc0, (uint8_t)~0xf9, (uint8_t)~0xa4, (uint8_t)~0xb0, (uint8_t)~0x99, (uint8_t)~0x92, (uint8_t)~0x82, (uint8_t)~0xd8, (uint8_t)~0x80, (uint8_t)~0x90, (uint8_t)~0x7f};

	static int digit_select=0;

	switch(digit_select)
	{
		case 0:
		FND_DIGIT_PORT = (uint8_t) ~0x80;
		FND_DATA_PORT = fnd_font[ultrasonic_dis % 10];
		break;
		case 1:
		FND_DIGIT_PORT = ~0x40;
		FND_DATA_PORT = fnd_font[ultrasonic_dis / 10 % 10];
		break;
		case 2:

		FND_DIGIT_PORT =  ~0x20;
		FND_DATA_PORT = fnd_font[ultrasonic_dis / 100 % 10];
		break;
		case 3:

		FND_DIGIT_PORT = ~0x10;
		FND_DATA_PORT = fnd_font[ultrasonic_dis / 1000 % 10];
		break;
	}
	digit_select++;
	digit_select %= 4;   // 다음 표시할 자리수 선택
}

void init_fnd(void)
{
	FND_DATA_DDR = 0xff;  // 출력 모드로 설정
	FND_DIGIT_DDR |= 1 << FND_DIGIT_D1 | 1 << FND_DIGIT_D2 | 1 << FND_DIGIT_D3
	| 1 << FND_DIGIT_D4;  //fnd 각 자릿수 출력모드
	// fnd를 all off
	FND_DATA_PORT = 0x00;   // fnd를 all off
}