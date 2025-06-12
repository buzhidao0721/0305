#include "ui.h"

static const char title[5][4][50]={
	"清除累计量",
	"累计量",
	"清除当前累计量",
	"主菜单",

	"Total Volume",
	"Total Volume",
	"Cleaning",
	"Main Menu",

	"Volumen Total",
	"Volumen total",
	"Limpieza",
	"Menú Principal",

	"清除累計量",
	"累計量",
	"清除當前累計量",
	"主菜單",

	"Volume Total",
	"Volume total",
	"Limpeza",
	"Menu principal"

};



/** ClearAccumVol */
gt_obj_st * ClearAccumVol = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * rect1 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab4 = NULL;

static void back(gt_event_st * e) {
	my_set_obj_title(ModeSelect,title[SystemSetting.langue][3]);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_HOME, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void btn1_0_cb(gt_event_st * e) {
	char buffer[30];

	ClearNowcumulant();
	snprintf(buffer,sizeof(buffer),"%.2f",GetNowcumulant());
	gt_label_set_text(lab3, buffer);
}

gt_obj_st * gt_init_ClearAccumVol(void)
{
	ClearAccumVol =  gt_obj_create(NULL);
	my_set_obj_title(ClearAccumVol,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(ClearAccumVol, gt_color_hex(0x000000));
	img1 = NULL;
	lab2 = NULL;
	rect1 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	btn1 = NULL;
	lab3 = NULL;
	lab4 = NULL;


	char buffer[50];

	/** img1 */
	img1 = gt_img_create(ClearAccumVol);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab2 */
	lab2 = gt_label_create(ClearAccumVol);
	gt_obj_set_pos(lab2, 10, 120);
	gt_obj_set_size(lab2, 209, 75);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 32);
	gt_label_set_font_family_cn(lab2, 12);
	gt_label_set_font_family_en(lab2, 43);
	gt_label_set_font_family_fl(lab2, 54);
	gt_label_set_font_align(lab2, GT_ALIGN_RIGHT_MID);
	gt_label_set_text(lab2, title[SystemSetting.langue][1]);


	/** rect1 */
	rect1 = gt_rect_create(ClearAccumVol);
	gt_obj_set_pos(rect1, 10, 120);
	gt_obj_set_size(rect1, 209, 75);
	gt_obj_set_opa(rect1, GT_OPA_20);
	gt_rect_set_radius(rect1, 0);
	gt_rect_set_bg_color(rect1, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect1, gt_color_hex(0x778899));
	gt_rect_set_fill(rect1, 1);


	/** rect2 */
	rect2 = gt_rect_create(ClearAccumVol);
	gt_obj_set_pos(rect2, 220, 120);
	gt_obj_set_size(rect2, 40, 75);
	gt_obj_set_opa(rect2, GT_OPA_20);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect2, gt_color_hex(0x778899));
	gt_rect_set_fill(rect2, 1);


	/** rect3 */
	rect3 = gt_rect_create(ClearAccumVol);
	gt_obj_set_pos(rect3, 261, 120);
	gt_obj_set_size(rect3, 209, 75);
	gt_obj_set_opa(rect3, GT_OPA_20);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0x778899));
	gt_rect_set_fill(rect3, 1);


	/** btn1 */
	btn1 = gt_btn_create(ClearAccumVol);
	gt_obj_set_pos(btn1, 240, 250);
	gt_obj_set_size(btn1, 240, 70);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn1, 32);
	gt_btn_set_font_family_cn(btn1, 12);
	gt_btn_set_font_family_en(btn1, 43);
	gt_btn_set_font_family_fl(btn1, 54);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, title[SystemSetting.langue][2]);
	gt_btn_set_color_background(btn1, gt_color_hex(0xFF0000));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1, gt_color_hex(0x778899));
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab3 */
	lab3 = gt_label_create(ClearAccumVol);
	gt_obj_set_pos(lab3, 261, 120);
	gt_obj_set_size(lab3, 209, 75);
	gt_label_set_font_color(lab3, gt_color_hex(0x7FFF00));
	gt_label_set_font_size(lab3, 32);
	gt_label_set_font_family_en(lab3, 43);
	gt_label_set_font_family_cn(lab3, 12);
	gt_label_set_font_family_fl(lab3, 54);
	gt_label_set_font_align(lab3, GT_ALIGN_LEFT_MID);
	snprintf(buffer,sizeof(buffer),"%.2f",GetNowcumulant());
	gt_label_set_text(lab3, buffer);


	/** lab4 */
	lab4 = gt_label_create(ClearAccumVol);
	gt_obj_set_pos(lab4, 220, 120);
	gt_obj_set_size(lab4, 40, 75);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 24);
	gt_label_set_font_family_cn(lab4, 11);
	gt_label_set_font_family_en(lab4, 41);
	gt_label_set_font_family_fl(lab4, 53);
	gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab4, ":");


	return ClearAccumVol;
}

