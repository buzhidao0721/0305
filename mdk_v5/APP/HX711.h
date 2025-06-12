#ifndef _HX711_H_
#define _HX711_H_
#include "at32f403a_407_board.h"




uint32_t Read_HX712_A(void);
uint32_t Read_HX712_B(void) ;
unsigned int process_adc_L_val(unsigned int val);
unsigned int process_adc_R_val(unsigned int val);
static unsigned int pressure_get_average(unsigned int *val, unsigned int num);
void gpio_HX711_init(void);





























#endif
