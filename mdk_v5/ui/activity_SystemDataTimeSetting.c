#include "ui.h"


/** SystemDataTimeSetting */
gt_obj_st * SystemDataTimeSetting = NULL;
static _gt_timer_st *timer_run_sec=NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab4 = NULL;
static gt_obj_st * lab5 = NULL;
static gt_obj_st * lab7 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * lab9 = NULL;
static gt_obj_st * lab10 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * rect6 = NULL;
static gt_obj_st * rect7 = NULL;
static gt_obj_st * rect8 = NULL;
static gt_obj_st * rect9 = NULL;
static gt_obj_st * btn1 = NULL;
static char buffer[50];

extern gt_obj_st * RightTime;
static const char title[5][6][50]={
	"系统日期与时间",
	"时间",
	"系统时间",
	"时间格式",
	"系统日期",
	"日期格式",


	"Date And Time",
	"Time",
	"System Time",
	"Time Format",
	"System Date",
	"Date Format",

	"Fecha y Hora",
	"Tiempo",
	"Tiempo",
	"T.Formato",
	"Fecha",
	"D.Formato",

	"系統日期與時間",
	"時間",
	"系統時間",
	"時間格式",
	"系統日期",
	"日期格式",

	"Data e hora",
	"Tempo",
	"Hora do sistema",
	"Formato da hora",
	"Data do sistema",
	"Foramto da data"

};





