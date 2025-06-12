#include "ui.h"


/** DoseUnit */
gt_obj_st * DoseUnit = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * btn7 = NULL;
static gt_obj_st * btn8 = NULL;
static gt_obj_st * btn9 = NULL;



static const char title[5][1][50]={
	"剂量单位",

	"Dose Rate Unit",

	"Unidad de Tasa de Dosis",

	"劑量單位",

	"Unidade de taxa de dose"

};


static void img1_0_cb(gt_event_st * e) {
	gt_disp_stack_go_back(1);
}

static void btn1_0_cb(gt_event_st * e) {

	char buffer[30];
	WeightMode.DS_Uint = atoi(e->user_data);
	WriteWeightModeMessageToFlash();
	snprintf(buffer,sizeof(buffer),"%d",WeightMode.DS_Uint);
	not_first_start_write_history_info(EA_Amend,Ev_SetDoseUnit,buffer);
	UpdateWeightModeTheDisplay(CHANGE_DOSUNIT);

	gt_disp_stack_go_back(1);
}

gt_obj_st * gt_init_DoseUnit(void)
{
	DoseUnit =  gt_obj_create(NULL);
	my_set_obj_title(DoseUnit,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(DoseUnit, gt_color_hex(0x000000));
	img1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	btn7 = NULL;
	btn8 = NULL;
	btn9 = NULL;


	/** img1 */
	img1 = gt_img_create(DoseUnit);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

		/** btn2 */
	btn2 = gt_btn_create(DoseUnit);
	gt_obj_set_pos(btn2, 10, 61);
	gt_obj_set_size(btn2, 226, 44);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 32);
	gt_btn_set_font_family_cn(btn2, 12);
	gt_btn_set_font_family_en(btn2, 43);
	gt_btn_set_font_family_fl(btn2, 54);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, "ug/kg/min");
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn2, 4);
	gt_btn_set_border_width(btn2,2);
	gt_obj_add_event_cb(btn2, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "0");

	/** btn3 */
	btn3 = gt_btn_create(DoseUnit);
	gt_obj_set_pos(btn3, 240, 61);
	gt_obj_set_size(btn3, 226, 44);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn3, 32);
	gt_btn_set_font_family_cn(btn3, 12);
	gt_btn_set_font_family_en(btn3, 43);
	gt_btn_set_font_family_fl(btn3, 54);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, "ug/kg/h");
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn3, 4);
	gt_btn_set_border_width(btn3,2);
	gt_obj_add_event_cb(btn3, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	/** btn4 */
	btn4 = gt_btn_create(DoseUnit);
	gt_obj_set_pos(btn4, 10, 109);
	gt_obj_set_size(btn4, 226, 44);
	gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn4, 32);
	gt_btn_set_font_family_cn(btn4, 12);
	gt_btn_set_font_family_en(btn4, 43);
	gt_btn_set_font_family_fl(btn4, 54);
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4, "ng/kg/min");
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn4, 4);
	gt_btn_set_border_width(btn4,2);
	gt_obj_add_event_cb(btn4, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "2");

	/** btn5 */
	btn5 = gt_btn_create(DoseUnit);
	gt_obj_set_pos(btn5, 240, 109);
	gt_obj_set_size(btn5, 226, 44);
	gt_btn_set_font_color(btn5, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn5, 32);
	gt_btn_set_font_family_cn(btn5, 12);
	gt_btn_set_font_family_en(btn5, 43);
	gt_btn_set_font_family_fl(btn5, 54);
	gt_btn_set_font_align(btn5, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn5, "ng/kg/h");
	gt_btn_set_color_background(btn5, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn5, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn5,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn5, 4);
	gt_btn_set_border_width(btn5,2);
	gt_obj_add_event_cb(btn5, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "3");

	/** btn6 */
	btn6 = gt_btn_create(DoseUnit);
	gt_obj_set_pos(btn6, 10, 157);
	gt_obj_set_size(btn6, 226, 44);
	gt_btn_set_font_color(btn6, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn6, 32);
	gt_btn_set_font_family_cn(btn6, 12);
	gt_btn_set_font_family_en(btn6, 43);
	gt_btn_set_font_family_fl(btn6, 54);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn6, "mg/kg/min");
	gt_btn_set_color_background(btn6, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn6, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn6,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn6, 4);
	gt_btn_set_border_width(btn6,2);
	gt_obj_add_event_cb(btn6, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "4");

	/** btn7 */
	btn7 = gt_btn_create(DoseUnit);
	gt_obj_set_pos(btn7, 240, 157);
	gt_obj_set_size(btn7, 226, 44);
	gt_btn_set_font_color(btn7, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn7, 32);
	gt_btn_set_font_family_cn(btn7, 12);
	gt_btn_set_font_family_en(btn7, 43);
	gt_btn_set_font_family_fl(btn7, 54);
	gt_btn_set_font_align(btn7, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn7, "mg/kg/h");
	gt_btn_set_color_background(btn7, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn7, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn7,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn7, 4);
	gt_btn_set_border_width(btn7,2);
	gt_obj_add_event_cb(btn7, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "5");

	/** btn8 */
	btn8 = gt_btn_create(DoseUnit);
	gt_obj_set_pos(btn8, 10, 205);
	gt_obj_set_size(btn8, 226, 44);
	gt_btn_set_font_color(btn8, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn8, 32);
	gt_btn_set_font_family_cn(btn8, 12);
	gt_btn_set_font_family_en(btn8, 43);
	gt_btn_set_font_family_fl(btn8, 54);
	gt_btn_set_font_align(btn8, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn8, "g/kg/min");
	gt_btn_set_color_background(btn8, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn8, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn8,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn8, 4);
	gt_btn_set_border_width(btn8,2);
	gt_obj_add_event_cb(btn8, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "6");

	/** btn9 */
	btn9 = gt_btn_create(DoseUnit);
	gt_obj_set_pos(btn9, 240, 205);
	gt_obj_set_size(btn9, 226, 44);
	gt_btn_set_font_color(btn9, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn9, 32);
	gt_btn_set_font_family_cn(btn9, 12);
	gt_btn_set_font_family_en(btn9, 43);
	gt_btn_set_font_family_fl(btn9, 54);
	gt_btn_set_font_align(btn9, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn9, "g/kg/h");
	gt_btn_set_color_background(btn9, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn9, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn9,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn9, 4);
	gt_btn_set_border_width(btn9,2);
	gt_obj_add_event_cb(btn9, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "7");



	return DoseUnit;
}

