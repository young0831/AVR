#include "def.h"

int fnd_main(void);
extern void make_pwm_led_control(void);
void MIN_SEC_WATCH_display(void);
void ST_display(void);
void HG_display(void);
void TS_display(void);
void FIN_display(void);
void STOP_display(void);
void forward_circle_display(void);
void backward_circle_display(void);
void sec_time_up(void);
// ms 카운트 변수
uint32_t ms_count = 0;
volatile uint32_t sec_count = 0;

// 외부 변수 및 함수
extern volatile int msec_count;
//extern volatile uint8_t turn_on;
extern volatile uint8_t start_button;
extern volatile uint8_t forward;
extern void Music_Player(int *tone, int *Beats);
extern int washing_machine[];
extern int washing_machine_beat[];

int buzzer_played = 0;  // 부저가 실행되었는지 확인하는 플래그
int fnd_main(void)
{
	

	//if (turn_on)
//	{
		
		if(start_button)
		{
			MIN_SEC_WATCH_display();
			sec_time_up();
			
			if(sec_count % 36 > 24)
			{
				ST_display();
				_delay_ms(1);
			}
			else if(sec_count % 36 > 12)
			{
				HG_display();
				_delay_ms(1);
			}
			else if(sec_count % 36 > 0)
			{
				TS_display();
				_delay_ms(1);
			}
			else
			{
				//turn_on=0;
				start_button = 0;
				FND_DATA_PORT = 0x00;
				if (!buzzer_played && !buzzer_played)
				{
					Music_Player(washing_machine, washing_machine_beat);  // 음악 재생
					buzzer_played = 1;  // 실행된 상태로 변경
					while (buzzer_played) {break;}
				}
			}
		}
		else
		{
			STOP_display();
			_delay_ms(1);
		}
	//}
	//else
	//{
		//sec_count = 35;
		//FND_DATA_PORT = 0x00;
		//
	//}
	//
	return 0;
}


void MIN_SEC_WATCH_display(void) { // MINSEC WATCH
	uint8_t fnd_font[] = {~0xc0, ~0xf9, ~0xa4, ~0xb0, ~0x99, ~0x92, ~0x82, ~0xd8, ~0x80, ~0x90};

	static int digit_select = 0;
	FND_DIGIT_PORT = 0xff;
	sec_count = sec_count % 36; // 1시간(3600초) 초과 방지
	switch (digit_select) {
		case 0:
		FND_DIGIT_PORT = ~(1 << 7);
		FND_DATA_PORT = fnd_font[sec_count % 10];
		break;
		case 1:
		FND_DIGIT_PORT = ~(1 << 6);
		FND_DATA_PORT = fnd_font[(sec_count / 10) % 10];
		break;
		case 2:
		FND_DIGIT_PORT = ~(1 << 5);
		FND_DATA_PORT = fnd_font[sec_count/100 % 10];
		break;
		case 3:
		FND_DIGIT_PORT = ~(1 << 4);
		FND_DATA_PORT = fnd_font[(sec_count / 100) % 10];
		break;
	}

	digit_select = (digit_select + 1) % 4;
}


void forward_circle_display(void) { //정방향
	uint8_t fnd_font0[] = {~0xf7, ~0xf7, ~0xf7, ~0xf7, ~0xf7, ~0xf7, ~0xf7, ~0xf7, ~0xf7, ~0xf6, ~0xf4, ~0xf0};
	uint8_t fnd_font1[] = {~0xff, ~0xf7, ~0xf7, ~0xf7, ~0xf7, ~0xf7, ~0xf7, ~0xf7, ~0xf6, ~0xf6, ~0xf6, ~0xf6};
	uint8_t fnd_font2[] = {~0xff, ~0xff, ~0xf7, ~0xf7, ~0xf7, ~0xf7, ~0xf7, ~0xf6, ~0xf6, ~0xf6, ~0xf6, ~0xf6};
	uint8_t fnd_font3[] = {~0xff, ~0xff, ~0xff, ~0xf7, ~0xe7, ~0xc7, ~0xc6, ~0xc6, ~0xc6, ~0xc6, ~0xc6, ~0xc6};
	
	static int digit_select = 0;
	
	FND_DIGIT_PORT = 0xff;
	
	switch (digit_select) {
		case 0: FND_DIGIT_PORT = ~(1 << 3); FND_DATA_PORT = fnd_font0[sec_count % 12]; break;
		case 1: FND_DIGIT_PORT = ~(1 << 2); FND_DATA_PORT = fnd_font1[sec_count % 12]; break;
		case 2: FND_DIGIT_PORT = ~(1 << 1); FND_DATA_PORT = fnd_font2[sec_count % 12]; break;
		case 3: FND_DIGIT_PORT = ~(1 << 0); FND_DATA_PORT = fnd_font3[sec_count % 12]; break;
	}
	digit_select = (digit_select + 1) % 4;
}

