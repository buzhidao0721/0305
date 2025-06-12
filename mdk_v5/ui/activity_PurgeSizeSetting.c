#include "ui.h"


/** PurgeSizeSetting */
gt_obj_st * PurgeSizeSetting = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;
static gt_obj_st * btn6 = NULL;



static const char title[5][1][50]={
	"气泡大小",

	"Bubble Size",

	"Tamaño de Burbuja",

	"氣泡大小",

	"Tamanho da bolha"

};


static void back(gt_event_st * e) {
	gt_disp_stack_go_back(1);
}

static void Confirm(gt_event_st * e){
	char buffer[30];

	ParamSetting.BubbleSize = atoi(e->user_data);
	WriteParamSettingMessageToFlash();
	snprintf(buffer,sizeof(buffer),"%d",ParamSetting.BubbleSize);
	not_first_start_write_history_info(EA_Amend,Ev_SetBubbleSize,buffer);
	gt_disp_stack_go_back(1);
}





gt_obj_st * gt_init_PurgeSizeSetting(void)
{
	PurgeSizeSetting =  gt_obj_create(NULL);
	my_set_obj_title(PurgeSizeSetting,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(PurgeSizeSetting, gt_color_hex(0x000000));
	img1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;


	/** img1 */
	img1 = gt_img_create(PurgeSizeSetting);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

		/** btn2 */
	btn2 = gt_btn_create(PurgeSizeSetting);
	gt_obj_set_pos(btn2, 15, 61);
	gt_obj_set_size(btn2, 221, 60);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 32);
	gt_btn_set_font_family_cn(btn2, 12);
	gt_btn_set_font_family_en(btn2, 43);
	gt_btn_set_font_family_fl(btn2, 54);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, "50uL");
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn2, 4);
	gt_btn_set_border_width(btn2,2);
	gt_obj_add_event_cb(btn2, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, "50");



	/** btn3 */
	btn3 = gt_btn_create(PurgeSizeSetting);
	gt_obj_set_pos(btn3, 245, 61);
	gt_obj_set_size(btn3, 221, 60);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn3, 32);
	gt_btn_set_font_family_cn(btn3, 12);
	gt_btn_set_font_family_en(btn3, 43);
	gt_btn_set_font_family_fl(btn3, 54);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, "100uL");
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn3, 4);
	gt_btn_set_border_width(btn3,2);
	gt_obj_add_event_cb(btn3, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, "100");



	/** btn4 */
	btn4 = gt_btn_create(PurgeSizeSetting);
	gt_obj_set_pos(btn4, 15, 125);
	gt_obj_set_size(btn4, 221, 60);
	gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn4, 32);
	gt_btn_set_font_family_cn(btn4, 12);
	gt_btn_set_font_family_en(btn4, 43);
	gt_btn_set_font_family_fl(btn4, 54);
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4, "250uL");
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn4, 4);
	gt_btn_set_border_width(btn4,2);
	gt_obj_add_event_cb(btn4, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, "250");



	/** btn5 */
	btn5 = gt_btn_create(PurgeSizeSetting);
	gt_obj_set_pos(btn5, 245, 125);
	gt_obj_set_size(btn5, 221, 60);
	gt_btn_set_font_color(btn5, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn5, 32);
	gt_btn_set_font_family_cn(btn5, 12);
	gt_btn_set_font_family_en(btn5, 43);
	gt_btn_set_font_family_fl(btn5, 54);
	gt_btn_set_font_align(btn5, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn5, "500uL");
	gt_btn_set_color_background(btn5, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn5, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn5,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn5, 4);
	gt_btn_set_border_width(btn5,2);
	gt_obj_add_event_cb(btn5, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, "500");

	/** btn6 */
	btn6 = gt_btn_create(PurgeSizeSetting);
	gt_obj_set_pos(btn6, 15, 189);
	gt_obj_set_size(btn6, 221, 60);
	gt_btn_set_font_color(btn6, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn6, 32);
	gt_btn_set_font_family_cn(btn6, 12);
	gt_btn_set_font_family_en(btn6, 43);
	gt_btn_set_font_family_fl(btn6, 54);
	gt_btn_set_font_align(btn6, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn6, "800uL");
	gt_btn_set_color_background(btn6, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn6, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn6,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn6, 4);
	gt_btn_set_border_width(btn6,2);
	gt_obj_add_event_cb(btn6, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, "800");



	return PurgeSizeSetting;
}

