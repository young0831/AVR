/*
 * button.c
 *
 * Created: 2025-03-05 오후 2:30:27
 *  Author: microsoft
 */ 
#include "button.h"
#include "extern.h"
#include "led.h"
#include "def.h"
// 버튼 초기화(방향설정: 입력)
// DDRD 76543210
//       1010    초기값     
//      10000111 &  
// DDRD &= 0x87     // 3.4.5.6을 input으로 설정을 한다. (1) 가독성이 떨어 진다. (code 해석이 어렵다)
//													  (2) port를 변경시 프로그램 수정이 어렵다.    
void init_button(void);
int get_button(int button_num, int button_pin);
void auto_mode_check(void);                                                
void init_button(void)
{
	BUTTON_DDR &= ~( 1 << BUTTON0PIN );
}
// 예) 
// BUTTON0 : S/W 번호  --> button_num
// BUTTON0PIN : button_pin  
// 리턴값 : 1 :  버튼을 눌렀다 떼면 1을 return 
//          0 :  ide 

int get_button(int button_num, int button_pin)
{
	static unsigned char button_status[BUTTON_NUMER] = {BUTTON_RELEASE};	
	// 	지역 변수에 static을 쓰면 전역 변수처럼 함수를 빠져 나갔다 다시 들어 와도 값을 유지 한다.  
	int currtn_state;
	
	currtn_state = BUTTON_PIN & (1 << button_pin);   // 버튼을 읽는다. 
	if (currtn_state && button_status[button_num] == BUTTON_RELEASE)  // 버튼이 처음 눌려진 noise high 
	{
		_delay_ms(60);   // noise가 지나가기를 기다린다. 
		button_status[button_num] = BUTTON_PRESS;   // noise가 지나간 상태의 High 상태 
		return 0;   // 아직은 완전히 눌렸다 떼어진 상태가 아니다. 
	}
	else if (currtn_state==BUTTON_RELEASE && button_status[button_num] == BUTTON_PRESS)
	{
		_delay_ms(60);
		button_status[button_num] = BUTTON_RELEASE;   // 다음 버튼 체크를 위해서 초기화
		return 1;   // 완전히 1번 눌렸다 떼어진 상태로 인정		
	}
	
	return 0;   // 버튼이 open상태 
}

void auto_mode_check(void) // 버튼 체크 및 모드 전환
{
	static uint8_t button_state = 0;
	static uint8_t last_mode = 255; // 처음엔 절대 나올 수 없는 값

	// 버튼이 눌렸을 때 상태 변경
	if(get_button(BUTTON0, BUTTON0PIN))
	{
		button_state++;
		button_state %= 3; // 0, 1, 2 상태 순환
	}

	if (button_state != last_mode)  // 상태가 바뀌었을 때만
	{
		last_mode = button_state;

		if (button_state == 0) // 수동 모드
		{
			AUTO_RUN_LED_PORT |= (1 << AUTO_RUN_LED_PIN);
			func_index = MANUAL_MODE;
			I2C_LCD_mode_MANUAL();
			buzzer_mode = BUZZER_NONE;
		}
		else if (button_state == 1)
		{
			AUTO_RUN_LED_PORT &= ~(1 << AUTO_RUN_LED_PIN);
			func_index = AUTO_MODE;
			I2C_LCD_mode_AUTO();
			buzzer_mode = BUZZER_NONE;
		}
		else if (button_state == 2) // 자동 모드 (소방차)
		{
			AUTO_RUN_LED_PORT &= ~(1 << AUTO_RUN_LED_PIN);
			func_index = AUTO_MODE;
			I2C_LCD_mode_DAERI();
			buzzer_mode = DAERI_SONG;
		}
	}
}
