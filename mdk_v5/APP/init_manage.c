#include "HX711.h"
#include "UltraSonic.h"
#include "battery_manage.h"
#include "motor_manage.h"
#include "audio_manage.h"
#include "init_manage.h"
#include "gpio_manage.h"
#include "clock_manage.h"
#include "timer_manage.h"
#include "OptoCoupler_manage.h"
#include "rtc.h"
#include "voltage_detection.h"
#include "bsp_usb.h"



Battery_Status battery_status = 
{
  0,
  0
};

static calendar_type * time_struct;

void sys_init(void)
{
	delay_init();
	led_gpio_init();
	key_gpio_init();
	power_button_exint_init();
	gpio_HX711_init();
	uart_print_init(115200);
	//uart4_config(9600);
	gpio_switch_init();
	//gpio_bat_control(true);
	gpio_bat_init(2);
	audio_gpio_init();
	tmr4_init();
//	OptoCoupler_init();
	motor_init();
	beep_init(1);
	ultrasonic_init();
	usb_hardware_connect_init();


#if 0
	while(1)
	{
	gpio_init_type gpio_init_struct = {0};
	
	crm_periph_clock_enable(CRM_GPIOA_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_GPIOD_PERIPH_CLOCK,TRUE);
	crm_periph_clock_enable(CRM_GPIOB_PERIPH_CLOCK,TRUE);
	crm_periph_clock_enable(CRM_GPIOC_PERIPH_CLOCK,TRUE);
	crm_periph_clock_enable(CRM_GPIOE_PERIPH_CLOCK,TRUE);
    for (int port = 0; port < 5; port++) 
	{  
        for (int pin = 0; pin < 16; pin++) 
		{
            // 配置引脚为输入模式  
            gpio_init_struct.gpio_pins = (1 << pin); // 设置当前引脚  
            gpio_init_struct.gpio_mode = GPIO_MODE_INPUT; // 输入模式  
            gpio_init_struct.gpio_pull = GPIO_PULL_NONE; // 禁用上拉和下拉  
			gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;	//强驱动

            // 根据端口选择初始化函数  
            switch (port) {  
                case 0:  
                    gpio_init(GPIOA, &gpio_init_struct);  
                    break;  
                case 1:  
                    gpio_init(GPIOB, &gpio_init_struct);  
                    break;  
                case 2:  
                    gpio_init(GPIOC, &gpio_init_struct);  
                    break;  
				case 3:  
					gpio_init(GPIOD, &gpio_init_struct);  
                    break; 
				case 4:  
					gpio_init(GPIOE, &gpio_init_struct); 
                    break; 
                default:  
                    break; 
			}
		}
	}
	}
	gpio_bits_write(GPIOB,GPIO_PINS_4,false);
#endif
	
	/* 电压检测 */
//	chip_voltage_detection();
//  chip_voltage_detection_dma_config();
	
//	exint_line1_config();
//  exint_line2_config();
	
//	vtaskmanage(1);
	
	
}




























