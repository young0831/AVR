

#include "pwm.h"
#include "extern.h"
#include "def.h"
void init_timer1(void);
void init_L298N(void);
void stop(void);
void forward(int speed);
void backward(int speed);
void turn_left(int speed);
void turn_right(int speed);
void turn_back_left(int speed);
void turn_back_right(int speed);
void set_motor_forward_speed(int left_speed, int right_speed);
void set_motor_backward_speed(int left_speed, int right_speed);
void L298N_pwm_fan_control_main(void);


/*
16bit timer 1번 활용
PWM 출력 신호(2EA)
============
PE5 : OC1A 왼쪽 바퀴
PE6 : OC1B 오른쪽 바퀴
BTN0 : auto/manual

	방향 설정
	========
	1. LEFT MOTOR
	  PF0 : IN1 (motor driver)
	  PF1 : IN2
	2. RIGHT MOTOR
	  PF2 : IN3
	  PF3 : IN4
	  
	  IN1/IN3   IN2/IN4
	  =======   =======
	     0		   1	: 역회전
		 1		   0	: 정회전
		 1		   1	: STOP
*/

void init_timer1(void)
{
								//	DDRE |= 1 << 3 | 1 << 5; //현재 4번핀은 초음파 echo
	// 분주비 : 64  16000000/64 ---> 2500000Hz(250KHz)
	// T = 1/f = 1/2500000 == 0.000004sec(4us)
	// 2500000Hz 에서 256개의 펄스를 count하면 소요시간 1.02ms
	//				  127개							  0.5ms
	// P318 표 14-1
	TCCR1B |= 1 << CS11 | 1 << CS10; // 분주비 : 64						
								
	// 16bit timer 모드 14번 고속 PWM(p327 표 14-5)
	TCCR1A |= 1 << WGM11; // TOP을 ICR1에 지정을 할 수 있다.
	TCCR1B |= 1 << WGM13 | 1 << WGM12;
	
	// 반전 모드 TOP 3: ICR1 비교일치값(PWM) 지정 : OCR1A, OCR1B
	// 비반전 모드 : 비교일치 발생 시  OCRn의 출력핀이 LOW로 바뀌고	BOTTOM에 HIGH로 바뀜
	// P350 표15-7
	TCCR1A |= 1 << COM1A1 | 1 << COM1B1;
	
	ICR1 = 0x3ff;	// 1023 ==> 4ms TOP : PWM값

}


//PF6 : IN1 (L298N)
//PF7 : IN2 (L298N)
//PF6(IN1) PF7(IN2)
//	0		1	:	역회전
//	1		0	:	정회전
//	1		1	:	STOP
void init_L298N(void)
{
	MOTOR_PWM_DDR |= 1 << MOTOR_LEFT_PORT_DDR | 1 << MOTOR_RIGHT_PORT_DDR;	//PWM 출력 모드로 설정
	MOTOR_DRIVER_DIRECTION_DDR |= 1 << 0 | 1 << 1 | 1 << 2 | 1 << 3;  // MOTOR 출력모드로 설정
	
	MOTOR_DRIVER_DIRECTION_PORT &= ~(1 << 0 | 1 << 1 | 1 << 2 | 1 << 3); // MOTOR 부분 초기화
	MOTOR_DRIVER_DIRECTION_PORT |= 1 << 0 | 1 << 2; // MOTOR 전진 모드로 설정
}

void stop(void)
{
	MOTOR_DRIVER_DIRECTION_PORT &= ~(1 << 0 | 1 << 1 | 1 << 2 | 1 << 3); // MOTOR 부분 초기화
	MOTOR_DRIVER_DIRECTION_PORT |= 1 << 0 | 1 << 1 | 1 << 2 | 1 << 3; // MOTOR 전진 모드로 설정
	
	
}

void forward(int speed)
{
	MOTOR_DRIVER_DIRECTION_PORT &= ~(1 << 0 | 1 << 1 | 1 << 2 | 1 << 3); // MOTOR 부분 초기화
	MOTOR_DRIVER_DIRECTION_PORT |= 1 << 0 |  1 << 2; // MOTOR 전진 모드로 설정
	
	OCR1A = OCR1B = speed;	// PB5(OCR1A) : 왼쪽, PB6(OCR1B) : 오른쪽
}

void backward(int speed)
{
	MOTOR_DRIVER_DIRECTION_PORT &= ~(1 << 0 | 1 << 1 | 1 << 2 | 1 << 3); // MOTOR 부분 초기화
	MOTOR_DRIVER_DIRECTION_PORT |= 1 << 1 | 1 << 3; // MOTOR 후진 모드로 설정
	
	OCR1A = OCR1B = speed;	// PB5(OCR1A) : 왼쪽, PB6(OCR1B) : 오른쪽
}