void backward_circle_display(void) { //역방향
	uint8_t fnd_font0[] = {~0xfb, ~0xf9, ~0xf8, ~0xf8, ~0xf8, ~0xf8, ~0xf8, ~0xf8, ~0xf8, ~0xf8, ~0xf8, ~0xf0};
	uint8_t fnd_font1[] = {~0xff, ~0xff, ~0xff, ~0xfe, ~0xfe, ~0xfe, ~0xfe, ~0xfe, ~0xfe, ~0xfe, ~0xf6, ~0xf6};
	uint8_t fnd_font2[] = {~0xff, ~0xff, ~0xff, ~0xff, ~0xfe, ~0xfe, ~0xfe, ~0xfe, ~0xfe, ~0xf6, ~0xf6, ~0xf6};
	uint8_t fnd_font3[] = {~0xff, ~0xff, ~0xff, ~0xff, ~0xff, ~0xfe, ~0xde, ~0xce, ~0xc6, ~0xc6, ~0xc6, ~0xc6};
	
	static int digit_select = 0;
	
	FND_DIGIT_PORT = 0xff;
	
	switch (digit_select) {
		case 0: FND_DIGIT_PORT = ~(1 << 3); FND_DATA_PORT = fnd_font0[sec_count % 12]; break;
		case 1: FND_DIGIT_PORT = ~(1 << 2); FND_DATA_PORT = fnd_font1[sec_count % 12]; break;
		case 2: FND_DIGIT_PORT = ~(1 << 1); FND_DATA_PORT = fnd_font2[sec_count % 12]; break;
		case 3: FND_DIGIT_PORT = ~(1 << 0); FND_DATA_PORT = fnd_font3[sec_count % 12]; break;
	}
	digit_select = (digit_select + 1) % 4;
}

void ST_display(void) { //세탁
	
	static int digit_select = 0;
	FND_DIGIT_PORT = 0xff;
	switch (digit_select) {
		case 0: FND_DIGIT_PORT = ~(1 << 3); FND_DATA_PORT = ~0xBF; break;
		case 1: FND_DIGIT_PORT = ~(1 << 2); FND_DATA_PORT = ~0x87; break;
		case 2: FND_DIGIT_PORT = ~(1 << 1); FND_DATA_PORT = ~0x92; break;
		case 3: FND_DIGIT_PORT = ~(1 << 0); FND_DATA_PORT = ~0xBF; break;
	}
	
	digit_select = (digit_select + 1) % 4;
}

void HG_display(void) { //행굼
	
	static int digit_select = 0;
	FND_DIGIT_PORT = 0xff;
	switch (digit_select) {
		case 0: FND_DIGIT_PORT = ~(1 << 3); FND_DATA_PORT = ~0xBF; break;
		case 1: FND_DIGIT_PORT = ~(1 << 2); FND_DATA_PORT = ~0x90; break;
		case 2: FND_DIGIT_PORT = ~(1 << 1); FND_DATA_PORT = ~0x8B; break;
		case 3: FND_DIGIT_PORT = ~(1 << 0); FND_DATA_PORT = ~0xBF; break;
	}
	
	digit_select = (digit_select + 1) % 4;
}

void TS_display(void) { //탈수
	
	static int digit_select = 0;
	FND_DIGIT_PORT = 0xff;
	switch (digit_select) {
		case 0: FND_DIGIT_PORT = ~(1 << 3); FND_DATA_PORT = ~0xBF; break;
		case 1: FND_DIGIT_PORT = ~(1 << 2); FND_DATA_PORT = ~0x92; break;
		case 2: FND_DIGIT_PORT = ~(1 << 1); FND_DATA_PORT = ~0x87; break;
		case 3: FND_DIGIT_PORT = ~(1 << 0); FND_DATA_PORT = ~0xBF; break;
	}
	digit_select = (digit_select + 1) % 4;
}

void FIN_display(void) { //STOP
	static int digit_select = 0;
	
	FND_DIGIT_PORT = 0xFF;
	
	switch (digit_select) {
		case 0: FND_DIGIT_PORT = ~(1 << 3); FND_DATA_PORT = ~0x7F; break;
		case 1: FND_DIGIT_PORT = ~(1 << 2); FND_DATA_PORT = ~0xAB; break;
		case 2: FND_DIGIT_PORT = ~(1 << 1); FND_DATA_PORT = ~0xF9; break;
		case 3: FND_DIGIT_PORT = ~(1 << 0); FND_DATA_PORT = ~0x8E; break;
	}
	digit_select = (digit_select + 1) % 4;
}

void STOP_display(void) { //STOP
	static int digit_select = 0;
	
	FND_DIGIT_PORT = 0xFF;
	
	switch (digit_select) {
		case 0: FND_DIGIT_PORT = ~(1 << 3); FND_DATA_PORT = ~0x0C; break;
		case 1: FND_DIGIT_PORT = ~(1 << 2); FND_DATA_PORT = ~0xC0; break;
		case 2: FND_DIGIT_PORT = ~(1 << 1); FND_DATA_PORT = ~0x07; break;
		case 3: FND_DIGIT_PORT = ~(1 << 0); FND_DATA_PORT = ~0x92; break;
	}
	digit_select = (digit_select + 1) % 4;
}

void init_fnd(void)
{
	FND_DATA_DDR = 0xff;  // 출력 모드로 설정
	FND_DIGIT_DDR |= 1 <<  FND_DIGIT_D0 | 1 << FND_DIGIT_D1 | 1 << FND_DIGIT_D2
	| 1 << FND_DIGIT_D3 |1 << FND_DIGIT_D4 | 1 << FND_DIGIT_D5 | 1 << FND_DIGIT_D6
	| 1 << FND_DIGIT_D7; //fnd 각 자릿수 출력모드
	FND_DATA_PORT = 0x00;   // fnd를 all off
}

void sec_time_up(void)
{
	_delay_ms(1);
	msec_count++;
	if (msec_count >= 1000)
	{
		msec_count = 0;
		sec_count--;
	}
}