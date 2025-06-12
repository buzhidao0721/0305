/**
  **************************************************************************
  * @file     main.c
  * @brief    main program
  **************************************************************************
  *       tmr1 2 6用于超声
  * 	  tmr12 用于pwm输出beep
  * 	  tmr3 用于电机
  *       tmr5用于ui  tmr13用于lcd背光亮度调节
  *
  * 	  usart1用于串口打印
  * 	  usart4用于与HC89F0421A沟通光耦信息
  * 	  usart6用于控制电机
  *
  *
  * 	  exint_line0 PA0 用于电源键产生外部中断  exint_line3 PE3 用来检测电池status
  * 	  exint_line14 PB14 用于控制超声

  *
  **************************************************************************
  */

#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "at32f403a_407.h"
#include "at32f403a_407_board.h"
#include "FreeRTOS.h"
#include "task.h"
#include "define.h"
#include "clock_manage.h"
#include "timer_manage.h"
#include "init_manage.h"
#include "audio_manage.h"
#include "motor_manage.h"
#include "key_manage.h"
#include "battery_manage.h"
#include "bsp_lcd_xmc.h"
#include "HX711.h"
#include "bsp_qspi_flash.h"
#include "gt.h"
#include "ui.h"
#include "touch.h"
#include "vp_button.h"
#include "alarm.h"
#include "gpio_manage.h"

#include "my_flash.h"
#include "sleep_mode.h"
#include "voltage_detection.h"
#include "battery_manage.h"
#include "bsp_usb.h"
#include "optocoupler_detection.h"

extern __IO uint16_t adc1_ordinary_valuetab[1];
extern __IO uint16_t vmor_flag_index;  //voltage monitor flag

TaskHandle_t hardware_handler;
TaskHandle_t lvgl_handler;
TaskHandle_t fast_handler;
TaskHandle_t power_off_fun_handler;

/*hardware task*/
void hardware_task_function(void *pvParameters);
/*lvgl task*/
void lvgl_task_function(void *pvParameters);
/*fast task*/
void fast_task_function(void *pvParameters);

Button_t *UpButton;
Button_t *DownButton;
Button_t *PowerButton;

static _Bool poweron=true;
tp_dev_t *tp_dev;

__IO uint8_t   DeviceFlag=DEVICE_STATUP;
__IO uint32_t  MotorRunFlag=MOTOR_STOP;
__IO uint32_t  ModeDeviceFlag=syringe;
__IO uint32_t  WakeupTime=50;
static bool PowerFlag = false;
uint8_t dc_Power_off_flag;
uint32_t spi_wr(uint8_t * data_write, uint32_t len_write, uint8_t * data_read, uint32_t len_read)
{
	uint32_t ReadAddr;
	ReadAddr = *(data_write + 1) << 16;
	ReadAddr += *(data_write + 2) << 8;
	ReadAddr += *(data_write + 3);
	spiflash_read(data_read, ReadAddr , len_read );
    return 1;
}


void _flush_cb(struct _gt_disp_drv_s * drv, gt_area_st * area, gt_color_t * color)		//LCD颜色显示
{
	gt_size_t x=area->x,y=area->y;
	uint16_t w = area->w,h = area->h;
	uint32_t i = 0 , len = w*h;

	bsp_lcd_set_block(LCD_XMC_OFFSET_X + x, LCD_XMC_OFFSET_Y + y, LCD_XMC_OFFSET_X + x + w - 1, LCD_XMC_OFFSET_Y + y + h - 1);
	for(i = 0 ; i < len ; ++i)
	{
		bsp_lcd_write_2_data(color->full);
		color++;
	}
}

uint8_t touch_state = GT_INDEV_STATE_RELEASED;

void read_cb(struct _gt_indev_drv_s * indev_drv, gt_indev_data_st * data)
{
	// GT_LOGD(GT_LOG_TAG_TP , "point in: x: %d , y: %d , state = %d\r\n", data->point.x , data->point.y , data->state);
#if 1
    if(!tp_dev->read_point()){
		data->state = GT_INDEV_STATE_RELEASED;
        data->point.x = tp_dev->point.x;
        data->point.y = tp_dev->point.y;
    	touch_state = data->state;
		return;
	}
#endif

    data->point.x = tp_dev->point.x;
	data->point.y = tp_dev->point.y;
	data->state = tp_dev->point.status == TP_STATE_RELEASED ? GT_INDEV_STATE_RELEASED : GT_INDEV_STATE_PRESSED;

	//usb_print("x=%d,y=%d\r\n",tp_dev->point.x,tp_dev->point.y);
    // 记录当前触摸状态
    touch_state = data->state;

	// GT_LOGD(GT_LOG_TAG_TP , "point: x: %d , y: %d , state = %d\r\n", data->point.x , data->point.y , data->state);
}