void turn_left(int speed)
{
	MOTOR_DRIVER_DIRECTION_PORT &= ~(1 << 0 | 1 << 1 | 1 << 2 | 1 << 3); // MOTOR 부분 초기화
		MOTOR_DRIVER_DIRECTION_PORT |= 1 << 0 |  1 << 2; // MOTOR 전진 모드로 설정
	
	OCR1A = speed;			// PB5(OCR1A) : 왼쪽
	OCR1B = 0;				// PB6(OCR1B) : 오른쪽
}

void turn_right(int speed)
{
	MOTOR_DRIVER_DIRECTION_PORT &= ~(1 << 0 | 1 << 1 | 1 << 2 | 1 << 3); // MOTOR 부분 초기화
	MOTOR_DRIVER_DIRECTION_PORT |= 1 << 0 |  1 << 2; // MOTOR 전진 모드로 설정
	
	OCR1A = 	0;			// PB5(OCR1A) : 왼쪽
	OCR1B = speed;			// PB6(OCR1B) : 오른쪽
}

void turn_back_left(int speed)
{
	MOTOR_DRIVER_DIRECTION_PORT &= ~(1 << 0 | 1 << 1 | 1 << 2 | 1 << 3); // MOTOR 부분 초기화
	MOTOR_DRIVER_DIRECTION_PORT |= 1 << 1 |  1 << 3; // MOTOR 전진 모드로 설정
	
	OCR1A = speed;			// PB5(OCR1A) : 왼쪽
	OCR1B = 0;			// PB6(OCR1B) : 오른쪽
}
void turn_back_right(int speed)
{
	MOTOR_DRIVER_DIRECTION_PORT &= ~(1 << 0 | 1 << 1 | 1 << 2 | 1 << 3); // MOTOR 부분 초기화
	MOTOR_DRIVER_DIRECTION_PORT |= 1 << 1 |  1 << 3; // MOTOR 전진 모드로 설정
	
	OCR1A = 	0;			// PB5(OCR1A) : 왼쪽
	OCR1B = speed;			// PB6(OCR1B) : 오른쪽
}

void set_motor_speed(int left_speed, int right_speed)
{
	MOTOR_DRIVER_DIRECTION_PORT &= ~(1 << 0 | 1 << 1 | 1 << 2 | 1 << 3); // 초기화
	MOTOR_DRIVER_DIRECTION_PORT |= (1 << 0 | 1 << 2); // 전진 설정

	OCR1A = left_speed;  // 왼쪽 바퀴 속도
	OCR1B = right_speed; // 오른쪽 바퀴 속도
}

void set_motor_backward_speed(int left_speed, int right_speed)
{
	MOTOR_DRIVER_DIRECTION_PORT &= ~(1 << 0 | 1 << 1 | 1 << 2 | 1 << 3); // 초기화
	MOTOR_DRIVER_DIRECTION_PORT |= (1 << 1 | 1 << 3); // 후진 설정

	OCR1A = left_speed;  // 왼쪽 바퀴 속도
	OCR1B = right_speed; // 오른쪽 바퀴 속도
}


//void pwm_fan_control_main(void)
//{
	//uint8_t start_button=0;
	//init_button();
	//init_timer1();
	//
	//while(1)
	//{
		//if(get_button(BUTTON0, BUTTON0PIN)) // START/STOP
		//{	
			//start_button = !start_button;	//toggle
			//OCR3C = (start_button) ? 250 : 0;	// 250 : 모터 회전의 기본 값(중간 speed), 0:stop
		//}
	//
		//else if (get_button(BUTTON1, BUTTON1PIN)) //speed up
		//{
			//OCR3C = (OCR3C >= 250) ? 250 : OCR3C + 20;
		//}
//
		//else if (get_button(BUTTON2, BUTTON2PIN)) //speed up
		//{
			//OCR3C = (OCR3C <= 70) ? 70 : OCR3C - 20;
		//}
	//}
//}

//void L298N_pwm_fan_control_main(void)
//{
	//if(get_button(BUTTON0, BUTTON0PIN)) //START
	//{
		//start_button = !start_button;	//toggle
		//OCR3C = (start_button) ? 250 : 0;	// 250 : 모터 회전의 기본 값(중간 speed), 0:stop
	//}
	//
	//else if (get_button(BUTTON1, BUTTON1PIN)) //speed up
	//{
		//OCR3C = (OCR3C >= 250) ? 250 : OCR3C + 20;
	//}
	//
	//else if (get_button(BUTTON2, BUTTON2PIN)) //speed down
	//{
		//OCR3C = (OCR3C <= 70) ? 70 : OCR3C - 20;
	//}
	//
	//else if (get_button(BUTTON3, BUTTON3PIN)) //회전 방향
	//{
		//forward = !forward;				//회전 TOGGLE
		//PORTF &= ~(1 << 6 | 1 << 7);	// IN1 IN2 RESET
		//PORTF = (forward) ? PORTF | 1 << 6 : PORTF | 1 << 7;
	//}
//}