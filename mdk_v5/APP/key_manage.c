#include "key_manage.h"
#include "at32f403a_407_gpio.h"
#include "motor_manage.h"
#include "battery_manage.h"
#include "audio_manage.h"
#include "infusion.h"
#include "protocol.h"
#include "ui.h"
#include "FreeRTOS.h"
#include "task.h"

extern __IO  uint8_t   DeviceFlag;
extern TaskHandle_t lvgl_handler;
extern TaskHandle_t hardware_handler;
extern TaskHandle_t fast_handler;
extern void app_jump_to_bootloader();
extern void app_clear_sys_status();
extern uint8_t bpr_check_flag();
extern void lvgl_task_function(void *pvParameters);




void app_jump_to_bootloader(void)
{
	#if 0
	uint32_t dwStkPtr, dwJumpAddr;
	/*跳转之前，需要保证所有外设Clock 关闭，PLL 关闭，关闭所有中断，清除所有的中断
	挂起标志*/

	// 1. 禁用所有中断
	__disable_irq();
	// 2. 关闭所有定时器/外设中断
	for (int i = 0; i < 8; i++) {
        NVIC->ICER[i] = 0xFFFFFFFF; // 禁用所有中断
        NVIC->ICPR[i] = 0xFFFFFFFF; // 清除所有中断挂起标志
    }
	app_clear_sys_status();
    // 3. 关闭 SysTick 定时器，防止异常中断
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;
	
	// 5. 设置主堆栈指针
	dwStkPtr = *(uint32_t *)BOOTLOADER_ADDRESS;
	dwJumpAddr = *(uint32_t *)(BOOTLOADER_ADDRESS + sizeof(uint32_t));
	__set_MSP(dwStkPtr);
	// 6. 定义跳转函数指针
	void (*pfTarget)(void);
	pfTarget = (void (*)(void))dwJumpAddr;
	// 7. 执行跳转
	pfTarget();
	#else
	uint32_t dwStkPtr, dwJumpAddr; 
    //  app_clear_sys_status();
    dwStkPtr = *(uint32_t *)BOOTLOADER_ADDRESS; 
    dwJumpAddr = *(uint32_t *)(BOOTLOADER_ADDRESS + sizeof(uint32_t)); 
    /*跳转之前，需要保证所有外设Clock 关闭，PLL 关闭，关闭所有中断，清除所有的中断
	挂起标志*/ 
    __set_MSP(dwStkPtr); 
	void (*pfTarget)(void);
    pfTarget = (void (*)(void))dwJumpAddr; 
    pfTarget(); 
	#endif
}

void app_clear_sys_status()
{
	/*close peripherals clock*/
	CRM->apb2rst = 0xFFFF;
	CRM->apb2rst = 0;
	CRM->apb1rst = 0xFFFF;
	CRM->apb1rst = 0;
	CRM->apb1en = 0;
	CRM->apb2en = 0;
	/*close pll*/
	/* reset sclksel, ahbdiv, apb1div, apb2div, adcdiv and clkout_sel bits */
	CRM->cfg_bit.sclksel = 0;
	CRM->cfg_bit.ahbdiv = 0;
	CRM->cfg_bit.apb1div = 0;
	CRM->cfg_bit.apb2div = 0;
	CRM->cfg_bit.adcdiv_l = 0;
	CRM->cfg_bit.adcdiv_h = 0;
	CRM->cfg_bit.clkout_sel = 0;
	CRM->ctrl_bit.hexten = 0;
	CRM->ctrl_bit.cfden = 0;
	CRM->ctrl_bit.pllen = 0;
	CRM->cfg_bit.pllrcs = 0;
	CRM->cfg_bit.pllhextdiv = 0;
	CRM->cfg_bit.pllmult_l = 0;
	CRM->cfg_bit.pllmult_h = 0;
	CRM->cfg_bit.usbdiv_l = 0;
	CRM->cfg_bit.usbdiv_h = 0;
	CRM->cfg_bit.pllrange = 0;
	/* disable all interrupts and clear pending bits  */
	CRM->clkint_bit.lickstblfc = 0;
	CRM->clkint_bit.lextstblfc = 0;
	CRM->clkint_bit.hickstblfc = 0;
	CRM->clkint_bit.hextstblfc = 0;
	CRM->clkint_bit.pllstblfc = 0;
	CRM->clkint_bit.cfdfc = 0;
	/*colse systick*/
	SysTick->CTRL = 0;
	
	/*disable all interrupt && pending interrupt flag*/
	/*
	user add code...
	
	*/
#if 1
	vTaskDelete(hardware_handler);
	vTaskDelete(lvgl_handler);
	vTaskDelete(fast_handler);
#endif
}


