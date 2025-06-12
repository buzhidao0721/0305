#include "ui.h"

/** screen_Maintenance_Two */
gt_obj_st * screen_Maintenance_Two = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * cbox1 = NULL;


static char buffer[50];
static const char title[5][6][50]={
	"系统维护",
	"自动检测",
	"主菜单",
	"超声检测",
	"系统升级",
	"光耦压力检测",

	"Maintenance",
	"",
	"Main Menu",
	"",
	"",
	"",

	"Mantenimiento",
	"",
	"Menú Principal",
	"",
	"",
	"",

	"系統維護",
	"",
	"主菜單",
	"",
	"",
	"",

	"Manutenção",
	"",
	"Menu principal",
	"",
	"",
	""
};

static void back(gt_event_st * e) {

	my_set_obj_title(ModeSelect,title[SystemSetting.langue][2]);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_HOME, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


static void up(gt_event_st * e) {
	gt_obj_st * target_scr = gt_init_Maintenance2_1();

	gt_disp_stack_load_scr_anim(GT_SCR_ID_46, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void down(gt_event_st * e) {
	gt_obj_st * target_scr = gt_init_Maintenance2_1();

	gt_disp_stack_load_scr_anim(GT_SCR_ID_46, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


static void AUTO_Calibration(gt_event_st * e) {

	//gt_disp_stack_load_scr_anim(GT_SCR_ID_36, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void Pressure_Light(gt_event_st * e){

	if(ParamSetting.Pressure_Light == true){
		ParamSetting.Pressure_Light = false;
		snprintf(buffer,sizeof(buffer),"关");
		WriteParamSettingMessageToFlash();
		not_first_start_write_history_info(EA_Set,Ev_SetNearDoneTime,buffer);
	}
	else{
		ParamSetting.Pressure_Light = true;
		snprintf(buffer,sizeof(buffer),"开");
		WriteParamSettingMessageToFlash();
		not_first_start_write_history_info(EA_Set,Ev_SetNearDoneTime,buffer);
	}
}

static void UltraSonic(gt_event_st * e)
{

	gt_disp_stack_load_scr_anim(GT_SCR_ID_74, GT_SCR_ANIM_TYPE_NONE, 300, 0, false);

}

static void SystemUpgrade(gt_event_st * e)
{

	gt_disp_stack_load_scr_anim(GT_SCR_ID_75, GT_SCR_ANIM_TYPE_NONE, 300, 0, false);

}





gt_obj_st * gt_init_Maintenance2_2(void)
{
	char buffer[50];
	screen_Maintenance_Two =  gt_obj_create(NULL);
	my_set_obj_title(screen_Maintenance_Two,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(screen_Maintenance_Two, gt_color_hex(0x000000));
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	img1 = NULL;
	rect5 = NULL;
	cbox1 = NULL;


	/** img1 */
	img1 = gt_img_create(screen_Maintenance_Two);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 75, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn1 */
	btn1 = gt_btn_create(screen_Maintenance_Two);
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
	gt_btn_set_border_width(btn1, 2);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, AUTO_Calibration, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(screen_Maintenance_Two);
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
	gt_btn_set_text(btn2, title[SystemSetting.langue][3]);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn2, 2);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, UltraSonic, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn3 */
	btn3 = gt_btn_create(screen_Maintenance_Two);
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
	gt_btn_set_border_width(btn3, 2);
	gt_btn_set_radius(btn3, 4);
	gt_obj_add_event_cb(btn3, SystemUpgrade, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** rect5 */
	rect5 = gt_rect_create(screen_Maintenance_Two);
	gt_obj_set_pos(rect5, 240, 125);
	gt_obj_set_size(rect5, 226, 60);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect5, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect5, gt_color_hex(0xffffff));
	gt_rect_set_border(rect5,2);
	gt_rect_set_fill(rect5, 1);
	gt_obj_add_event_cb(rect5,Pressure_Light,GT_EVENT_TYPE_INPUT_RELEASED,NULL);



    /** cbox1 */
	cbox1 = gt_checkbox_create(screen_Maintenance_Two);
	gt_obj_set_pos(cbox1, 240, 132);
	gt_obj_set_size(cbox1, 226, 60);
	gt_checkbox_set_font_color(cbox1, gt_color_hex(0xffffff));
	gt_checkbox_set_font_size(cbox1, 32);
	gt_checkbox_set_font_family_cn(cbox1, 12);
	gt_checkbox_set_font_family_en(cbox1, 42);
	gt_checkbox_set_font_family_fl(cbox1, 54);
	gt_checkbox_set_text(cbox1, title[SystemSetting.langue][5]);
	if(ParamSetting.Pressure_Light == true)
		gt_obj_set_state(cbox1, 1);
	else
	{
		gt_obj_set_state(cbox1, 0);
	}
	gt_checkbox_set_font_point_offset(cbox1, 10, 0);
	gt_obj_add_event_cb(cbox1,Pressure_Light,GT_EVENT_TYPE_INPUT_RELEASED,NULL);




	return screen_Maintenance_Two;
}

