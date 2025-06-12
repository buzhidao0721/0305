#include "ui.h"

static const char title[5][4][50]={
    "精度校准",
	"手动校准",
	"自动校准",
	"主菜单",

    "IV Set Calibration",
    "Manual Calibration",
    "Auto Calibration",
    "Main Menu",

    "Calibración de IV Conjunto",
    "Calibración Manual",
    "Calibración Automática",
    "Menú Principal",

    "精度校準",
    "手動校準",
    "自動校準",
    "主菜單",

    "Calibração de equipo",
    "Calibração Manual",
    "Calibração Automática",
    "Menu principal"

};



/** DrugSet */
gt_obj_st * IVSetCalibration = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;

static void back(gt_event_st * e){
	img1 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	gt_disp_stack_go_back(1);
};
/*手动校准*/
static void self_calibration(gt_event_st * e) {
	img1 = NULL;
	btn1 = NULL;
	btn2 = NULL;

	brandchoice2_from = 3;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_88, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}
/*自动校准*/
static void Manual_calibration(gt_event_st * e) {
	img1 = NULL;
	btn1 = NULL;
	btn2 = NULL;

	brandchoice2_from = 6;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_88, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


gt_obj_st * gt_init_AccuracyCalibrate(void)
{
	img1 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	IVSetCalibration =  gt_obj_create(NULL);
	my_set_obj_title(IVSetCalibration,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(IVSetCalibration, gt_color_hex(0x000000));


	char buffer[50];

	/** img1 */
	img1 = gt_img_create(IVSetCalibration);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	btn1 = gt_btn_create(IVSetCalibration);
	gt_obj_set_pos(btn1, 10, 61);
	gt_obj_set_size(btn1, 460, 60);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn1, 32);
	gt_btn_set_font_family_cn(btn1, 12);
	gt_btn_set_font_family_en(btn1, 43);
	gt_btn_set_font_family_fl(btn1, 54);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, title[SystemSetting.langue][1]);
	gt_btn_set_color_background(btn1, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn1, 4);
	gt_btn_set_border_width(btn1,2);
	gt_obj_add_event_cb(btn1, self_calibration, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(IVSetCalibration);
	gt_obj_set_pos(btn2, 10, 125);
	gt_obj_set_size(btn2, 460, 60);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 32);
	gt_btn_set_font_family_cn(btn2, 12);
	gt_btn_set_font_family_en(btn2, 43);
	gt_btn_set_font_family_fl(btn2, 54);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, title[SystemSetting.langue][2]);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn2, 4);
	gt_btn_set_border_width(btn2,2);
	gt_obj_add_event_cb(btn2, Manual_calibration, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	return IVSetCalibration;
}