void read_cb_btn(struct _gt_indev_drv_s * indev_drv, gt_indev_data_st * data)
{
    uint8_t status = 0;
	//status = KEY_Scan(1);
	if (status) {
		data->btn_id = status;
		data->state = GT_INDEV_STATE_PRESSED;
	}
	else {
		data->state = GT_INDEV_STATE_RELEASED;
	}
}
// void HardFault_Handler(void)
// {
// 	int i = 0;
// 	while(1){
// 		led_on(ARM_YLED);
// 		for(i =0;i<2000000;i++);
// 		led_off(ARM_YLED);
// 		for(i=0;i<2000000;i++);
// 	}
// }



void weak_up(void)		//唤醒启动
{
	if(PowerFlag != true)
	PowerFlag = true;
	usb_print("open\r\n");
	/* config vector table offset */
	nvic_vector_table_set(NVIC_VECTTAB_FLASH, 0x00000);

	system_clock_config(USE_240MHZ);

	nvic_priority_group_config(NVIC_PRIORITY_GROUP_4);

	__enable_irq();

	sys_init();
	usb_msc_cdc_config();  /* USB配置 */

	Button_Process();

	taskENTER_CRITICAL();

	/*create task for hardware*/
	xTaskCreate(hardware_task_function,"hardware_task",512,NULL,2,&hardware_handler);		//一些传感器检测

	xTaskCreate(lvgl_task_function,"lvgl_task",5120,NULL,5,&lvgl_handler);				//lvgl

	/*create fast task*/
	xTaskCreate(fast_task_function,"fast_task",512,NULL,3,&fast_handler);			//三个按键

	/* exit critical */
	taskEXIT_CRITICAL();

	NowAlarmMessageinit();

	/* start  scheduler */
	vTaskStartScheduler();
}


uint8_t Drug_change_flag ;

/* 检测药品数量是否有变化 有变化返回 1 */
uint8_t monitor_Drug_change(void) {
    static uint32_t previousDrugListNum = 0;
    static uint8_t firstCall = 1; // 标志位，用于标识是否是第一次调用

	uint32_t currentDrugListNum = getNowDrugListNum();		//获取当前节点数

    if (firstCall) {
        // 第一次调用时，仅更新 previousDrugListNum，但不做变化检测
        previousDrugListNum = currentDrugListNum;
        firstCall = 0; // 更新标志位，表示后续不再是第一次调用
        return 0; // 表示没有变化
    }

    if (currentDrugListNum != previousDrugListNum) {
        //printf("Drug list number changed from %d to %d\n", previousDrugListNum, currentDrugListNum);
        previousDrugListNum = currentDrugListNum;
		Drug_change_flag = 1;
        return 1; // 表示有变化
    }

    return 0; // 表示没有变化
}


/**
  * @brief  main function.
  * @param  none
  * @retval none
  */
int main(void)
{
    //开机就进入低功耗，按键唤醒开机，RTC唤醒检测电源
    low_power_consumption();
}


/*hradware task function*/
void hardware_task_function(void *pvParameters)
{
	extern int GlevelOld;

	uint32_t A_Dswitchover = 0;					//压力检测通道切换
	while(1)
	{
		#if 0
		UBaseType_t freestack;
		freestack=uxTaskGetStackHighWaterMark(lvgl_handler);
		printf("task = %d\n",freestack);
		#endif

		//switch detect
		sensorpack.RightKnobStatus = !gpio_input_data_bit_read(GPIOD,GPIO_PINS_10);				//右旋按钮
		// sensorpack.RightKnobStatus = SET;


		//�ɼ�ѹ��
		//usb_print("TemporaryDownPressure = %d\r\n",TemporaryDownPressure);
		#if 0
		if(A_Dswitchover == false)
		{
			sensorpack.DownPressure = process_adc_L_val(Read_HX712_A()>>9);
			usb_print("sensorpack.DownPressure = %d\r\n",sensorpack.DownPressure);
			A_Dswitchover = true;
		}
		else
		{
			sensorpack.UpPressure = process_adc_R_val(Read_HX712_B()>>9);
			// usb_print("sensorpack.UpPressure = %d\r\n",sensorpack.UpPressure);
			A_Dswitchover = false;
		}
		#else

		sensorpack.DownPressure = process_adc_L_val(Read_HX712_A()>>9);
		delay_ms(10);
		sensorpack.UpPressure = process_adc_R_val(Read_HX712_B()>>9);

		#endif

		//电池电量检测
		//while(vmor_flag_index == 0);

		// if(sensorpack.batterystatus == 3)
		// sensorpack.voltagevalue = 0;
		// else
		sensorpack.voltagevalue = getVoltageADCValue();

		//灯光报警检测
		//if(InfusionNow.alarmmsg != ALARM_MAX)
			led_control(GetNowAlarmLeve1l(&InfusionNow.glevel));
	  	//usb_print("usb print test\r\n");

		monitor_Drug_change();		//检测药品数量

		pwc_battery_powered_domain_access(TRUE);

		vTaskDelay(1000);
	}
}


