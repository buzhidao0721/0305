#include "ui.h"


/** Purge */
gt_obj_st * Purge = NULL;
static gt_obj_st * lab1 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * img2 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab4 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * rect8 = NULL;
static gt_obj_st * lab5 = NULL;
//static gt_obj_st * lastScreen = NULL;


static const char title[5][3][50]={
	"排气",
	"排气速度",
	"请断开泵与动物的连接！",

	"Purge",
	"Purge Rate",
	"Please disconnect the pump from the animal!",

	"Purga",
	"Tasa de Purga",
	"Desconecte la bomba del animal!",

	"排氣",
	"排氣速度",
	"請斷開泵與動物的連接！",

	"Purga",
	"Taxa de Purga",
	"Por favor, desconecte a bomba do animal!"

};


static void back(gt_event_st * e) {
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);
	lab3 = NULL;

	gt_disp_stack_go_back(1);
}


static void EnterPurgeRun(gt_event_st * e) {
	//排气运行
	if(sensorpack.RightKnobStatus == FALSE)
	{
		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(btn2,GT_VISIBLE);
		gt_obj_set_visible(lab1,GT_VISIBLE);
		if(SystemSetting.langue == Chinese)
			gt_label_set_text(lab1,"请安装输液管");
		else if(SystemSetting.langue == English)
			gt_label_set_text(lab1,"Bubbles in the right line");
		else if(SystemSetting.langue == Spanish)
			gt_label_set_text(lab1,"Burbujas en la tubería derecha");
		else if(SystemSetting.langue == Chinese2)
			gt_label_set_text(lab1,"右邊管路有氣泡");
		else if(SystemSetting.langue == Portuguese)
			gt_label_set_text(lab1,"Bolhas na tubulação direita");
		return;
	}
	gt_disp_stack_load_scr_anim(GT_SCR_ID_86, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}

static void OK(gt_event_st * e) {

	gt_obj_set_visible(rect8,GT_INVISIBLE);
	gt_obj_set_visible(btn2,GT_INVISIBLE);
	gt_obj_set_visible(lab1,GT_INVISIBLE);
}

static void ChangeRate(gt_event_st * e) {
	keyboardf.data = &exhaustMode.speed;

	strcpy(keyboardf.title,title[SystemSetting.langue][1]);
	keyboardf.id=16;
	limit.lowerlimit=0.10;
	limit.toplimit=SystemMaintain.MaxSpeed;

	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}


static void EventUpdata(gt_event_st * e)
{
	char buffer[50];

	if(atoi(e->param) == 16)  //修改完时间出来的
	{
		snprintf(buffer,sizeof(buffer),"%.2f",exhaustMode.speed);
		gt_label_set_text(lab3, buffer);
	}

}



gt_obj_st * gt_init_Purge(void)
{

	char buffer[50];
	Purge =  gt_obj_create(NULL);
	my_set_obj_title(Purge,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(Purge, gt_color_hex(0x000000));
	gt_obj_add_event_cb(Purge,EventUpdata,MY_EVENT_UPDATA,NULL);
	not_first_start_write_history_info(EA_Into,Ev_EnterExhaust,NULL);
	lab1 = NULL;
	img1 = NULL;
	img2 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	rect8 = NULL;
	lab5 = NULL;


	/** btn1 */
	btn1 = gt_btn_create(Purge);
	gt_obj_set_pos(btn1, 180, 145);
	gt_obj_set_size(btn1, 120, 55);
	gt_btn_set_font_color(btn1, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn1, 24);
	gt_btn_set_font_family_cn(btn1, 11);
	gt_btn_set_font_family_en(btn1, 41);
	gt_btn_set_font_family_fl(btn1, 53);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, title[SystemSetting.langue][0]);
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn1, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn1, 4);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, EnterPurgeRun, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab2 */
	lab2 = gt_label_create(Purge);
	gt_obj_set_pos(lab2, 30, 65);
	gt_obj_set_size(lab2, 150, 70);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 32);
	gt_label_set_font_family_cn(lab2, 12);
	gt_label_set_font_family_en(lab2, 43);
	gt_label_set_font_family_fl(lab2, 54);
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, title[SystemSetting.langue][1]);


	/** lab3 */
	lab3 = gt_label_create(Purge);
	gt_obj_set_pos(lab3, 180, 65);
	gt_obj_set_size(lab3, 140, 70);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 32);
	gt_label_set_font_family_en(lab3, 43);
	gt_label_set_font_family_cn(lab3, 12);
	gt_label_set_font_family_fl(lab3, 54);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%.2f",exhaustMode.speed);
	gt_label_set_text(lab3, buffer);


	/** lab4 */
	lab4 = gt_label_create(Purge);
	gt_obj_set_pos(lab4, 320, 65);
	gt_obj_set_size(lab4, 130, 70);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 32);
	gt_label_set_font_family_en(lab4, 43);
	gt_label_set_font_family_cn(lab4, 12);
	gt_label_set_font_family_fl(lab4, 54);
	gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab4, "mL/h");


	/** rect2 */
	rect2 = gt_rect_create(Purge);
	gt_obj_set_pos(rect2, 30, 65);
	gt_obj_set_size(rect2, 150, 70);
	gt_obj_set_opa(rect2, GT_OPA_20);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect2, gt_color_hex(0x778899));
	gt_rect_set_fill(rect2, 1);
	gt_obj_add_event_cb(rect2, ChangeRate, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** rect3 */
	rect3 = gt_rect_create(Purge);
	gt_obj_set_pos(rect3, 181, 65);
	gt_obj_set_size(rect3, 138, 70);
	gt_obj_set_opa(rect3, GT_OPA_20);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect3, 1);
	gt_rect_set_border(rect3, 0);
	gt_obj_add_event_cb(rect3, ChangeRate, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** rect4 */
	rect4 = gt_rect_create(Purge);
	gt_obj_set_pos(rect4, 320, 65);
	gt_obj_set_size(rect4, 130, 70);
	gt_obj_set_opa(rect4, GT_OPA_20);
	gt_rect_set_radius(rect4, 0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect4, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect4, 1);
	gt_rect_set_border(rect4, 0);
	gt_obj_add_event_cb(rect4, ChangeRate, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab5 */
	lab5 = gt_label_create(Purge);
	gt_obj_set_pos(lab5, 125, 200);
	gt_obj_set_size(lab5, 260, 110);
	gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab5, 32);
	gt_label_set_font_family_cn(lab5, 12);
	gt_label_set_font_family_en(lab5, 43);
	gt_label_set_font_family_fl(lab5, 54);
	gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab5, title[SystemSetting.langue][2]);


	/** img1 */
	img1 = gt_img_create(Purge);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 80, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** img2 */
	img2 = gt_img_create(Purge);
	gt_obj_set_pos(img2, 70, 210);
	gt_obj_set_size(img2, 35, 35);
	gt_img_set_src(img2, "f:img_warning_35x35.png");


	/*对话框外框*/
	/** rect8 */
	rect8 = gt_rect_create(Purge);
	gt_obj_set_pos(rect8, 130, 110);
	gt_obj_set_size(rect8, 220, 130);
	gt_rect_set_radius(rect8, 0);
	gt_rect_set_bg_color(rect8, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect8, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect8, 1);
	gt_rect_set_border(rect8, 0);
	my_rect_set_feedback(rect8,false);
	gt_obj_set_visible(rect8,GT_INVISIBLE);

	/*对话框文本*/
	/** lab1 */
	lab1 = gt_label_create(Purge);
	gt_obj_set_pos(lab1, 130, 110);
	gt_obj_set_size(lab1, 200, 120);
	gt_label_set_font_color(lab1, gt_color_hex(0x000000));
	gt_label_set_font_size(lab1, 24);
	gt_label_set_font_family_en(lab1, 41);
	gt_label_set_font_family_cn(lab1, 11);
	gt_label_set_font_family_fl(lab1, 53);
	gt_label_set_font_align(lab1, GT_ALIGN_CENTER_MID);
	gt_obj_set_visible(lab1,GT_INVISIBLE);

	/*对话框确认按键*/
	/** btn2 */
	btn2 = gt_btn_create(Purge);
	gt_obj_set_pos(btn2, 260, 195);
	gt_obj_set_size(btn2, 80, 45);
	gt_btn_set_font_color(btn2, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn2, 24);
	gt_btn_set_font_family_cn(btn2, 11);
	gt_btn_set_font_family_en(btn2, 41);
	gt_btn_set_font_family_fl(btn2, 53);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, "OK");
	gt_btn_set_color_background(btn2, gt_color_hex(0x0080ff));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	// gt_btn_set_color_border(btn2, gt_color_hex(0x228B22));
	// gt_btn_set_border_width(btn2, 4);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, OK, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	gt_obj_set_visible(btn2,GT_INVISIBLE);

	return Purge;
}

