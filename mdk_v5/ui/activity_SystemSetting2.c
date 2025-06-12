#include "ui.h"
/** SystemSetting2 */
gt_obj_st * SystemSetting2 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * lab6 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * lab4 = NULL;
static gt_obj_st * lab7 = NULL;
static gt_obj_st * rect7 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn7 = NULL;
static gt_obj_st * btn8 = NULL;
static gt_obj_st * cbox1 = NULL;

static char buffer[30];

static const char title[5][9][50]={
	"系统设定",
	"历史记录",
	"版本信息",
	"查看",
	"夜间模式",
	"设置",
	"主菜单",
	"  床号",
	"自动关机",

	"System",
	"History Record",
	"Version",
	"Checking",
	"Night Mode",
	"Setting",
	"Main Menu",
	"  Bed Number",
	"Auto Power Off",

	"Sistema",
	"Registro de Historia",
	"Versión",
	"Revisión",
	"Modo Nocturno",
	"Config.",
	"Menú Principal",
	"  Número de Cama",
	"Apagado Automático",

	"系統設定",
	"歷史記錄",
	"版本資訊",
	"查看",
	"夜間模式",
	"設置",
	"主菜單",
	"  床號",
	"自動關機",

	"Sistema",
	"Registro Histórico",
	"Versão",
	"Verif.",
	"Modo noturno",
	"Config.",
	"Menu principal",
	"  Numero do leito",
	"Desligamento Automático"

};