uint8_t transfusion_clamp_flag;

uint8_t prev_state = 0;
uint8_t current_state = 0;
extern char optocoupler_signal_state;

#if debug
void transfusion_clamp_fun(void)					//光耦初始位置校准
{
	detect_blades();
	if(transfusion_clamp_flag)
    {
		if(MotorControl.status == MOTOR_STOP)
		{
			TMC2226_MotorRun(1,0,4000);		//电机控制
		}
		else if(FIRST_BLADE_DETECTED == get_optocoupler_states())
		{
			TMC2226_MotorStop();
			transfusion_clamp_flag = 0;
		}
 	}
}
#else
void transfusion_clamp_fun(void)					//光耦初始位置校准
{
	if(transfusion_clamp_flag)
    {
		if(MotorControl.status == MOTOR_STOP)
		{
			TMC2226_MotorRun(1,0,4000);
		}
		else if(FIRST_BLADE_DETECTED == detect_blades())
		{
			TMC2226_MotorStop();
			transfusion_clamp_flag = 0;
		}
 	}
}

#endif
extern uint8_t detection_motor_start_point_flag;


/*lvgl task function*/
void lvgl_task_function(void *pvParameters)
{
	pwc_voltage_regulate_set(PWC_REGULATOR_LOW_POWER);
	spiflash_init();
	bsp_lcd_xmc_init();
	tp_dev = touch_init();
	delay_ms(10);
	while(GT_Font_Init() == 0);
	gt_init();
	gt_ui_init();
	tmr5_init();

	//   my_test_fatfs("0:");   /* 内部flash */
	while(1)
	{
		gt_task_handler();

		/* 输液器是否脱落检测 */
		#if debug

		infusion_apparatus_detection();
		#endif
		// usb_config_process();

		// 读取当前GPIO引脚状态
        current_state = gpio_input_data_bit_read(GPIOD, GPIO_PINS_10);

        // 检测上升沿：前一个状态是低电平(0)，当前状态是高电平(1)
        if (prev_state == 0 && current_state == 1) {

          transfusion_clamp_flag = 1;

        }
       // 更新前一个状态
        prev_state = current_state;

		//  transfusion_clamp_fun();

		vTaskDelay(1);
	}
}


/*fast task function*/
void fast_task_function(void *pvParameters)
{
	//upkey init
	UpButton = (Button_t *)malloc(sizeof(Button_t));
	Button_Create("up",UpButton,(void *)at32_up_button_state,0);
	Button_Attach(UpButton,BUTTON_DOWM,(void *)sendUpkeyDownMessageToLvgl);
	Button_Attach(UpButton,BUTTON_LONG,(void *)sendUpkeyLongDownMessageToLvgl);
	Button_Attach(UpButton,BUTTON_UP,(void *)sendUpkeyUpMessageToLvgl);

	DownButton = (Button_t *)malloc(sizeof(Button_t));
	Button_Create("down",DownButton,(void *)at32_down_button_state,0);
	Button_Attach(DownButton,BUTTON_DOWM,(void *)sendDownKeyDownMessageToLvgl);

	PowerButton = (Button_t *)malloc(sizeof(Button_t));
	Button_Create("power",PowerButton,(void *)at32_power_button_state,1);
	Button_Attach(PowerButton,BUTTON_DOWM,(void *)sendPowerKeyDownMessageToLvgl);
	Button_Attach(PowerButton,BUTTON_LONG,(void *)sendPowerKeyLongDownMessageToLvgl);

	while(1)
	{
		Button_Process();

		/* 根据叶片位置更新压力值 */
	    detection_motor_start_point_and_update_pressure();

		// if(USER_BUTTON == at32_button_press())
		// {
		// 	/*保存BPR一个状态标志，表示APP需要跳转到Bootloader */
		// 	bpr_write_flag();
		// }

		#if 0
		if(PowerFlag == false)
		{
			//if(DeviceFlag == DEVICE_STATUP)
			//if(PowerButton->Button_Last_Level == PowerButton->Button_Trigger_Level)
			//if(PowerButton->Button_State == PowerButton->Button_Last_State == BUTTON_DOWM)
			//{
			//	NVIC_SystemReset();
			//	PowerFlag = true;
			//}
			PowerFlag = true;
			vtaskmanage(1);
		}

		if(PowerButton->Button_State == BUTTON_DOWM||PowerButton->Button_Last_State == BUTTON_DOWM)
		{
			PowerFlag = true;
			NVIC_SystemReset();
		}
		#endif
		vTaskDelay(30);
	}
}


