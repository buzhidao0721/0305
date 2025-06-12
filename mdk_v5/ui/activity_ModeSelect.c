#include "ui.h"

/** ModeSelect */
gt_obj_st * ModeSelect = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * img1 = NULL;

static const char title[5][8][50]={
	"模式选择",
	"速度模式",
	"时间模式",
	"体重模式",
	"序列模式",
	"滴数设置",
	"药物库",
	"主菜单",

	"Select Mode",
	"Rate Mode",
	"Time Mode",
	"BW Mode",
	"Sequential Mode",
	"Drip Setting",
	"Drug Library",
	"Main Menu",


	"Seleccione el Modo",
	"Modo de Velocidad",
	"Modo de Tiempo",
	"Modo de PC",
	"El Modo Secuencial",
	"La Config.de Goteo",
	"Biblioteca de Drogas",
	"Menú Principal",

	"模式選擇",
	"速度模式",
	"時間模式",
	"體重模式",
	"序列模式",
	"滴數設置",
	"藥物庫",
	"主菜單",

	"Selecionar modo",
	"Modo taxa",
	"Modo Tempo",
	"Modo peso corporal",
	"Modo sequencial",
	"Config. Gotejamento",
	"Biblioteca de drogas",
	"Menu principal"

};



/** SpeedMode_RectEvent */
static void EnterSpeedMode(gt_event_st * e) {

	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	img1 = NULL;
	not_first_start_write_history_info(EA_Into,Ev_EntSpeed,NULL);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_6, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}

/** TimeMode_RectEvent */
static void EnterTimeMode(gt_event_st * e) {

	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	img1 = NULL;

	not_first_start_write_history_info(EA_Into,Ev_EntTime,NULL);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_7, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

/** BWMode_RectEvent */
static void EnterBWMode(gt_event_st * e) {

	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	img1 = NULL;
	not_first_start_write_history_info(EA_Into,Ev_EntWeight,NULL);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_8, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

/** SequentialMode_RectEvent */
static void EnterSquenceMode(gt_event_st * e) {

	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	img1 = NULL;

	not_first_start_write_history_info(EA_Into,Ev_EntSequential,NULL);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_9, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}

/** Drip_RectEvent */
static void EnterDripMode(gt_event_st * e) {

	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	img1 = NULL;
	not_first_start_write_history_info(EA_Into,Ev_EntDrip,NULL);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_10, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}

/** DrugLibrary_RectEvent */
static void EnterDrugLibrary(gt_event_st * e) {

	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	img1 = NULL;
	not_first_start_write_history_info(EA_Into,Ev_EntDruglib,NULL);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_16, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

/** 返回 */
static void back(gt_event_st * e) {

	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	img1 = NULL;

	my_set_obj_title(ModeSelect,title[SystemSetting.langue][7]);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_HOME, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}




gt_obj_st * gt_init_ModeSelect(void)
{

	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	img1 = NULL;

	ModeSelect =  gt_obj_create(NULL);
	my_set_obj_title(ModeSelect,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(ModeSelect, gt_color_hex(0x000000));


	/** btn1 */
	btn1 = gt_btn_create(ModeSelect);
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
	gt_obj_add_event_cb(btn1, EnterSpeedMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(ModeSelect);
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
	gt_obj_add_event_cb(btn2, EnterTimeMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn3 */
	btn3 = gt_btn_create(ModeSelect);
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
	gt_btn_set_radius(btn3, 4);
	gt_btn_set_border_width(btn3,2);
	gt_obj_add_event_cb(btn3, EnterBWMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn4 */
	btn4 = gt_btn_create(ModeSelect);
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
		gt_btn_set_font_size(btn4, 24);
		gt_btn_set_font_family_cn(btn4, 11);
		gt_btn_set_font_family_en(btn4, 41);
		gt_btn_set_font_family_fl(btn4, 53);
	}
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4, title[SystemSetting.langue][4]);
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn4, 4);
	gt_btn_set_border_width(btn4,2);
	gt_obj_add_event_cb(btn4, EnterSquenceMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn5 */
	btn5 = gt_btn_create(ModeSelect);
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
	gt_btn_set_text(btn5, title[SystemSetting.langue][5]);
	gt_btn_set_color_background(btn5, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn5, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn5,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn5, 4);
	gt_btn_set_border_width(btn5,2);
	gt_obj_add_event_cb(btn5, EnterDripMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn6 */
	btn6 = gt_btn_create(ModeSelect);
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
	gt_btn_set_text(btn6, title[SystemSetting.langue][6]);
	gt_btn_set_color_background(btn6, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn6, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn6,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn6, 4);
	gt_btn_set_border_width(btn6,2);
	gt_obj_add_event_cb(btn6, EnterDrugLibrary, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** img1 */
	/** ReturnIcon */
	img1 = gt_img_create(ModeSelect);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 80, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	return ModeSelect;
}

