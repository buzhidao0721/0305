#include "ui.h"
static const char title[5][2][50]={
	"关机",
	"正在关机...",

	"Shutdown",
	"Shutting Down...",

	"Apagar",
	"Apagando...",

	"關機",
	"正在關機...",

	"Desligar",
	"Desligando..."

};

/** PowerOff */
gt_obj_st * PowerOff = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab1 = NULL;
static _gt_timer_st * timer_main_ThirmSec = NULL;
/** 返回 */
static int buffer=0;
static void Timer_ThirmSec(struct _gt_timer_s *timer){
	//300ms的定时器
	DEL_TIMER_VAL(timer_main_ThirmSec);
	vtaskmanage(1);
}


gt_obj_st * gt_init_PowerOff(void)
{
	PowerOff =  gt_obj_create(NULL);	
	my_set_obj_title(PowerOff,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(PowerOff, gt_color_hex(0x000000));
	img1 = NULL;
	lab1 = NULL;

	
	// img1 = gt_img_create(PowerOff);
	// gt_obj_set_pos(img1, 70, 100);
	// gt_obj_set_size(img1, 325, 160);
	// gt_img_set_src(img1, "f:img_PowerOff_325x160.png");

	/** lab1 */
	lab1 = gt_label_create(PowerOff);
	gt_obj_set_pos(lab1,100, 130);
	gt_obj_set_size(lab1, 280, 60);
	gt_label_set_font_color(lab1, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab1, 32);
	gt_label_set_font_family_cn(lab1, 12);
	gt_label_set_font_family_en(lab1, 43);
	gt_label_set_font_family_fl(lab1, 54);
	gt_label_set_font_align(lab1, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab1, title[SystemSetting.langue][1]);
	 

	timer_main_ThirmSec =  _gt_timer_create(Timer_ThirmSec,300,NULL);
	return PowerOff;
}

































