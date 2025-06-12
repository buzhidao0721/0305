#include "optocoupler_detection.h"
#include "at32f403a_407.h" 
#include "freertos.h" 
#include "HX711.h"
#include "infusion.h"

//������״̬
uint8_t now_optocoupler_state; 


static void update_pressure__ad(void)
{
   sensorpack.DownPressure = Read_HX712_A()>>9;  //下压�?
   sensorpack.UpPressure = Read_HX712_B()>>9;    //上压�?
}


//����io��ʼ��������Ÿ���   PD12
void optocoupler_io_init(void)
{
	 gpio_init_type  gpio_init_struct = {0};
 
     /* enable the gpio clock */
	 crm_periph_clock_enable(CRM_GPIOD_PERIPH_CLOCK, TRUE);

     // PB10 DOWN KEY
     gpio_init_struct.gpio_pins = GPIO_PINS_12;
     gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;
     gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
     gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
     gpio_init(GPIOD, &gpio_init_struct);
}


//��ȡ�����ź�
static uint8_t get__optocoupler_signal(void)
{
  return gpio_input_data_bit_read(GPIOD,GPIO_PINS_12);
}


void optocoupler_process_callback(void)
{
  
   if(now_optocoupler_state==1||now_optocoupler_state==2){ //����״̬
	   
	 //����ѹ��������
     update_pressure__ad();   
   }

}


BladeStates get_optocoupler_states(void)
{
	return now_optocoupler_state;	
}

#if debug
BladeStates detect_blades(void) {
     static unsigned int highTime = 0;  // 当前高电平时间
    static unsigned int prevHighTime = 0;  // 前一个周期的高电平时间
    static unsigned int startTime = 0;  // 高电平开始时间
    static unsigned int lastChangeTime = 0; // 上次状态改变的时间
    static unsigned int lastStopTime = 0; // 上次发送停止值的时间
    static unsigned char isHigh = 0;  // 当前电平状态
    static unsigned char isFirstBlade = 0; // 是否检测到首个叶片
    static int bladeCount = 0;  // 叶片计数
    const float thresholdFactor = 1.3;  // 阈值系数

    uint8_t state = get__optocoupler_signal();
    unsigned int currentTime = xTaskGetTickCount(); //ϵͳʱ��
    BladeStates result = NO_CHANGE;

    if (state == 1 && !isHigh) {
        // ��⵽�ߵ�ƽ��ʼ
        isHigh = 1;
        startTime = currentTime;
    } else if (state == 0 && isHigh) {
        // ��⵽�ߵ�ƽ����
        isHigh = 0;
        highTime = currentTime - startTime;

        if (highTime > prevHighTime * thresholdFactor) {
            // ��⵽��ʼ��
            isFirstBlade = 1;
            bladeCount = 1;			
			now_optocoupler_state = FIRST_BLADE_DETECTED; //��ʼ��			
            result = FIRST_BLADE_DETECTED;
            optocoupler_process_callback();
        } else {
            if (isFirstBlade) {
                bladeCount++;
				now_optocoupler_state = BLADE_DETECTED; //������			
                result = BLADE_DETECTED;
                 optocoupler_process_callback();
                if (bladeCount == 7) {
                    bladeCount = 0;
                }
            }
        }
        prevHighTime = highTime;
        lastChangeTime = currentTime;
    }

    // ÿ1�뷵��һ��ֵֹͣ
    if (currentTime - lastStopTime >= 1000) {
        if (currentTime - lastChangeTime >= 1000) {
//            printf("Stopped\r\n");
			now_optocoupler_state = STOPPED; //ֹͣ��
			
            result = STOPPED;
            optocoupler_process_callback();
        }
        lastStopTime = currentTime;
    }
    return result;
}

#else

BladeStates detect_blades(void) {
     static unsigned int highTime = 0;  // 当前高电平时间
    static unsigned int prevHighTime = 0;  // 前一个周期的高电平时间
    static unsigned int startTime = 0;  // 高电平开始时间
    static unsigned int lastChangeTime = 0; // 上次状态改变的时间
    static unsigned int lastStopTime = 0; // 上次发送停止值的时间
    static unsigned char isHigh = 0;  // 当前电平状态
    static unsigned char isFirstBlade = 0; // 是否检测到首个叶片
    static int bladeCount = 0;  // 叶片计数
    const float thresholdFactor = 2;  // 阈值系数

    unsigned char state = get__optocoupler_signal();
    unsigned int currentTime = xTaskGetTickCount();
//	unsigned int currentTime = get_ms_tick();
    BladeStates result = NO_CHANGE;

    if (state == 1 && !isHigh) {
        // 检测到高电平开始
        isHigh = 1;
        startTime = currentTime;
    } else if (state == 0 && isHigh) {
        // 检测到高电平结束
        isHigh = 0;
        highTime = currentTime - startTime;

        if (highTime > prevHighTime * thresholdFactor) {
            // 检测到起始点
            isFirstBlade = 1;
            bladeCount = 1;
            now_optocoupler_state =1;
//            printf("First Blade Detected\r\n");
			// send_motor_state(0xCC);
            result = FIRST_BLADE_DETECTED;
        } else {
            if (isFirstBlade) {
                bladeCount++;
//                printf("Blade: %d\r\n", bladeCount);
				// send_motor_state(0x55);
                now_optocoupler_state =2;
                result = BLADE_DETECTED;
                if (bladeCount > 7) {
                    bladeCount = 0;
                }
            }
        }

        prevHighTime = highTime;
        lastChangeTime = currentTime;
    }

    // 每1秒返回一个停止值
    if (currentTime - lastStopTime >= 1000) {
        if (currentTime - lastChangeTime >= 1000) {
//            printf("Stopped\r\n");
			// send_motor_state(0xAA);
            now_optocoupler_state =3;
            result = STOPPED;
        }
        lastStopTime = currentTime;
    }

    return result;
}
#endif



