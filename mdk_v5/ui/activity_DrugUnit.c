#include "ui.h"


/** DrugUnit */
gt_obj_st * DrugUnit = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;


static const char title[5][1][50]={
	"药量单位",

	"Dose Unit",

	"Unidad de Dosis",

	"藥量單位",

	"Unidade de dose"

};


static void back(gt_event_st * e) {
	gt_disp_stack_go_back(1);
}

static void Confirm(gt_event_st * e) {

	char buffer[30];
	WeightMode.Med_Uint = atoi(e->user_data);
	WriteWeightModeMessageToFlash();
	snprintf(buffer,sizeof(buffer),"%d",WeightMode.Med_Uint);
	not_first_start_write_history_info(EA_Amend,Ev_SetMedicineUint,buffer);
	UpdateWeightModeTheDisplay(CHANGE_MedicineUNIT);
	gt_disp_stack_go_back(1);

}

gt_obj_st * gt_init_DrugUnit(void)
{
	DrugUnit =  gt_obj_create(NULL);
	my_set_obj_title(DrugUnit,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(DrugUnit, gt_color_hex(0x000000));
	img1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;

	/** img1 */
	img1 = gt_img_create(DrugUnit);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(DrugUnit);
	gt_obj_set_pos(btn2, 10, 61);
	gt_obj_set_size(btn2, 226, 60);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 32);
	gt_btn_set_font_family_cn(btn2, 12);
	gt_btn_set_font_family_en(btn2, 43);
	gt_btn_set_font_family_fl(btn2, 54);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, "ug");
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn2, 4);
	gt_btn_set_border_width(btn2,2);
	gt_obj_add_event_cb(btn2, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, "0");

	/** btn3 */
	btn3 = gt_btn_create(DrugUnit);
	gt_obj_set_pos(btn3, 240, 61);
	gt_obj_set_size(btn3, 226, 60);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn3, 32);
	gt_btn_set_font_family_cn(btn3, 12);
	gt_btn_set_font_family_en(btn3, 43);
	gt_btn_set_font_family_fl(btn3, 54);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, "mg");
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn3, 4);
	gt_btn_set_border_width(btn3,2);
	gt_obj_add_event_cb(btn3, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	/** btn4 */
	btn4 = gt_btn_create(DrugUnit);
	gt_obj_set_pos(btn4, 10, 125);
	gt_obj_set_size(btn4, 226, 60);
	gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn4, 32);
	gt_btn_set_font_family_cn(btn4, 12);
	gt_btn_set_font_family_en(btn4, 43);
	gt_btn_set_font_family_fl(btn4, 54);
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4, "g");
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn4, 4);
	gt_btn_set_border_width(btn4,2);
	gt_obj_add_event_cb(btn4, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, "2");

	/** btn5 */
	btn5 = gt_btn_create(DrugUnit);
	gt_obj_set_pos(btn5, 240, 125);
	gt_obj_set_size(btn5, 226, 60);
	gt_btn_set_font_color(btn5, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn5, 32);
	gt_btn_set_font_family_cn(btn5, 12);
	gt_btn_set_font_family_en(btn5, 43);
	gt_btn_set_font_family_fl(btn5, 54);
	gt_btn_set_font_align(btn5, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn5, "ng");
	gt_btn_set_color_background(btn5, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn5, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn5,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn5, 4);
	gt_btn_set_border_width(btn5,2);
	gt_obj_add_event_cb(btn5, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, "3");

	return DrugUnit;
}

