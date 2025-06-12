#include "ui.h"


/** PressureUnit */
gt_obj_st * PressureUnit = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;


Pressure_Uint temp;

static const char title[5][1][50]={
	"压力单位",

	"Unit of Pressure",

	"Unidad de Presión",

	"壓力單位",

	"Unidade de pressão"
};


/*Back*/
static void img1_0_cb(gt_event_st * e) {
	gt_disp_stack_go_back(1);

}


/*OK*/
static void btn1_0_cb(gt_event_st * e) {
	char buffer[30];
	ParamSetting.PressUint = atoi(e->user_data);
	WriteParamSettingMessageToFlash();
	snprintf(buffer,sizeof(buffer),"%s",GetPressUintString(ParamSetting.PressUint));
	not_first_start_write_history_info(EA_Amend,Ev_SetPressUnit,buffer);

	gt_disp_stack_go_back(1);
}

// static void Select_bar(gt_event_st * e) {

// 	temp = P_bar;
// 	gt_radio_set_selected(radio3);
// }
// static void Select_psi(gt_event_st * e) {

// 	temp = P_psi;
// 	gt_radio_set_selected(radio4);
// }
// static void Select_kpa(gt_event_st * e) {

// 	temp = P_KPa;
// 	gt_radio_set_selected(radio2);
// }
// static void Select_mmhg(gt_event_st * e) {

// 	temp = P_mmHg;
// 	gt_radio_set_selected(radio1);
// }

gt_obj_st * gt_init_PressureUnit(void)
{
	PressureUnit =  gt_obj_create(NULL);
	my_set_obj_title(PressureUnit,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(PressureUnit, gt_color_hex(0x000000));

	img1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;


	/** img1 */
	/** 压力单位--返回 */
	img1 = gt_img_create(PressureUnit);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn2 */
	btn2 = gt_btn_create(PressureUnit);
	gt_obj_set_pos(btn2, 10, 61);
	gt_obj_set_size(btn2, 226, 60);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 32);
	gt_btn_set_font_family_cn(btn2, 12);
	gt_btn_set_font_family_en(btn2, 43);
	gt_btn_set_font_family_fl(btn2, 54);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, "bar");
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn2, 4);
	gt_btn_set_border_width(btn2,2);
	gt_obj_add_event_cb(btn2, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "2");



	/** btn3 */
	btn3 = gt_btn_create(PressureUnit);
	gt_obj_set_pos(btn3, 240, 61);
	gt_obj_set_size(btn3, 226, 60);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn3, 32);
	gt_btn_set_font_family_cn(btn3, 12);
	gt_btn_set_font_family_en(btn3, 43);
	gt_btn_set_font_family_fl(btn3, 54);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, "psi");
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn3, 4);
	gt_btn_set_border_width(btn3,2);
	gt_obj_add_event_cb(btn3, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "3");



	/** btn4 */
	btn4 = gt_btn_create(PressureUnit);
	gt_obj_set_pos(btn4, 10, 125);
	gt_obj_set_size(btn4, 226, 60);
	gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn4, 32);
	gt_btn_set_font_family_cn(btn4, 12);
	gt_btn_set_font_family_en(btn4, 43);
	gt_btn_set_font_family_fl(btn4, 54);
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4, "kPa");
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn4, 4);
	gt_btn_set_border_width(btn4,2);
	gt_obj_add_event_cb(btn4, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");



	/** btn5 */
	btn5 = gt_btn_create(PressureUnit);
	gt_obj_set_pos(btn5, 240, 125);
	gt_obj_set_size(btn5, 226, 60);
	gt_btn_set_font_color(btn5, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn5, 32);
	gt_btn_set_font_family_cn(btn5, 12);
	gt_btn_set_font_family_en(btn5, 43);
	gt_btn_set_font_family_fl(btn5, 54);
	gt_btn_set_font_align(btn5, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn5, "mmHg");
	gt_btn_set_color_background(btn5, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn5, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn5,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn5, 4);
	gt_btn_set_border_width(btn5,2);
	gt_obj_add_event_cb(btn5, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "0");


	return PressureUnit;
}

