#include "ui.h"

/** Maintenance1 */
gt_obj_st * Maintenance1 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * btn7 = NULL;
static gt_obj_st * btn8 = NULL;
static gt_obj_st * cbox1 = NULL;
static gt_obj_st * cbox2 = NULL;
static char buffer[50];

static const char title[5][8][50]={
	"系统维护",
	"最大速度",
	"精度校准",
	"压力校准",
	"主菜单",
	"输液器设置",
	"药物名设置",
	"导出历史记录",

	"Maintenance",
	"Max Rate",
	"IV Set Calibration",
	"Pressure Calibration",
	"Main Menu",
	"",
	"",
	"",

	"Mantenimiento",
	"Tasa máxima",
	"Calibración de IV Conjunto",
	"Calibración de Presión",
	"Menú Principal",
	"",
	"",
	"",

	"系統維護",
	"最大速度",
	"精度校準",
	"壓力校準",
	"主菜單",
	"",
	"",
	"",

	"Manutenção",
	"Taxa máxima",
	"Calibração de equipo",
	"Pressão de calibração",
	"Menu principal",
	"",
	"",
	""
};


static void back(gt_event_st * e) {
	my_set_obj_title(Maintenance1,title[SystemSetting.langue][4]);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_HOME, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void ChangeMaxSpeed(gt_event_st * e) {

	keyboardf.data = &SystemMaintain.MaxSpeed;
	strcpy(keyboardf.title,title[SystemSetting.langue][1]);
	limit.toplimit = 2000.0;
	limit.lowerlimit = 0.01;
	keyboardf.id=19;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void rect4_0_cb(gt_event_st * e) {

	if(SystemMaintain.AntiState){
		SystemMaintain.AntiState = 0;
		snprintf(buffer,sizeof(buffer),"关");
		not_first_start_write_history_info(EA_Set,Ev_AntiBolus,buffer);
	}
	else{
		SystemMaintain.AntiState = 1;
		snprintf(buffer,sizeof(buffer),"开");
		not_first_start_write_history_info(EA_Set,Ev_AntiBolus,buffer);
	}
	WriteSystemMaintainMessageToFlash();
}

static void rect5_0_cb(gt_event_st * e) {
	if(SystemMaintain.KVOState){
		SystemMaintain.KVOState = 0;
		snprintf(buffer,sizeof(buffer),"关");
		not_first_start_write_history_info(EA_Set,Ev_SetKVO,buffer);
	}
	else{
		SystemMaintain.KVOState = 1;
		snprintf(buffer,sizeof(buffer),"开");
		not_first_start_write_history_info(EA_Set,Ev_SetKVO,buffer);
	}
	WriteSystemMaintainMessageToFlash();

}

static void ChangeAlarm(gt_event_st * e) {

	if(SystemMaintain.Alarm){
		SystemMaintain.Alarm = 0;
		snprintf(buffer,sizeof(buffer),"关");
		not_first_start_write_history_info(EA_Set,Ev_AlarmSound,buffer);
	}
	else{
		SystemMaintain.Alarm = 1;
		snprintf(buffer,sizeof(buffer),"开");
		not_first_start_write_history_info(EA_Set,Ev_AlarmSound,buffer);
	}
	WriteSystemMaintainMessageToFlash();
}

static void AccuracyCalibrate(gt_event_st * e) {

	brandchoice2_from = 1;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_88, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}

static void PressureCalibrate(gt_event_st * e) {

	brandchoice2_from = 2;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_88, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


static void up(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_42, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}

static void down(gt_event_st * e) {
	gt_disp_stack_load_scr_anim(GT_SCR_ID_42, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void EventUpdata(gt_event_st * e)
{
	char buffer[50];

	if(atoi(e->param) == 19)  //修改完最大速度出来的
	{


		snprintf(buffer,sizeof(buffer),"%.2f",SystemMaintain.MaxSpeed);
		gt_btn_set_text(btn5, buffer);
		not_first_start_write_history_info(EA_Amend,Ev_MaxSpeed,buffer);
		WriteSystemMaintainMessageToFlash();
	}
}


gt_obj_st * gt_init_Maintenance1_1(void)
{
	char buffer[50];
	Maintenance1 =  gt_obj_create(NULL);
	my_set_obj_title(Maintenance1,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(Maintenance1, gt_color_hex(0x000000));
	gt_obj_add_event_cb(Maintenance1,EventUpdata,MY_EVENT_UPDATA,NULL);

	lab8 = NULL;
	img1 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn7 = NULL;
	btn8 = NULL;
	cbox1 = NULL;
	cbox2 = NULL;

	/** btn2 */
	btn2 = gt_btn_create(Maintenance1);
	gt_obj_set_pos(btn2, 240,125);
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
	gt_btn_set_border_width(btn2, 2);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, AccuracyCalibrate, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn3 */
	btn3 = gt_btn_create(Maintenance1);
	gt_obj_set_pos(btn3, 240, 189);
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
	gt_btn_set_text(btn3, title[SystemSetting.langue][3]);
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn3, 2);
	gt_btn_set_radius(btn3, 4);
	gt_obj_add_event_cb(btn3, PressureCalibrate, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	rect3 = gt_rect_create(Maintenance1);
	gt_obj_set_pos(rect3, 10, 191);
	gt_obj_set_size(rect3, 226,56);
	gt_rect_set_bg_color(rect3, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect3, gt_color_hex(0xffffff));
	gt_rect_set_border(rect3, 2);
	gt_rect_set_fill(rect3,1);
	gt_rect_set_radius(rect3,4);
	gt_obj_add_event_cb(rect3, ChangeAlarm, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** rect4 */
	rect4 = gt_rect_create(Maintenance1);
	gt_obj_set_pos(rect4, 10, 127);
	gt_obj_set_size(rect4, 226, 56);
	gt_rect_set_bg_color(rect4, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect4, gt_color_hex(0xffffff));
	gt_rect_set_border(rect4, 2);
	gt_rect_set_fill(rect4,1);
	gt_rect_set_radius(rect4,4);
	gt_obj_add_event_cb(rect4, rect4_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn4 */
	btn4 = gt_btn_create(Maintenance1);
	gt_obj_set_pos(btn4, 10, 61);
	gt_obj_set_size(btn4, 200, 60);
	gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn4, 24);
	gt_btn_set_font_family_cn(btn4, 11);
	gt_btn_set_font_family_en(btn4, 41);
	gt_btn_set_font_family_fl(btn4, 53);
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4, title[SystemSetting.langue][1]);
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn4, 2);
	gt_btn_set_radius(btn4, 4);
	gt_obj_add_event_cb(btn4, ChangeMaxSpeed, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn5 */
	btn5 = gt_btn_create(Maintenance1);
	gt_obj_set_pos(btn5, 212, 61);
	gt_obj_set_size(btn5, 156, 60);
	gt_btn_set_font_color(btn5, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn5, 24);
	gt_btn_set_font_family_cn(btn5, 11);
	gt_btn_set_font_family_en(btn5, 41);
	gt_btn_set_font_family_fl(btn5, 53);
	gt_btn_set_font_align(btn5, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%.2f",SystemMaintain.MaxSpeed);
	gt_btn_set_text(btn5, buffer);
	gt_btn_set_color_background(btn5, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn5, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn5,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn5, 4);
	gt_obj_add_event_cb(btn5, ChangeMaxSpeed, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn6 */
	btn6 = gt_btn_create(Maintenance1);
	gt_obj_set_pos(btn6, 370, 61);
	gt_obj_set_size(btn6, 94, 60);
	gt_btn_set_font_color(btn6, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn6, 24);
	gt_btn_set_font_family_cn(btn6, 11);
	gt_btn_set_font_family_en(btn6, 41);
	gt_btn_set_font_family_fl(btn6, 53);
	gt_btn_set_font_align(btn6, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%.2f",SystemMaintain.MaxSpeed);
	gt_btn_set_text(btn6, "mL/h");
	gt_btn_set_color_background(btn6, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn6, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn6,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn6, 2);
	gt_btn_set_radius(btn6, 4);
	gt_obj_add_event_cb(btn6, ChangeMaxSpeed, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** cbox1 */
	cbox1 = gt_checkbox_create(Maintenance1);
	gt_obj_set_pos(cbox1, 15, 198);
	gt_obj_set_size(cbox1, 221, 60);
	gt_checkbox_set_font_color(cbox1, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_checkbox_set_font_size(cbox1, 32);
		gt_checkbox_set_font_family_cn(cbox1, 12);
		gt_checkbox_set_font_family_en(cbox1, 43);
		gt_checkbox_set_font_family_fl(cbox1, 54);
	}
	else
	{
		gt_checkbox_set_font_size(cbox1, 24);
		gt_checkbox_set_font_family_cn(cbox1, 11);
		gt_checkbox_set_font_family_en(cbox1, 40);
		gt_checkbox_set_font_family_fl(cbox1, 53);
	}
	gt_checkbox_set_text(cbox1, "Anti-bolus");
	if(SystemMaintain.AntiState)
		gt_obj_set_state(cbox1, 1);
	else
		gt_obj_set_state(cbox1, 0);
	gt_checkbox_set_font_point_offset(cbox1, 10, 0);
	gt_obj_add_event_cb(cbox1, rect4_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** cbox2 */
	cbox2 = gt_checkbox_create(Maintenance1);
	gt_obj_set_pos(cbox2, 15, 134);
	gt_obj_set_size(cbox2, 221, 60);
	gt_checkbox_set_font_color(cbox2, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_checkbox_set_font_size(cbox2, 32);
		gt_checkbox_set_font_family_cn(cbox2, 12);
		gt_checkbox_set_font_family_en(cbox2, 43);
		gt_checkbox_set_font_family_fl(cbox2, 54);
	}
	else
	{
		gt_checkbox_set_font_size(cbox2, 24);
		gt_checkbox_set_font_family_cn(cbox2, 11);
		gt_checkbox_set_font_family_en(cbox2, 40);
		gt_checkbox_set_font_family_fl(cbox2, 53);
	}
	gt_checkbox_set_text(cbox2, "KVO");
	if(SystemMaintain.KVOState)
		gt_obj_set_state(cbox2, 1);
	else
		gt_obj_set_state(cbox2, 0);
	gt_checkbox_set_font_point_offset(cbox2, 10, 0);
	gt_obj_add_event_cb(cbox2, rect5_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** img1 */
	img1 = gt_img_create(Maintenance1);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 75, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn7 */
	btn7 = gt_btn_create(Maintenance1);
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
	gt_obj_add_event_cb(btn7, up, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn8 */
	btn8 = gt_btn_create(Maintenance1);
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
	gt_obj_add_event_cb(btn8, down, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab8 */
	lab8 = gt_label_create(Maintenance1);
	gt_obj_set_pos(lab8, 250, 270);
	gt_obj_set_size(lab8, 76, 24);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 24);
	gt_label_set_font_family_cn(lab8, 11);
	gt_label_set_font_family_en(lab8, 41);
	gt_label_set_font_family_fl(lab8, 53);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab8, "1/2");

	return Maintenance1;
}