extern struct infusionList* infusionlist;
extern struct drugList* druglist;

//保存输液器品牌到flash
void save_infusion_and_drug_to_flash(void)
{
	ParamSetting.drugnumber = druglist->node_number;
	ParamSetting.brandnumber = infusionlist->node_number;
    WriteParamSettingMessageToFlash();
	writeInfusionTubeListToFlash();
    WriteDrugListToFlash();
}

//功耗下不去时，需要解初始化lcd 与touch ic
void lcd_deinit(void)
{
    LCD_RESET_HIGH;
	//pa6  pd0 pd1 pd14 pd15   pe7 pe8 pe9 pe10 pd3 pc3 pd7 pd4 pd5

	gpio_bits_write(GPIOA,GPIO_PINS_6,false);
	gpio_bits_write(GPIOD,GPIO_PINS_0|GPIO_PINS_1|GPIO_PINS_3|GPIO_PINS_4\
	|GPIO_PINS_5|GPIO_PINS_7|GPIO_PINS_14|GPIO_PINS_15,false);
	gpio_bits_write(GPIOE,GPIO_PINS_7|GPIO_PINS_8|GPIO_PINS_9|GPIO_PINS_10,false);
	gpio_bits_write(GPIOC,GPIO_PINS_3,false);

	//touch
	gpio_bits_write(GPIOD,GPIO_PINS_13,false);
	gpio_bits_write(GPIOB,GPIO_PINS_3|GPIO_PINS_4|GPIO_PINS_5|GPIO_PINS_7,false);

	crm_periph_clock_enable(CRM_TMR13_PERIPH_CLOCK,false);
	xmc_nor_sram_enable(XMC_BANK1_NOR_SRAM1, false);
}


void disable_clk_and_irq(void)
{
	//PE0拉低
//	gpio_bat_control(false);
    gpio_bits_write(GPIOC,GPIO_PINS_13,FALSE);

	//pb0 pb1 init
	gpio_bits_write(GPIOB,GPIO_PINS_0,FALSE);
	gpio_bits_write(GPIOB,GPIO_PINS_1,FALSE);

	lcd_deinit();

	//关闭led6  led7
	led_off(ARM_YLED);

	//关闭时钟
	crm_periph_clock_enable(CRM_GPIOA_PERIPH_CLOCK, FALSE);
	crm_periph_clock_enable(CRM_GPIOB_PERIPH_CLOCK, FALSE);
//	crm_periph_clock_enable(CRM_GPIOC_PERIPH_CLOCK, FALSE);
	crm_periph_clock_enable(CRM_GPIOD_PERIPH_CLOCK, FALSE);
	crm_periph_clock_enable(CRM_GPIOE_PERIPH_CLOCK, FALSE);

	crm_periph_clock_enable(PRINT_UART_CRM_CLK, FALSE);
	crm_periph_clock_enable(CRM_UART4_PERIPH_CLOCK, FALSE);

	crm_periph_clock_enable(CRM_TMR4_PERIPH_CLOCK, FALSE);
    crm_periph_clock_enable(CRM_TMR12_PERIPH_CLOCK,FALSE);
	crm_periph_clock_enable(CRM_TMR1_PERIPH_CLOCK, FALSE);
	crm_periph_clock_enable(CRM_TMR2_PERIPH_CLOCK, FALSE);
	crm_periph_clock_enable(CRM_TMR14_PERIPH_CLOCK, FALSE);

	crm_periph_clock_enable(CRM_XMC_PERIPH_CLOCK, FALSE);

	nvic_irq_disable(UART4_IRQn);
	nvic_irq_disable(RTC_IRQn);
    nvic_irq_disable(EXINT1_IRQn);
    nvic_irq_disable(RTCAlarm_IRQn);
    nvic_irq_disable(USBFS_L_CAN1_RX0_IRQn);
    nvic_irq_disable(TMR1_OVF_TMR10_IRQn);
    nvic_irq_disable(TMR2_GLOBAL_IRQn);
    nvic_irq_disable(TMR6_GLOBAL_IRQn);
    nvic_irq_disable(EXINT15_10_IRQn);
    nvic_irq_disable(TMR3_GLOBAL_IRQn);
    nvic_irq_disable(TMR4_GLOBAL_IRQn);
    nvic_irq_disable(TMR5_GLOBAL_IRQn);
    nvic_irq_disable(EXINT3_IRQn);
    nvic_irq_disable(DMA1_Channel1_IRQn);
    nvic_irq_disable(EXINT0_IRQn);
}


