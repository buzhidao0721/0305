#include "ui.h"


static const char title[5][2][50]={
	"精度校准",
	"校准完成！",

	"IV Set Calibration",
	"Calibration Completed!",

	"Calibración de IV Conjunto",
	"Calibración completada",

	"精度校準",
	"校準完成！",

	"Calibração de equipo",
	"Calibração completa!"


};

/** AutoAccuracyCalibrate3 */
gt_obj_st * AutoAccuracyCalibrate3 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab1 = NULL;

/** 返回 */
static void img1_0_cb(gt_event_st * e) {

	gt_disp_stack_go_back(5);

}


gt_obj_st * gt_init_AutoAccuracyCalibrate3(void)
{
	AutoAccuracyCalibrate3 =  gt_obj_create(NULL);
	my_set_obj_title(AutoAccuracyCalibrate3,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(AutoAccuracyCalibrate3, gt_color_hex(0x000000));
	img1 = NULL;
	lab1 = NULL;

	/** img1 */
	/** ReturnIcon */
	img1 = gt_img_create(AutoAccuracyCalibrate3);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab1 */
	lab1 = gt_label_create(AutoAccuracyCalibrate3);
	gt_obj_set_pos(lab1, 50, 130);
	gt_obj_set_size(lab1, 380, 80);
	gt_label_set_font_color(lab1, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab1, 32);
	gt_label_set_font_family_cn(lab1, 12);
	gt_label_set_font_family_en(lab1, 43);
	gt_label_set_font_family_fl(lab1, 54);
	gt_label_set_font_align(lab1, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab1, title[SystemSetting.langue][1]);


	return AutoAccuracyCalibrate3;
}