static TIME TIME_DATA;
//back
static void back(gt_event_st * e) {


	DEL_TIMER_VAL(timer_run_sec);
	WriteSystemSettingMessageToFlash();
	gt_disp_stack_load_scr_anim(GT_SCR_ID_42, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

//系统时间设定
static void TimeSetting(gt_event_st * e) {

	strcpy(keyboardt.title,title[SystemSetting.langue][1]);

	TIME_DATA.hour = calendar.hour;
	TIME_DATA.min  = calendar.min;
	TIME_DATA.sec  = calendar.sec;
	keyboardt.time = &TIME_DATA;

	gt_disp_stack_load_scr_anim(GT_SCR_ID_82, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

}


//时间格式
static void TimeFormatSetting(gt_event_st * e) {

}


//系统日期设定
static void DataSetting(gt_event_st * e) {
	strcpy(keyboardt.title,title[SystemSetting.langue][4]);

	TIME_DATA.year = calendar.year;
	TIME_DATA.mon  = calendar.mon;
	TIME_DATA.day  = calendar.day;
	keyboardt.time = &TIME_DATA;

	gt_disp_stack_load_scr_anim(GT_SCR_ID_30, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}


//日期格式设定
static void DataFormat(gt_event_st * e) {
	SystemSetting.TimeAndData.dateformat++;
	if(SystemSetting.TimeAndData.dateformat>ddmmyyyy)
	{
		SystemSetting.TimeAndData.dateformat=yyyymmdd;
	}
	if(SystemSetting.TimeAndData.dateformat==yyyymmdd){
		snprintf(buffer,sizeof(buffer),"%s",DateFormat01);
		gt_label_set_text(lab10,buffer);
		snprintf(buffer,sizeof(buffer),"%d-%d-%d",calendar.year,calendar.mon,calendar.day);
		gt_label_set_text(lab8,buffer);
	}else if(SystemSetting.TimeAndData.dateformat==mmddyyyy){
		snprintf(buffer,sizeof(buffer),"%s",DateFormat02);
		gt_label_set_text(lab10,buffer);
		snprintf(buffer,sizeof(buffer),"%d-%d-%d",calendar.mon,calendar.day,calendar.year);
		gt_label_set_text(lab8,buffer);
	}else if(SystemSetting.TimeAndData.dateformat==ddmmyyyy){
		snprintf(buffer,sizeof(buffer),"%s",DateFormat03);
		gt_label_set_text(lab10,buffer);
		snprintf(buffer,sizeof(buffer),"%d-%d-%d",calendar.day,calendar.mon,calendar.year);
		gt_label_set_text(lab8,buffer);
	}
	WriteSystemSettingMessageToFlash();
}


//确认
static void Confirm(gt_event_st * e) {


	WriteSystemSettingMessageToFlash();

	gt_disp_stack_load_scr_anim(GT_SCR_ID_42, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


static void EventUpdata(gt_event_st * e)
{
	if(strcmp(e->param,"1") == 0)  //更改了时间
	{
		calendar.hour = TIME_DATA.hour;
		calendar.min  = TIME_DATA.min;
		calendar.sec  = TIME_DATA.sec;
		rtc_time_set(&calendar);
		snprintf(buffer,sizeof(buffer),"%02d:%02d",calendar.hour,calendar.min);
    	gt_status_bar_custom_change_text(RightTime,buffer);
		snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",calendar.hour,calendar.min,calendar.sec);
		gt_label_set_text(lab3, buffer);
		snprintf(buffer,sizeof(buffer),"%02d:%02d",calendar.hour,calendar.min);
		gt_label_set_text(headclock,buffer);
	}
	else if(!strcmp(e->param,"2"))//更换日期
	{
		calendar.year = TIME_DATA.year;
		calendar.mon  = TIME_DATA.mon;
		calendar.day  = TIME_DATA.day;
		rtc_time_set(&calendar);
		if(SystemSetting.TimeAndData.dateformat==yyyymmdd)
		{
			snprintf(buffer,sizeof(buffer),"%d-%d-%d",calendar.year,calendar.mon,calendar.day);
		}else if(SystemSetting.TimeAndData.dateformat==mmddyyyy)
		{
			snprintf(buffer,sizeof(buffer),"%d-%d-%d",calendar.mon,calendar.day,calendar.year);
		}else if(SystemSetting.TimeAndData.dateformat==ddmmyyyy)
		{
			snprintf(buffer,sizeof(buffer),"%d-%d-%d",calendar.day,calendar.mon,calendar.year);
		}

		gt_label_set_text(lab8,buffer);
	}
	WriteSystemSettingMessageToFlash();
}
static void Timer_Second(struct _gt_timer_s *timer){
		rtc_time_get();
			snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",calendar.hour,calendar.min,calendar.sec);
		gt_label_set_text(lab3, buffer);

}


gt_obj_st * gt_init_SystemDataTimeSetting(void)
{
	SystemDataTimeSetting =  gt_obj_create(NULL);
	my_set_obj_title(SystemDataTimeSetting,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(SystemDataTimeSetting, gt_color_hex(0x000000));
	gt_obj_add_event_cb(SystemDataTimeSetting,EventUpdata,MY_EVENT_UPDATA,NULL);
	timer_run_sec = _gt_timer_create(Timer_Second,1000,NULL);
	rtc_time_get();
	img1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	lab5 = NULL;
	lab7 = NULL;
	lab8 = NULL;
	lab9 = NULL;
	lab10 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	rect5 = NULL;
	rect6 = NULL;
	rect7 = NULL;
	rect8 = NULL;
	rect9 = NULL;
	btn1 = NULL;

	/** img1 */
	img1 = gt_img_create(SystemDataTimeSetting);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab2 */
	lab2 = gt_label_create(SystemDataTimeSetting);
	gt_obj_set_pos(lab2, 10, 61);
	gt_obj_set_size(lab2, 210, 44);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(lab2, 32);
		gt_label_set_font_family_cn(lab2, 12);
		gt_label_set_font_family_en(lab2, 43);
		gt_label_set_font_family_fl(lab2, 54);
	}
	else
	{

		gt_label_set_font_size(lab2, 24);
		gt_label_set_font_family_cn(lab2, 11);
		gt_label_set_font_family_en(lab2, 41);
		gt_label_set_font_family_fl(lab2, 53);
	}
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, title[SystemSetting.langue][2]); 						//系统时间


	/** 显示时间 */
	lab3 = gt_label_create(SystemDataTimeSetting);
	gt_obj_set_pos(lab3, 221, 61);
	gt_obj_set_size(lab3, 239, 44);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 32);
	gt_label_set_font_family_en(lab3, 43);
	gt_label_set_font_family_cn(lab3, 12);
	gt_label_set_font_family_fl(lab3, 54);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",calendar.hour,calendar.min,calendar.sec);
	gt_label_set_text(lab3, buffer);


	/** lab4 */
	lab4 = gt_label_create(SystemDataTimeSetting);
	gt_obj_set_pos(lab4, 10, 109);
	gt_obj_set_size(lab4, 210, 44);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(lab4, 32);
		gt_label_set_font_family_cn(lab4, 12);
		gt_label_set_font_family_en(lab4, 43);
		gt_label_set_font_family_fl(lab4, 54);
	}
	else
	{

		gt_label_set_font_size(lab4, 24);
		gt_label_set_font_family_cn(lab4, 11);
		gt_label_set_font_family_en(lab4, 41);
		gt_label_set_font_family_fl(lab4, 53);
	}
	gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab4, title[SystemSetting.langue][3]);						//时间格式


	/** lab5 */
	lab5 = gt_label_create(SystemDataTimeSetting);
	gt_obj_set_pos(lab5, 221, 109);
	gt_obj_set_size(lab5, 239, 44);
	gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab5, 32);
	gt_label_set_font_family_en(lab5, 43);
	gt_label_set_font_family_cn(lab5, 12);
	gt_label_set_font_family_fl(lab5, 54);
	gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab5, "24H");


	/** lab7 */
	lab7 = gt_label_create(SystemDataTimeSetting);
	gt_obj_set_pos(lab7, 10, 157);
	gt_obj_set_size(lab7, 210, 44);
	gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(lab7, 32);
		gt_label_set_font_family_cn(lab7, 12);
		gt_label_set_font_family_en(lab7, 43);
		gt_label_set_font_family_fl(lab7, 54);
	}
	else
	{

		gt_label_set_font_size(lab7, 24);
		gt_label_set_font_family_cn(lab7, 11);
		gt_label_set_font_family_en(lab7, 41);
		gt_label_set_font_family_fl(lab7, 53);
	}
	gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab7, title[SystemSetting.langue][4]);					//系统日期


	/** 显示日期 */
	lab8 = gt_label_create(SystemDataTimeSetting);
	gt_obj_set_pos(lab8, 221, 157);
	gt_obj_set_size(lab8, 239, 44);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 32);
	gt_label_set_font_family_en(lab8, 43);
	gt_label_set_font_family_cn(lab8, 12);
	gt_label_set_font_family_fl(lab8, 54);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	if(SystemSetting.TimeAndData.dateformat==yyyymmdd)
	{
		snprintf(buffer,sizeof(buffer),"%d-%d-%d",calendar.year,calendar.mon,calendar.day);
	}else if(SystemSetting.TimeAndData.dateformat==mmddyyyy)
	{
		snprintf(buffer,sizeof(buffer),"%d-%d-%d",calendar.mon,calendar.day,calendar.year);
	}else if(SystemSetting.TimeAndData.dateformat==ddmmyyyy)
	{
		snprintf(buffer,sizeof(buffer),"%d-%d-%d",calendar.day,calendar.mon,calendar.year);
	}
	gt_label_set_text(lab8,buffer);


	/** lab9 */
	lab9 = gt_label_create(SystemDataTimeSetting);
	gt_obj_set_pos(lab9, 10, 205);
	gt_obj_set_size(lab9, 210, 44);
	gt_label_set_font_color(lab9, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(lab9, 32);
		gt_label_set_font_family_cn(lab9, 12);
		gt_label_set_font_family_en(lab9, 43);
		gt_label_set_font_family_fl(lab9, 54);
	}
	else
	{

		gt_label_set_font_size(lab9, 24);
		gt_label_set_font_family_cn(lab9, 11);
		gt_label_set_font_family_en(lab9, 41);
		gt_label_set_font_family_fl(lab9, 53);
	}
	gt_label_set_font_align(lab9, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab9, title[SystemSetting.langue][5]);						//日期格式


	/** lab10 */
	lab10 = gt_label_create(SystemDataTimeSetting);
	gt_obj_set_pos(lab10, 221, 205);
	gt_obj_set_size(lab10, 239, 44);
	gt_label_set_font_color(lab10, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab10, 32);
	gt_label_set_font_family_cn(lab10, 12);
	gt_label_set_font_family_en(lab10, 43);
	gt_label_set_font_family_fl(lab10, 54);
	gt_label_set_font_align(lab10, GT_ALIGN_CENTER_MID);
	if(SystemSetting.TimeAndData.dateformat==yyyymmdd){
		snprintf(buffer,sizeof(buffer),"%s",DateFormat01);
	}else if(SystemSetting.TimeAndData.dateformat==mmddyyyy){
		snprintf(buffer,sizeof(buffer),"%s",DateFormat02);
	}else if(SystemSetting.TimeAndData.dateformat==ddmmyyyy){
		snprintf(buffer,sizeof(buffer),"%s",DateFormat03);
	}
	gt_label_set_text(lab10, buffer);


	/** rect2 */
	rect2 = gt_rect_create(SystemDataTimeSetting);
	gt_obj_set_pos(rect2, 10, 61);
	gt_obj_set_size(rect2, 210, 44);
	gt_obj_set_opa(rect2, GT_OPA_20);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect2, gt_color_hex(0x778899));
	gt_rect_set_fill(rect2, 1);
	gt_obj_add_event_cb(rect2, TimeSetting, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** rect3 */
	rect3 = gt_rect_create(SystemDataTimeSetting);
	gt_obj_set_pos(rect3, 10, 109);
	gt_obj_set_size(rect3, 210, 44);
	gt_obj_set_opa(rect3, GT_OPA_20);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0x778899));
	gt_rect_set_fill(rect3, 1);
	gt_obj_add_event_cb(rect3, TimeFormatSetting, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** rect4 */
	rect4 = gt_rect_create(SystemDataTimeSetting);
	gt_obj_set_pos(rect4, 10, 157);
	gt_obj_set_size(rect4, 210, 44);
	gt_obj_set_opa(rect4, GT_OPA_20);
	gt_rect_set_radius(rect4, 0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect4, gt_color_hex(0x778899));
	gt_rect_set_fill(rect4, 1);
	gt_obj_add_event_cb(rect4, DataSetting, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** rect5 */
	rect5 = gt_rect_create(SystemDataTimeSetting);
	gt_obj_set_pos(rect5, 10, 205);
	gt_obj_set_size(rect5, 210, 44);
	gt_obj_set_opa(rect5, GT_OPA_20);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect5, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect5, gt_color_hex(0x778899));
	gt_rect_set_fill(rect5, 1);
	gt_obj_add_event_cb(rect5, DataFormat, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** rect6 */
	rect6 = gt_rect_create(SystemDataTimeSetting);
	gt_obj_set_pos(rect6, 221, 61);
	gt_obj_set_size(rect6, 239, 44);
	gt_obj_set_opa(rect6, GT_OPA_20);
	gt_rect_set_radius(rect6, 0);
	gt_rect_set_bg_color(rect6, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect6, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect6, 1);
	gt_rect_set_border(rect6, 0);
	gt_obj_add_event_cb(rect6, TimeSetting, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect7 */
	rect7 = gt_rect_create(SystemDataTimeSetting);
	gt_obj_set_pos(rect7, 221, 109);
	gt_obj_set_size(rect7, 239, 44);
	gt_obj_set_opa(rect7, GT_OPA_20);
	gt_rect_set_radius(rect7, 0);
	gt_rect_set_bg_color(rect7, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect7, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect7, 1);
	gt_rect_set_border(rect7, 0);
	gt_obj_add_event_cb(rect7, TimeFormatSetting, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect8 */
	rect8 = gt_rect_create(SystemDataTimeSetting);
	gt_obj_set_pos(rect8, 221, 157);
	gt_obj_set_size(rect8, 239, 44);
	gt_obj_set_opa(rect8, GT_OPA_20);
	gt_rect_set_radius(rect8, 0);
	gt_rect_set_bg_color(rect8, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect8, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect8, 1);
	gt_rect_set_border(rect8, 0);
	gt_obj_add_event_cb(rect8, DataSetting, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect9 */
	rect9 = gt_rect_create(SystemDataTimeSetting);
	gt_obj_set_pos(rect9, 221, 205);
	gt_obj_set_size(rect9, 239, 44);
	gt_obj_set_opa(rect9, GT_OPA_20);
	gt_rect_set_radius(rect9, 0);
	gt_rect_set_bg_color(rect9, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect9, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect9, 1);
	gt_rect_set_border(rect9, 0);
	gt_obj_add_event_cb(rect9, DataFormat, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** btn1 */
	btn1 = gt_btn_create(SystemDataTimeSetting);
	gt_obj_set_pos(btn1, 370, 270);
	gt_obj_set_size(btn1, 110, 50);
	gt_btn_set_font_color(btn1, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn1, 32);
	gt_btn_set_font_family_en(btn1, 43);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, "OK");
	gt_btn_set_color_background(btn1, gt_color_hex(0x00ff40));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn1, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn1, 4);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	return SystemDataTimeSetting;
}

