#include "ui.h"


/** Standby */
gt_obj_st * Standby = NULL;
static gt_obj_st * rect1 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab4 = NULL;
static gt_obj_st * lab5 = NULL;
static gt_obj_st * img1 = NULL;
static int StandbySec;

static const char title[5][3][65]={
	"待机",
	"唤醒时间",
    "待机时间结束",


    "Standby",
	"Wake Up",
    "Standby Time Expired",


    "En Espera",
	"Despertar",
    "Tiempo de Espera Expirado",


    "待機",
	"喚醒時間",
    "待機時間結束",


    "Espera",
	"Acordar",
    "Tempo de espera expirado"
};

static void ChangeTime(gt_event_st * e) {

	strcpy(keyboardt.title,title[SystemSetting.langue][0]);
	keyboardt.time =&ParamSetting.Standbytime;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_82, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void back(gt_event_st * e) {

	gt_disp_stack_go_back(1);
}

static void EventUpdata(gt_event_st * e)
{
	char buffer[50];
	if(atoi(e->param) == 1)  //修改完时间出来的
	{
		snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",ParamSetting.Standbytime.hour,ParamSetting.Standbytime.min,ParamSetting.Standbytime.sec);
		StandbySec = ParamSetting.Standbytime.hour*3600+ParamSetting.Standbytime.min*60+ParamSetting.Standbytime.sec;
		gt_btn_set_text(btn2, buffer);
		WriteParamSettingMessageToFlash();
	}
}

static void one_sec_timer(gt_event_st * e)
{
    char buffer[50];
    StandbySec -- ;
    ParamSetting.Standbytime.hour = StandbySec/3600;
    ParamSetting.Standbytime.min = (StandbySec/60)%60;
    ParamSetting.Standbytime.sec = StandbySec%60;
    snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",ParamSetting.Standbytime.hour,ParamSetting.Standbytime.min,ParamSetting.Standbytime.sec);
    gt_btn_set_text(btn2, buffer);

	/*接近完成*/
	if(JudgedinfusionNeaeTimeAlarm(&ParamSetting.Standbytime))
	{
		if(GetNerDoneFlag() == 0)
		{
			AddAlarm(ALARM_NEAR_DONE);
			SetNerDoneFlag(0xFF);
		}
	}
	if(StandbySec <= 0)
	{
		AddAlarm(ALARM_DAJI_FINISH);
		SetNerDoneFlag(0xFF);
		ClearAlarm(ALARM_NEAR_DONE);
		ClearAlarm(ALARM_DAJI_FINISH);
		gt_disp_stack_go_back(1);
	}
}

gt_obj_st * gt_init_Standby(void)
{

    char buffer[50];
	StandbySec = ParamSetting.Standbytime.hour*3600+ParamSetting.Standbytime.min*60+ParamSetting.Standbytime.sec;

	Standby =  gt_obj_create(NULL);
    gt_obj_add_event_cb(Standby,EventUpdata,MY_EVENT_UPDATA,NULL);
	gt_obj_add_event_cb(Standby,one_sec_timer,MY_ONE_SECONDS_TIME,NULL);
	my_set_obj_title(Standby,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(Standby, gt_color_hex(0x000000));
	//rect1 = NULL;
	//rect2 = NULL;
	//lab2 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	lab3 = NULL;
	//lab4 = NULL;
	lab5 = NULL;
	img1 = NULL;


	btn1 = gt_btn_create(Standby);
	gt_obj_set_pos(btn1, 280, 80);
	gt_obj_set_size(btn1, 160, 50);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn1, 32);
		gt_btn_set_font_family_cn(btn1, 12);
		gt_btn_set_font_family_en(btn1, 43);
		gt_btn_set_font_family_fl(btn1, 54);
	}
	else
	{
		gt_btn_set_font_size(btn1, 24);
		gt_btn_set_font_family_cn(btn1, 11);
		gt_btn_set_font_family_en(btn1, 41);
		gt_btn_set_font_family_fl(btn1, 53);
	}
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, title[SystemSetting.langue][1]);
	gt_btn_set_color_background(btn1, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0xffffff));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn1, 2);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, ChangeTime, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


    /** lab3 */
	lab3 = gt_label_create(Standby);
	gt_obj_set_pos(lab3, 280, 180);
	gt_obj_set_size(lab3, 160, 50);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 32);
	gt_label_set_font_family_cn(lab3, 12);
	gt_label_set_font_family_en(lab3, 43);
	gt_label_set_font_family_fl(lab3, 54);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab3, "hh:mm:ss");



	/** rect2 */
	rect2 = gt_rect_create(Standby);
	gt_obj_set_pos(rect2, 0, 80);
	gt_obj_set_size(rect2, 240, 160);
	gt_obj_set_opa(rect2, GT_OPA_20);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect2, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect2, 1);
	gt_rect_set_border(rect2, 0);
	gt_obj_add_event_cb(rect2, ChangeTime, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(Standby);
	gt_obj_set_pos(btn2, 280, 140);
	gt_obj_set_size(btn2, 160, 50);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn2, 32);
		gt_btn_set_font_family_cn(btn2, 12);
		gt_btn_set_font_family_en(btn2, 43);
		gt_btn_set_font_family_fl(btn2, 54);
	}
	else
	{
		gt_btn_set_font_size(btn2, 24);
		gt_btn_set_font_family_cn(btn2, 11);
		gt_btn_set_font_family_en(btn2, 41);
		gt_btn_set_font_family_fl(btn2, 53);
	}
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0xffffff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn2,2);
	gt_btn_set_radius(btn2, 4);
	snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",ParamSetting.Standbytime.hour,ParamSetting.Standbytime.min,ParamSetting.Standbytime.sec);
	gt_btn_set_text(btn2, buffer);
	gt_obj_add_event_cb(btn2, ChangeTime, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab5 */
	lab5 = gt_label_create(Standby);
	gt_obj_set_pos(lab5, 55, 135);
	gt_obj_set_size(lab5, 130, 80);
	gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab5, 32);
	gt_label_set_font_family_cn(lab5, 12);
	gt_label_set_font_family_en(lab5, 43);
	gt_label_set_font_family_fl(lab5, 54);
	gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab5, title[SystemSetting.langue][0]);

    /** img1 */
	img1 = gt_img_create(Standby);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	return Standby;
}

