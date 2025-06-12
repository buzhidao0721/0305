#include "ui.h"

/** Maintenance2 */
gt_obj_st * Maintenance2 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;
static gt_obj_st * btn6 = NULL;


//按键反馈没做、文本没改、回调函数没做


static const char title[5][9][50]={
	"系统维护",
	"最大速度",
	"精度校准",
	"压力校准",
	"系统自检",
	"主菜单",
	"序列号",
	"传感器AD",
	"删除历史记录",

	"Maintenance",
	"Max Rate",
	"IV Set Calibration",
	"Pressure Calibration",
	"System Check",
	"Main Menu",
	"S/N",
	"Sensor AD",
	"Delete History Record",

	"Mantenimiento",
	"Tasa máxima",
	"Calibración de IV Conjunto",
	"Calibración de Presión",
	"Autochequeo",
	"Menú Principal",
	"S/N",
	"Sensor AD",
	"Eliminar Registro de Historia",


	"系統維護",
	"最大速度",
	"精度校準",
	"壓力校準",
	"系統自檢",
	"主菜單",
	"序列號",
	"感測器AD",
	"刪除歷史記錄",

	"Manutenção",
	"Taxa máxima",
	"Calibração de equipo",
	"Pressão de calibração",
	"Autoverificação",
	"Menu principal",
	"S/N",
	"Sensor AD",
	"Excluir registro histórico"
};

//back
static void back(gt_event_st * e) {

	my_set_obj_title(ModeSelect,title[SystemSetting.langue][5]);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_HOME, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

#if 0
static void ChangeMaxRate(gt_event_st * e) {

	strcpy(keyboardf.title,title[SystemSetting.langue][1]);
	keyboardf.data = &SystemMaintain.MaxSpeed;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

}
#endif
static void AccuracyCalibrate(gt_event_st * e) {
	// brandchoice2_from = 3;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_68, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}


static void PressureCalibrate(gt_event_st * e) {

	brandchoice2_from = 4;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_88, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);


}

static void SystemCheck(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_60, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}


static void up(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_47, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void down(gt_event_st * e) {


	gt_disp_stack_load_scr_anim(GT_SCR_ID_47, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void ChangeSeriesNumber(gt_event_st * e) {

	strcpy(keyboards.title,title[SystemSetting.langue][6]);
	keyboards.id = 1;

	gt_disp_stack_load_scr_anim(GT_SCR_ID_83, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

}


static void SensorAD(gt_event_st * e) {


	gt_disp_stack_load_scr_anim(GT_SCR_ID_62, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}


static void Delete_History(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_63, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


gt_obj_st * gt_init_Maintenance2_1(void)
{
	img1 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	char buffer[50];
	Maintenance2 =  gt_obj_create(NULL);
	my_set_obj_title(Maintenance2,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(Maintenance2, gt_color_hex(0x000000));


	btn1 = gt_btn_create(Maintenance2);
	gt_obj_set_pos(btn1, 240, 61);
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
	gt_btn_set_text(btn1, title[SystemSetting.langue][4]);
	gt_btn_set_color_background(btn1, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn1, 2);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, SystemCheck, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(Maintenance2);
	gt_obj_set_pos(btn2, 240, 125);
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
	btn3 = gt_btn_create(Maintenance2);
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
	gt_btn_set_text(btn3, title[SystemSetting.langue][3]);
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn3, 2);
	gt_btn_set_radius(btn3, 4);
	gt_obj_add_event_cb(btn3, PressureCalibrate, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn4 */
	btn4 = gt_btn_create(Maintenance2);
	gt_obj_set_pos(btn4, 10, 61);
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
		gt_btn_set_font_size(btn4, 24);
		gt_btn_set_font_family_cn(btn4, 11);
		gt_btn_set_font_family_en(btn4, 41);
		gt_btn_set_font_family_fl(btn4, 53);
	}
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4, title[SystemSetting.langue][6]);
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn4, 2);
	gt_btn_set_radius(btn4, 4);
	gt_obj_add_event_cb(btn4, ChangeSeriesNumber, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn5 */
	btn5 = gt_btn_create(Maintenance2);
	gt_obj_set_pos(btn5, 10, 189);
	gt_obj_set_size(btn5, 226, 60);
	gt_btn_set_font_color(btn5, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn5, 32);
		gt_btn_set_font_family_cn(btn5, 12);
		gt_btn_set_font_family_en(btn5, 43);
		gt_btn_set_font_family_fl(btn5, 54);
	}
	else
	{
		gt_btn_set_font_size(btn5, 24);
		gt_btn_set_font_family_cn(btn5, 11);
		gt_btn_set_font_family_en(btn5, 41);
		gt_btn_set_font_family_fl(btn5, 53);
	}
	gt_btn_set_font_align(btn5, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn5, title[SystemSetting.langue][7]);
	gt_btn_set_color_background(btn5, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn5, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn5,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn5, 2);
	gt_btn_set_radius(btn5, 4);
	gt_obj_add_event_cb(btn5, SensorAD, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn6 */
	btn6 = gt_btn_create(Maintenance2);
	gt_obj_set_pos(btn6, 240, 189);
	gt_obj_set_size(btn6, 226, 60);
	gt_btn_set_font_color(btn6, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn6, 32);
		gt_btn_set_font_family_cn(btn6, 12);
		gt_btn_set_font_family_en(btn6, 43);
		gt_btn_set_font_family_fl(btn6, 54);
	}
	else
	{
		gt_btn_set_font_size(btn6, 24);
		gt_btn_set_font_family_cn(btn6, 11);
		gt_btn_set_font_family_en(btn6, 41);
		gt_btn_set_font_family_fl(btn6, 53);
	}
	gt_btn_set_font_align(btn6, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn6, title[SystemSetting.langue][8]);
	gt_btn_set_color_background(btn6, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn6, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn6,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn6, 2);
	gt_btn_set_radius(btn6, 4);
	gt_obj_add_event_cb(btn6, Delete_History, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** img1 */
	img1 = gt_img_create(Maintenance2);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 75, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	return Maintenance2;
}

