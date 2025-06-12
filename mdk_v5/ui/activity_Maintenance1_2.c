#include "ui.h"


#include "infusion.h"

/** screen_Maintenance_Normal_Two */
gt_obj_st * screen_Maintenance_Normal_Two = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * btn7 = NULL;
static gt_obj_st * btn8 = NULL;

static char buffer[30];

static const char title[5][9][50]={
	"系统维护",
	"语音报警",
	"主菜单",
	"恢复厂家设置",
	"系统语言",
	"时间与日期",
	"输液器设置",
	"药物名设置",
	"导出历史记录",


	"Maintenance",
	"Auditory Alarm",
	"Main Menu",
	"Restore Factory Default",
	"Language",
	"Date And Time",
	"Infusion Set",
	"Drug Name",
	"Export Medical History",


	"Mantenimiento",
	"Alarma Auditiva",
	"Menú Principal",
	"Restaurar la Fábrica Predeterminada",
	"Idioma",
	"Fecha y Hora",
	"Config. Set Infusión",
	"Config. Nombre Medicamento",
	"Exportar Historial Médico",


	"系統維護",
	"語音警報",
	"主菜單",
	"恢復廠家設置",
	"系統語言",
	"時間與日期",
	"輸液器設定",
	"藥物名設定",
	"導出歷史記錄",


	"Manutenção",
	"Alarme Auditivo",
	"Menu principal",
	"Excluir registro histórico",
	"Linguagem",
	"Data e Hora",
	"Config. Conjunto Infusão",
	"Config. Nome Medicamento",
	"Exportar Histórico Médico"
};



static void back(gt_event_st * e) {

	my_set_obj_title(ModeSelect,title[SystemSetting.langue][2]);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_HOME, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


static void svg1_0_cb(gt_event_st * e) {
	gt_disp_stack_load_scr_anim(GT_SCR_ID_41, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void svg2_0_cb(gt_event_st * e) {
	gt_disp_stack_load_scr_anim(GT_SCR_ID_41, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void DateAndTime(gt_event_st * e) {

	my_set_obj_title(ModeSelect,title[SystemSetting.langue][6]);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_59, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void language(gt_event_st * e) {
	gt_disp_stack_load_scr_anim(GT_SCR_ID_58, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void rect2_0_cb(gt_event_st * e) {


	gt_disp_stack_load_scr_anim(GT_SCR_ID_57, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}


static void ExportHistory(gt_event_st * e) {
	gt_disp_stack_load_scr_anim(GT_SCR_ID_56, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


static void Infusion_Set(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_66, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}
static void Drug_Set(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_67, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}


gt_obj_st * gt_init_Maintenance1_2(void)
{
	screen_Maintenance_Normal_Two =  gt_obj_create(NULL);
	my_set_obj_title(screen_Maintenance_Normal_Two,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(screen_Maintenance_Normal_Two, gt_color_hex(0x000000));
	img1 = NULL;
	lab8 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	btn7 = NULL;
	btn8 = NULL;

	/** img1 */
	img1 = gt_img_create(screen_Maintenance_Normal_Two);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 75, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	btn1 = gt_btn_create(screen_Maintenance_Normal_Two);
	gt_obj_set_pos(btn1, 240, 125);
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
		gt_btn_set_font_size(btn1, 16);
		gt_btn_set_font_family_cn(btn1, 9);
		gt_btn_set_font_family_en(btn1, 39);
		gt_btn_set_font_family_fl(btn1, 50);
	}
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, title[SystemSetting.langue][3]);
	gt_btn_set_color_background(btn1, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn1, 2);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, rect2_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(screen_Maintenance_Normal_Two);
	gt_obj_set_pos(btn2, 10, 189);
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
	gt_btn_set_text(btn2, title[SystemSetting.langue][4]);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn2, 2);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, language, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn3 */
	btn3 = gt_btn_create(screen_Maintenance_Normal_Two);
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
	gt_btn_set_text(btn3, title[SystemSetting.langue][5]);
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn3, 2);
	gt_btn_set_radius(btn3, 4);
	gt_obj_add_event_cb(btn3, DateAndTime, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** btn4 */
	btn4 = gt_btn_create(screen_Maintenance_Normal_Two);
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
	gt_obj_add_event_cb(btn4, Infusion_Set, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn5 */
	btn5 = gt_btn_create(screen_Maintenance_Normal_Two);
	gt_obj_set_pos(btn5, 240, 61);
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
	gt_obj_add_event_cb(btn5, Drug_Set, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn6 */
	btn6 = gt_btn_create(screen_Maintenance_Normal_Two);
	gt_obj_set_pos(btn6, 10, 125);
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
	gt_obj_add_event_cb(btn6, ExportHistory, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** lab8 */
	lab8 = gt_label_create(screen_Maintenance_Normal_Two);
	gt_obj_set_pos(lab8, 250, 270);
	gt_obj_set_size(lab8, 76, 34);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 24);
	gt_label_set_font_family_cn(lab8, 11);
	gt_label_set_font_family_en(lab8, 41);
	gt_label_set_font_family_fl(lab8, 53);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab8, "2/2");


	/** btn7 */
	btn7 = gt_btn_create(screen_Maintenance_Normal_Two);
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
	gt_obj_add_event_cb(btn7, svg1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn8 */
	btn8 = gt_btn_create(screen_Maintenance_Normal_Two);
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
	gt_obj_add_event_cb(btn8, svg2_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	return screen_Maintenance_Normal_Two;
}

