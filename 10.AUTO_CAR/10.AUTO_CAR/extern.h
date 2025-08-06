/*
 * extern.h
 *
 * Created: 2025-03-20 오전 11:29:56
 *  Author: user
 */ 


#ifndef EXTERN_H_
#define EXTERN_H_
//button
extern void init_button(void);
extern int get_button(int button_num, int button_pin);
extern void auto_mode_check(void);
//timer
extern void init_timer1(void);
extern void UART0_transmit(uint8_t data);

//pwm
extern void init_L298N(void);
extern void stop(void);
extern void forward(int speed);
extern void backward(int speed);
extern void turn_left(int speed);
extern void turn_right(int speed);
extern void turn_back_left(int speed);
extern void turn_back_right(int speed);
extern void set_motor_speed(int left_speed, int right_speed);
extern void set_motor_backward_speed(int left_speed, int right_speed);

// speaker
extern int washing_machine[];
extern int washing_machine_beat[];
extern void init_speaker(void);
extern uint8_t buzzer_mode;  
//led
extern void init_led(void);

//fnd
extern int fnd_main(void);
extern void init_uart0(void);
extern void UART0_transmit(uint8_t data);
extern void pc_command_processing(void);
extern void init_fnd(void);
extern void fnd_display(void);
extern volatile uint16_t msec_count;
extern volatile uint16_t fnd_operate;
//ultrasonic
extern void init_ultrasonic(void);
extern void distance_ultrasonic(void);
extern volatile int ultrasonic_dist_left;
extern volatile int ultrasonic_dist_forward;
extern volatile int ultrasonic_dist_right;
extern ultrasonic_trigger_left(void);
extern ultrasonic_trigger_front(void);
extern ultrasonic_trigger_right(void);
//UART
extern void (*funcs[])(void);

extern volatile uint8_t bt_data;
extern volatile uint8_t rx_message_received;
extern int func_index;
//dht
extern void dht11_main(void);

//I2C
extern void I2C_LCD_mode_EMERGENCY(void);
extern void I2C_LCD_mode_MANUAL(void);
extern void I2C_LCD_mode_AUTO(void);
extern void I2C_LCD_init(void);
extern volatile uint16_t I2C_LCD_clear_timer;

//main
extern void manual_mode(void);
extern void auto_mode(void);
#endif /* EXTERN_H_ */