//插入网电源关机，只有该任务运行，等待唤醒
void power_off_fun(void *pvParameters)
{
      key_gpio_init();

	  gpio_bat_init(1);

	  nvic_priority_group_config(NVIC_PRIORITY_GROUP_4);
           //    /* enable pwc clock */
      crm_periph_clock_enable(CRM_PWC_PERIPH_CLOCK, TRUE);
	       //备份区域时钟RTC
	  crm_periph_clock_enable(CRM_BPR_PERIPH_CLOCK, TRUE);

	  system_clock_config(USE_1MHZ);

	  pwc_wakeup_pin_enable(PWC_WAKEUP_PIN_1, TRUE);

	  rtc_config_();

      rtc_alarm_config(5);

	while(1){
		if(dc_Power_off_flag && gpio_input_data_bit_read(GPIOA,GPIO_PINS_0))	//检测到按键
		{
			//bpr_write_flag();
			NVIC_SystemReset(); //复位
		}
		//开启ac 与dc 检测
		if(gpio_input_data_bit_read(GPIOC,GPIO_PINS_2)==0||gpio_input_data_bit_read(GPIOC,GPIO_PINS_1)==0){
			//进入低功耗模式
			pwc_standby_mode_enter(); //未检测到bat，进入待机模式
		}
		vTaskDelay(1);
	}
}


void vtaskmanage(uint8_t id)
{
  	if(id == 1)
  	{

		TMC2226_MotorStop();		//电机停止
		if(Drug_change_flag)
		{	 //药品数量存在变化
			save_infusion_and_drug_to_flash();
		}
		/*关机保存当前时间*/
		SystemSetting.TimeAndData.timeanddata.year = calendar.year;
		SystemSetting.TimeAndData.timeanddata.mon = calendar.mon;
		SystemSetting.TimeAndData.timeanddata.day = calendar.day;
		SystemSetting.TimeAndData.timeanddata.hour = calendar.hour;
		SystemSetting.TimeAndData.timeanddata.min = calendar.min;
		SystemSetting.TimeAndData.timeanddata.sec = calendar.sec;

		WriteSystemSettingMessageToFlash();
		if(DC_PWR){   //插入网电源时候，关机将系统时钟降到最低,待机模式无法将功耗降到最低

	//		  if(!AC_PWR)  //此处需要检测ac是否插入 （目前的电池充满电和电池脱落波形一致）
	//		  {
	//			led_off(BAT_LED);
	//		  }else{
	//			led_on(BAT_LED);
	//		  };



			led_on(AC_LED);
			led_on(BAT_LED);

			//lcd解初始化
			bsp_lcd_clear(0x0);
			LCD_BL_LOW;
			tmr_counter_enable(TMR13, FALSE);

			//给出一个标志位 用于按键唤醒
			dc_Power_off_flag = 1;

			disable_clk_and_irq();

			/* enable pwc clock */
			crm_periph_clock_enable(CRM_PWC_PERIPH_CLOCK, TRUE);

			pwc_wakeup_pin_enable(PWC_WAKEUP_PIN_1, TRUE);

			key_gpio_init();

			taskENTER_CRITICAL();

			vTaskDelete(hardware_handler);
			vTaskDelete(fast_handler);

			/*create fast task*/
			xTaskCreate(power_off_fun,"powre_task",512,NULL,4,&power_off_fun_handler);

			vTaskDelete(lvgl_handler);

			taskEXIT_CRITICAL();

			}else{ //未插入网电源，真关机

				tmr_counter_enable(TMR13, FALSE);

				key_gpio_init();

				nvic_priority_group_config(NVIC_PRIORITY_GROUP_4);
				//    /* enable pwc clock */
				crm_periph_clock_enable(CRM_PWC_PERIPH_CLOCK, TRUE);
				//备份区域时钟RTC
				crm_periph_clock_enable(CRM_BPR_PERIPH_CLOCK, TRUE);

				system_clock_config(USE_1MHZ);

				pwc_wakeup_pin_enable(PWC_WAKEUP_PIN_1, TRUE);

				rtc_config_();

				rtc_alarm_config(5);

				pwc_standby_mode_enter(); //未检测到网电源，进入睡眠模式

		}
    }
}