uint8_t bpr_check_flag (void)
{
	uint8_t ret_val = 0;
	/* enable pwc and bpr clock */
	crm_periph_clock_enable(CRM_PWC_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_BPR_PERIPH_CLOCK, TRUE);
	/* enable write access to bpr domain */
	pwc_battery_powered_domain_access(TRUE);
	/* clear tamper pin event pending flag */
	bpr_flag_clear(BPR_TAMPER_EVENT_FLAG);
	if(bpr_data_read(BPR_DATA1) == BPR_JUMP_FLAG)
	{
		bpr_data_write(BPR_DATA1, 0x00); //write 00 to bkp
		ret_val = 1;
	}
	pwc_battery_powered_domain_access(FALSE);
	crm_periph_clock_enable(CRM_PWC_PERIPH_CLOCK, FALSE);
	crm_periph_clock_enable(CRM_BPR_PERIPH_CLOCK, FALSE);
	return ret_val;
}

void bpr_write_flag (void)
{
	/* enable pwc and bpr clock */
	crm_periph_clock_enable(CRM_PWC_PERIPH_CLOCK, TRUE);
	crm_periph_clock_enable(CRM_BPR_PERIPH_CLOCK, TRUE);
	/* enable write access to bpr domain */
	pwc_battery_powered_domain_access(TRUE);
	/* clear tamper pin event pending flag */
	bpr_flag_clear(BPR_TAMPER_EVENT_FLAG);
	bpr_data_write(BPR_DATA1, BKP_JUMP_FLAG);
	pwc_battery_powered_domain_access(FALSE);
	/*System Reset*/
	NVIC_SystemReset();
}

void sendUpkeyDownMessageToLvgl(void)
{
	gt_event_send(gt_disp_get_scr(),MY_KEY_EVENT,"1");
}

void sendUpkeyLongDownMessageToLvgl(void)
{
	gt_event_send(gt_disp_get_scr(),MY_KEY_EVENT,"2");
}

void sendUpkeyUpMessageToLvgl(void)
{
	gt_event_send(gt_disp_get_scr(),MY_KEY_EVENT,"3");
}

void sendDownKeyDownMessageToLvgl(void)
{
	gt_event_send(gt_disp_get_scr(),MY_KEY_EVENT,"4");
}



extern __IO uint8_t   DeviceFlag;
bool PowerFlag;
void sendPowerKeyDownMessageToLvgl(void)
{
	if(DeviceFlag == DEVICE_STATUP)
	{
		gt_event_send(MainScreen,MY_EVENT_UPDATA,"999");		
	}
	else
	{
		#if 1
		/*system reset*/
//		if(PowerFlag == true)
//		{
//			taskENTER_CRITICAL();
//			/*create lvgl task*/
//			xTaskCreate(lvgl_task_function,"lvgl_task",1024,NULL,3,&lvgl_handler);
//			taskEXIT_CRITICAL();
//			vTaskStartScheduler(); 
//			gpio_bits_set(GPIOC,GPIO_PINS_13);	
//		}
//		else
//			NVIC_SystemReset();

//		gpio_bits_set(GPIOC,GPIO_PINS_13);
		
		#else
		crm_periph_clock_enable(CRM_GPIOC_PERIPH_CLOCK, TRUE);
		DeviceFlag = DEVICE_STATUP;
		gpio_bits_set(GPIOC,GPIO_PINS_13);
		delay_ms(10);
		vtaskmanage(2);
		#endif
	}
}
 
void sendPowerKeyLongDownMessageToLvgl(void)
{
	
	gt_event_send(MainScreen,MY_EVENT_UPDATA,"888");
	//gt_event_send(gt_disp_get_scr(),MY_KEY_EVENT,"888");
	//usb_print("long\r\n");
}

