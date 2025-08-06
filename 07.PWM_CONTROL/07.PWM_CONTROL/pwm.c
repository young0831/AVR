#include "pwm.h"
//#define MAX_FAN_SPEED 250
//#define MIN_FAN_SPEED 60

void init_button(void);
int get_button(int button_num, int button_pin);
void init_L298N(void);
void init_timer3(void);
void L298N_pwm_fan_control_main(void);
void pwm_fan_control_main(void);
volatile uint8_t start_button=0;
volatile uint8_t forward = 1;
extern volatile int sec_count;

/*
16bit timer 3번 활용
PWM 출력 신호(3EA)
============
PE3 : OC3A
PE4 : OC3B /INT4 --> 사용중(초음파 echo 펄스 external INT용)
PE5 : OC3C ---> 모터 연결
BTN0 : start/stop
BTN1 : Speed up(OC3C : 20씩 증가 max 250)
BTN2 : Speed down(OC3C : 20씩 감소 min 60)
*/

void init_timer3()
{
	DDRE |= 1 << 3 | 1 << 5; //현재 4번핀은 초음파 echo
	// 16bit timer 3번의 모드 5번: 8bit 고속 PWM(p348 표 15-6)
	TCCR3A |= 1 << WGM30;
	TCCR3B |= 1 << WGM32;
	// 비반전 모드
	// 사용자가 설정한 PWM값에 일치 시 OC3C의 출력핀이 LOW로 바뀌고	BOTTOM에 HIGH로 바뀜
	// P350 표15-7
	TCCR3A |= 1 << COM3C1;
	// 분주비 : 64  16000000/64 ---> 2500000Hz(250KHz)
	// T = 1/f = 1/2500000 == 0.000004sec(4us)
	// 2500000Hz 에서 256개의 펄스를 count하면 소요시간 1.02ms
	//				  127개							  0.5ms
	// P318 표 14-1
	TCCR3B |= 1 << CS31 | 1 << CS30; // 분주비 : 64
	OCR3B = 0;  // OCR(Output Compare Resister) : PWM 값
}

//PF6 : IN1 (L298N)
//PF7 : IN2 (L298N)
//PF6(IN1) PF7(IN2)
//	0		1	:	역회전
//	1		0	:	정회전
//	1		1	:	STOP
void init_L298N(void)
{
	DDRF |= 1 << 6 | 1 << 7;	//출력 모드로 설정(PF6,7)
	PORTF &= ~( 1 << 6 | 1 << 7 );
	PORTF |= 1 << 6;	// 정회전
}

void pwm_fan_control_main(void)
{
	uint8_t start_button=0;
	init_button();
	init_timer3();
	
	while(1)
	{
		if(get_button(BUTTON0, BUTTON0PIN)) // START/STOP
		{	
			start_button = !start_button;	//toggle
			OCR3C = (start_button) ? 250 : 0;	// 250 : 모터 회전의 기본 값(중간 speed), 0:stop
		}
	
		else if (get_button(BUTTON1, BUTTON1PIN)) //speed up
		{
			OCR3C = (OCR3C >= 250) ? 250 : OCR3C + 20;
		}

		else if (get_button(BUTTON2, BUTTON2PIN)) //speed up
		{
			OCR3C = (OCR3C <= 70) ? 70 : OCR3C - 20;
		}
	}
}

void L298N_pwm_fan_control_main(void)
{
	if(get_button(BUTTON0, BUTTON0PIN)) //START
	{
		start_button = !start_button;	//toggle
		OCR3C = (start_button) ? 250 : 0;	// 250 : 모터 회전의 기본 값(중간 speed), 0:stop
	}
	
	else if (get_button(BUTTON1, BUTTON1PIN)) //speed up
	{
		OCR3C = (OCR3C >= 250) ? 250 : OCR3C + 20;
	}
	
	else if (get_button(BUTTON2, BUTTON2PIN)) //speed down
	{
		OCR3C = (OCR3C <= 70) ? 70 : OCR3C - 20;
	}
	
	else if (get_button(BUTTON3, BUTTON3PIN)) //회전 방향
	{
		forward = !forward;				//회전 TOGGLE
		PORTF &= ~(1 << 6 | 1 << 7);	// IN1 IN2 RESET
		PORTF = (forward) ? PORTF | 1 << 6 : PORTF | 1 << 7;
	}
}