static void back(gt_event_st * e) {
	my_set_obj_title(ModeSelect,title[SystemSetting.langue][6]);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_HOME, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void UpPage(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_3, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void DownPage(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_3, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


static void ViewHistory(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_32, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void ViewVersion(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_33, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void nightmode(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_34, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


static void AutoOffTime_state(gt_event_st * e){

	if(ParamSetting.AutoOff == true){
		ParamSetting.AutoOff = false;
		snprintf(buffer,sizeof(buffer),"关");
		WriteParamSettingMessageToFlash();
		not_first_start_write_history_info(EA_Set,Ev_SetNearDoneTime,buffer);
	}
	else{
		ParamSetting.AutoOff = true;
		snprintf(buffer,sizeof(buffer),"开");
		WriteParamSettingMessageToFlash();
		not_first_start_write_history_info(EA_Set,Ev_SetNearDoneTime,buffer);
	}
}

static void AutoLockTime(gt_event_st * e) {
	strcpy(keyboardi.title,title[SystemSetting.langue][1]);
	keyboardi.data = &ParamSetting.AutoOffTime;
	keyboardi.id=21;
	limit.Prelowerlimit=10;
	limit.Pretoplimit=60;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

}


static void EventUpdata(gt_event_st * e)
{
	if(atoi(e->param) == 10)
	{
		snprintf(buffer,sizeof(buffer),"%d",SystemSetting.BedNumber);
		gt_label_set_text(lab7, buffer);
		not_first_start_write_history_info(EA_Amend,Ev_BedNum,buffer);
		WriteSystemSettingMessageToFlash();
	}
	else if(atoi(e->param) == 21)  //修改完自动关机时间出来的
	{
		snprintf(buffer,sizeof(buffer),"%d",ParamSetting.AutoOffTime);
		gt_label_set_text(lab4, buffer);
		not_first_start_write_history_info(EA_Set,Ev_SetLockTime,buffer);
		WriteParamSettingMessageToFlash();
	}
}

static void bedchange(gt_event_st * e) {
	strcpy(keyboardi.title,title[SystemSetting.langue][7]);
	keyboardi.data = &SystemSetting.BedNumber;
	keyboardi.id=10;
	limit.Prelowerlimit=1;
	limit.Pretoplimit=999;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

gt_obj_st * gt_init_SystemSetting2(void)
{
	img1 = NULL;
	lab8 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	lab6 = NULL;
	rect5 = NULL;
	lab4 = NULL;
	lab7 = NULL;
	rect7 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn7 = NULL;
	btn8 = NULL;
	cbox1 = NULL;
	SystemSetting2 =  gt_obj_create(NULL);
	my_set_obj_title(SystemSetting2,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(SystemSetting2, gt_color_hex(0x000000));
	gt_obj_add_event_cb(SystemSetting2,EventUpdata,MY_EVENT_UPDATA,NULL);


	/** img1 */
	img1 = gt_img_create(SystemSetting2);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 90, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** btn7 */
	btn7 = gt_btn_create(SystemSetting2);
	gt_obj_set_pos(btn7, 140, 255);
	gt_obj_set_size(btn7, 65, 65);
	gt_btn_set_font_color(btn7, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn7, 32);
	gt_btn_set_font_family_cn(btn7, 12);
	gt_btn_set_font_family_en(btn7, 43);
	gt_btn_set_font_family_fl(btn7, 54);
	gt_btn_set_font_align(btn7, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn7, "↑");
	gt_btn_set_color_background(btn7, gt_color_hex(0x000000));
	gt_btn_set_color_pressed(btn7, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn7,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn7, 45);
	gt_btn_set_border_width(btn7,4);
	gt_obj_add_event_cb(btn7, UpPage, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn8 */
	btn8 = gt_btn_create(SystemSetting2);
	gt_obj_set_pos(btn8, 360, 255);
	gt_obj_set_size(btn8, 65, 65);
	gt_btn_set_font_color(btn8, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn8, 32);
	gt_btn_set_font_family_cn(btn8, 12);
	gt_btn_set_font_family_en(btn8, 43);
	gt_btn_set_font_family_fl(btn8, 54);
	gt_btn_set_font_align(btn8, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn8, "↓");
	gt_btn_set_color_background(btn8, gt_color_hex(0x000000));
	gt_btn_set_color_pressed(btn8, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn8,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn8, 45);
	gt_btn_set_border_width(btn8,4);
	gt_obj_add_event_cb(btn8, DownPage, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab8 */
	lab8 = gt_label_create(SystemSetting2);
	gt_obj_set_pos(lab8, 250, 270);
	gt_obj_set_size(lab8, 76, 34);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 24);
	gt_label_set_font_family_en(lab8, 41);
	gt_label_set_font_family_cn(lab8, 11);
	gt_label_set_font_family_fl(lab8, 53);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab8, "2/2");


	/** btn1 */
	btn1 = gt_btn_create(SystemSetting2);
	gt_obj_set_pos(btn1, 10, 61);
	gt_obj_set_size(btn1, 226, 60);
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
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn1, 4);
	gt_btn_set_border_width(btn1,2);
	gt_obj_add_event_cb(btn1, ViewHistory, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** btn2 */
	btn2 = gt_btn_create(SystemSetting2);
	gt_obj_set_pos(btn2, 240, 61);
	gt_obj_set_size(btn2, 226, 60);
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
	gt_btn_set_text(btn2, title[SystemSetting.langue][2]);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn2, 4);
	gt_btn_set_border_width(btn2,2);
	gt_obj_add_event_cb(btn2, ViewVersion, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn3 */
	btn3 = gt_btn_create(SystemSetting2);
	gt_obj_set_pos(btn3, 10, 125);
	gt_obj_set_size(btn3, 226, 60);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn3, 32);
		gt_btn_set_font_family_cn(btn3, 12);
		gt_btn_set_font_family_en(btn3, 43);
		gt_btn_set_font_family_fl(btn3, 54);
	}
	else
	{
		gt_btn_set_font_size(btn3, 24);
		gt_btn_set_font_family_cn(btn3, 11);
		gt_btn_set_font_family_en(btn3, 41);
		gt_btn_set_font_family_fl(btn3, 53);
	}
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, title[SystemSetting.langue][4]);
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn3, 4);
	gt_btn_set_border_width(btn3,2);
	gt_obj_add_event_cb(btn3, nightmode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn4 */
	btn4 = gt_btn_create(SystemSetting2);
	gt_obj_set_pos(btn4, 240, 125);
	gt_obj_set_size(btn4, 226, 60);
	gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn4, 32);
		gt_btn_set_font_family_cn(btn4, 12);
		gt_btn_set_font_family_en(btn4, 43);
		gt_btn_set_font_family_fl(btn4, 54);
	}
	else
	{
		gt_btn_set_font_size(btn4, 16);
		gt_btn_set_font_family_cn(btn4, 9);
		gt_btn_set_font_family_en(btn4, 39);
		gt_btn_set_font_family_fl(btn4, 50);
	}
	gt_btn_set_font_align(btn4, GT_ALIGN_LEFT_MID);
	gt_btn_set_text(btn4, title[SystemSetting.langue][7]);
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn4, 4);
	gt_btn_set_border_width(btn4,2);
	gt_obj_add_event_cb(btn4, bedchange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** lab7 */
	lab7 = gt_label_create(SystemSetting2);
	gt_obj_set_pos(lab7, 361, 125);
	gt_obj_set_size(lab7, 105, 60);
	gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab7, 24);
	gt_label_set_font_family_en(lab7, 41);
	gt_label_set_font_family_cn(lab7, 11);
	gt_label_set_font_family_fl(lab7, 53);
	gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",SystemSetting.BedNumber);
	gt_label_set_text(lab7, buffer);


	/** rect7 */
	rect7 = gt_rect_create(SystemSetting2);
	gt_obj_set_pos(rect7, 361, 125);
	gt_obj_set_size(rect7, 105, 60);
	gt_obj_set_opa(rect7, GT_OPA_20);
	gt_rect_set_radius(rect7, 0);
	gt_rect_set_bg_color(rect7, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect7, gt_color_hex(0x778899));
	gt_rect_set_fill(rect7, 1);
	gt_obj_add_event_cb(rect7, bedchange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

		/** rect2 */
	rect2 = gt_rect_create(SystemSetting2);
	gt_obj_set_pos(rect2, 12, 189);
	gt_obj_set_size(rect2, 308, 60);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect2, gt_color_hex(0xffffff));
	gt_rect_set_border(rect2, 2);
	gt_rect_set_fill(rect2,1);

	/** rect3 */
	rect3 = gt_rect_create(SystemSetting2);
	gt_obj_set_pos(rect3, 401, 189);
	gt_obj_set_size(rect3, 63, 60);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect3, gt_color_hex(0xffffff));
	gt_rect_set_border(rect3, 2);
	gt_rect_set_fill(rect3,1);
	gt_obj_add_event_cb(rect3,AutoOffTime_state,GT_EVENT_TYPE_INPUT_RELEASED,NULL);

    /** rect5 */
	rect5 = gt_rect_create(SystemSetting2);
	gt_obj_set_pos(rect5, 321, 189);
	gt_obj_set_size(rect5, 79, 60);
	gt_obj_set_opa(rect5, GT_OPA_20);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect5, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect5, gt_color_hex(0x778899));
	gt_rect_set_fill(rect5, 1);
	gt_obj_add_event_cb(rect5,AutoLockTime,GT_EVENT_TYPE_INPUT_RELEASED,NULL);

    /** lab4 */
	lab4 = gt_label_create(SystemSetting2);
	gt_obj_set_pos(lab4, 321, 189);
	gt_obj_set_size(lab4, 79, 60);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 24);
	gt_label_set_font_family_en(lab4, 41);
	gt_label_set_font_family_cn(lab4, 11);
	gt_label_set_font_family_fl(lab4, 53);
	gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",ParamSetting.AutoOffTime);
	gt_label_set_text(lab4, buffer);
	gt_obj_add_event_cb(lab4,AutoLockTime,GT_EVENT_TYPE_INPUT_RELEASED,NULL);

    /** lab6 */
	lab6 = gt_label_create(SystemSetting2);
	gt_obj_set_pos(lab6, 401, 189);
	gt_obj_set_size(lab6, 63, 60);
	gt_label_set_font_color(lab6, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab6, 24);
	gt_label_set_font_family_en(lab6, 41);
	gt_label_set_font_family_cn(lab6, 11);
	gt_label_set_font_family_fl(lab6, 53);
	gt_label_set_font_align(lab6, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab6, "min");

    /** cbox1 */
	cbox1 = gt_checkbox_create(SystemSetting2);
	gt_obj_set_pos(cbox1, 15, 195);
	gt_obj_set_size(cbox1, 310, 60);
	gt_checkbox_set_font_color(cbox1, gt_color_hex(0xffffff));
	gt_checkbox_set_font_size(cbox1, 32);
	gt_checkbox_set_font_family_cn(cbox1, 12);
	gt_checkbox_set_font_family_en(cbox1, 43);
	gt_checkbox_set_font_family_fl(cbox1, 54);
	gt_checkbox_set_text(cbox1, title[SystemSetting.langue][8]);
	if(ParamSetting.AutoOff == true)
		gt_obj_set_state(cbox1, 1);
	else
	{
		gt_obj_set_state(cbox1, 0);
	}
	gt_checkbox_set_font_point_offset(cbox1, 10, 0);
	gt_obj_add_event_cb(cbox1,AutoOffTime_state,GT_EVENT_TYPE_INPUT_RELEASED,NULL);


	return SystemSetting2;
}

