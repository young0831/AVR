#include "fnd.h"

int fnd_main(void);
void MIN_SEC_WATCH_display(void);
void ST_display(void);
void HG_display(void);
void TS_display(void); 
void STOP_display(void);
void forward_circle_display(void);
void backward_circle_display(void);
// ms 카운트 변수
uint32_t ms_count = 0;
volatile uint32_t sec_count = 15;

extern volatile uint8_t turn_on;
// 외부 변수 및 함수
extern volatile int msec_count;
extern volatile uint8_t start_button;
volatile uint8_t forward;
extern volatile uint8_t mode;
extern void Music_Player(int *tone, int *Beats);
extern volatile int washing_machine[];
extern volatile int washing_machine_beat[];
void all_init(void);

int buzzer_played = 0;  // 부저가 실행되었는지 확인하는 플래그
int fnd_main(void)
{
	if(turn_on)
	{
		mode_choice();
		if(start_button)
		{
			MIN_SEC_WATCH_display();
			_delay_ms(1);
			if(sec_count > 0)
			{
					forward_circle_display();
					_delay_ms(1);
			}
			else
			{
				all_init();
				if (!buzzer_played)
				{
					all_init();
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
	}
	else
	{
		all_init();
	}
	return 0;
}


void MIN_SEC_WATCH_display(void) { // MINSEC WATCH
	uint8_t fnd_font[] = {~0xc0, ~0xf9, ~0xa4, ~0xb0, ~0x99, ~0x92, ~0x82, ~0xd8, ~0x80, ~0x90};

	static int digit_select1 = 0;
	FND_DATA_PORT = 0xff;
	sec_count = sec_count % 16;
	switch (digit_select1) {
		case 0:
		FND_DIGIT_PORT = ~(1 << 7);
		FND_DATA_PORT = fnd_font[sec_count % 10];
		break;
		case 1:
		FND_DIGIT_PORT = ~(1 << 6);
		FND_DATA_PORT = fnd_font[(sec_count / 10) % 10];
		break;
	}

	digit_select1 = (digit_select1 + 1) % 2;
}


void forward_circle_display(void) { //정방향
	uint8_t fnd_font2[] = {~0xff, ~0xff, ~0xff, ~0xff, ~0xf7, ~0xf3, ~0xf1, ~0xf0, ~0xf0};
	uint8_t fnd_font3[] = {~0xff, ~0xdf, ~0xcf, ~0xc7, ~0xc7, ~0xc7, ~0xc7, ~0xc7, ~0x62};
	
	static int digit_selectf = 0;
	
	FND_DATA_PORT = 0xff;
	
	switch (digit_selectf) {
		case 0: FND_DIGIT_PORT = ~(1 << 5); FND_DATA_PORT = fnd_font2[sec_count % 9]; break;
		case 1: FND_DIGIT_PORT = ~(1 << 4); FND_DATA_PORT = fnd_font3[sec_count % 9]; break;
	}
	digit_selectf = (digit_selectf + 1) % 2;
}

void backward_circle_display(void) { //역방향
	uint8_t fnd_font2[] = {~0xff, ~0xff, ~0xfe, ~0xfc, ~0xf8, ~0xf0, ~0xf0, ~0xf0, ~0xf0};
	uint8_t fnd_font3[] = {~0xff, ~0xfe, ~0xfe, ~0xfe, ~0xfe, ~0xfe, ~0xf6, ~0xe6, ~0x62};
	
	static int digit_selectb = 0;
	
	FND_DATA_PORT = 0xff;
	
	switch (digit_selectb) {
		case 0: FND_DIGIT_PORT = ~(1 << 5); FND_DATA_PORT = fnd_font2[sec_count % 9]; break;
		case 1: FND_DIGIT_PORT = ~(1 << 4); FND_DATA_PORT = fnd_font3[sec_count % 9]; break;
	}
	digit_selectb = (digit_selectb + 1) % 2;
}

void ST_display(void) { //세탁
	
	static int digit_select_st = 0;
	FND_DATA_PORT = 0xff;
	switch (digit_select_st) {
		case 0: FND_DIGIT_PORT = ~(1 << 3); FND_DATA_PORT = ~0xBF; break;
		case 1: FND_DIGIT_PORT = ~(1 << 2); FND_DATA_PORT = ~0x87; break;
		case 2: FND_DIGIT_PORT = ~(1 << 1); FND_DATA_PORT = ~0x92; break;
		case 3: FND_DIGIT_PORT = ~(1 << 0); FND_DATA_PORT = ~0xBF; break;
	}
	
	digit_select_st = (digit_select_st + 1) % 4;
}

void HG_display(void) { //행굼
	
	static int digit_select_hg = 0;
	FND_DATA_PORT = 0xff;
	switch (digit_select_hg) {
		case 0: FND_DIGIT_PORT = ~(1 << 3); FND_DATA_PORT = ~0xBF; break;
		case 1: FND_DIGIT_PORT = ~(1 << 2); FND_DATA_PORT = ~0x90; break;
		case 2: FND_DIGIT_PORT = ~(1 << 1); FND_DATA_PORT = ~0x8B; break;
		case 3: FND_DIGIT_PORT = ~(1 << 0); FND_DATA_PORT = ~0xBF; break;
	}
	
	digit_select_hg = (digit_select_hg + 1) % 4;
}

void TS_display(void) { //탈수
	
	static int digit_select_ts = 0;
	FND_DATA_PORT = 0xff;
	switch (digit_select_ts) {
		case 0: FND_DIGIT_PORT = ~(1 << 3); FND_DATA_PORT = ~0xBF; break;
		case 1: FND_DIGIT_PORT = ~(1 << 2); FND_DATA_PORT = ~0x92; break;
		case 2: FND_DIGIT_PORT = ~(1 << 1); FND_DATA_PORT = ~0x87; break;
		case 3: FND_DIGIT_PORT = ~(1 << 0); FND_DATA_PORT = ~0xBF; break;
	}
	digit_select_ts = (digit_select_ts + 1) % 4;
}

void STOP_display(void) { //STOP
	static int digit_select_stop = 0;
	
	FND_DATA_PORT = 0xff;
	
	switch (digit_select_stop) {
		case 0: FND_DIGIT_PORT = ~(1 << 7); FND_DATA_PORT = ~0x0C; break;
		case 1: FND_DIGIT_PORT = ~(1 << 6); FND_DATA_PORT = ~0xC0; break;
		case 2: FND_DIGIT_PORT = ~(1 << 5); FND_DATA_PORT = ~0x07; break;
		case 3: FND_DIGIT_PORT = ~(1 << 4); FND_DATA_PORT = ~0x92; break;
	}
	digit_select_stop = (digit_select_stop + 1) % 4;
}


void mode_choice(void)
{
	if(mode == 0)		
	{
		PORTA = 0x01;   // LED 0번 출력
		ST_display();
		_delay_ms(1);
	}
	else if(mode == 1)
	{
		PORTA = 0x02;
		HG_display();
		_delay_ms(1);
	}
	else if (mode == 2)
	{
		PORTA = 0x04;
		TS_display();
		_delay_ms(1);
	}
	
}


void init_fnd(void)
{
	FND_DATA_DDR = 0xff;  // 출력 모드로 설정
	FND_DIGIT_DDR |= 1 <<  FND_DIGIT_D0 | 1 << FND_DIGIT_D1 | 1 << FND_DIGIT_D2
	| 1 << FND_DIGIT_D3 |1 << FND_DIGIT_D4 | 1 << FND_DIGIT_D5 | 1 << FND_DIGIT_D6
	| 1 << FND_DIGIT_D7; //fnd 각 자릿수 출력모드
	FND_DATA_PORT = 0x00;   // fnd를 all off
}

void all_init(void)
{
	turn_on=0;
	start_button = 0;
	sec_count = 15;
	mode = 0;
	OCR3C = 0;
	PORTA=0x00;
	FND_DATA_PORT = 0x00;
}