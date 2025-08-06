#include "pwm.h"
#define FAN_SPEED 125

void init_button(void);
int get_button(int button_num, int button_pin);
void init_L298N(void);
void init_timer3(void);
void L298N_pwm_fan_control_main(void);
void pwm_fan_control_main(void);
volatile uint8_t turn_on=0;
volatile uint8_t start_button=0;
volatile uint8_t mode = 0;
extern volatile uint32_t count_sec;
volatile uint8_t direction = 0;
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
	TCCR3B = (1<<WGM32) | (1<<CS31);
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

ISR(TIMER3_OVF_vect)
{
	if (mode == 1)  // HG 모드일 때만 방향 변경
	{
		direction = !direction; 
	}
	TCNT3 = 3034; //2초 마다 interrupt 발생
}

void init_L298N(void)
{
	DDRF |= 1 << 6 | 1 << 7;	//출력 모드로 설정(PF6,7)
	PORTF &= ~( 1 << 6 | 1 << 7 );
	PORTF |= 1 << 6;	// 정회전
}

void L298N_pwm_fan_control_main(void)
{
	static uint32_t last_toggle_time = 0;  // HG 모드에서 방향 전환 시간 체크
	static uint8_t direction = 1;          // 방향 토글 변수 (1: 정방향, 0: 역방향)

	if(get_button(BUTTON0, BUTTON0PIN))  // 전원 
	{
		turn_on = !turn_on;
	}
	
	else if (get_button(BUTTON1, BUTTON1PIN)) //start/stop
	{
		start_button=!start_button;
	}
	
	else if (get_button(BUTTON2, BUTTON2PIN)) //모드 선택
	{
		if(turn_on && !start_button)
		{
			mode = (mode + 1) %  3;
		}
	}

	if (turn_on && start_button)
	{
		switch(mode)
		{
			case 0: // ST 모드 (정방향 속도 125)
			OCR3C = 125;
			PORTF |= (1 << 6);  // 정방향
			PORTF &= ~(1 << 7);
			break;
			
			case 1: // HG 모드 (방향 전환, 속도 125)
			if (count_sec - last_toggle_time >= 200) 
			{
				last_toggle_time = count_sec;   // 
				direction = !direction; // 방향 전환
			}
			OCR3C = 125;
			if (direction) 
			{
				PORTF &= ~( 1 << 6 | 1 << 7 );
				PORTF |= 1 << 6;	// 정회전
				_delay_ms(100);
			}
			else
			{
				PORTF &= ~( 1 << 6 | 1 << 7 );
				PORTF |= 1 << 7;	// 역회전
				_delay_ms(100);
			}
			
			break;
			
			case 2: // TS 모드 (역방향 속도 250)
			OCR3C = 250;
			PORTF |= (1 << 7);  // 역방향
			PORTF &= ~(1 << 6);
			break;
		}
	}
	else
	{
		OCR3C = 0; // 모터 정지
	}
}
