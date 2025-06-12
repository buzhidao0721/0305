#include "ui.h"

/*
	将输液器尾端放入空的量杯中

*/





static const char title[5][2][70]={
	"精度校准",
	"请连接数据线",


	"IV Set Calibration",
	"Put the IV set into empty counting cup.",


	"Calibración de IV Conjunto",
	"Pon el conjunto IV en una taza de conteo vacía.",


	"精度校準",
	"請將輸液器終端放入空的量杯。",


	"Calibração de equipo",
	"Coloque o equipo em um copo de contagem vazio."
};


static int RecData;
static int step = 1;
static char buffer = NULL;
static int time = 0;

/** AutoAccuracyCalibrate */
gt_obj_st * AutoAccuracyCalibrate5 = NULL;
static gt_obj_st * lab1 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * rect1 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * clock1 = NULL;

static void Back(gt_event_st * e) {

	TMC2226_MotorStop();
	gt_disp_stack_go_back(2);
}


static void Run(gt_event_st * e){

	gt_disp_stack_load_scr_anim(GT_SCR_ID_69, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

}

gt_obj_st * gt_init_AutoAccuracyCalibrate5()
{

	AutoAccuracyCalibrate5 =  gt_obj_create(NULL);
	my_set_obj_title(AutoAccuracyCalibrate5,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(AutoAccuracyCalibrate5, gt_color_hex(0x000000));

    /** img1 */
    img1 = gt_img_create(AutoAccuracyCalibrate5);
    gt_obj_set_pos(img1, 0, 250);
    gt_obj_set_size(img1, 60, 70);
    gt_img_set_src(img1, "f:img_back_80x70.png");
    gt_obj_add_event_cb(img1, Back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


    /** btn2 */
	btn2 = gt_btn_create(AutoAccuracyCalibrate5);
	gt_obj_set_pos(btn2, 370, 270);
	gt_obj_set_size(btn2, 110, 50);
	gt_btn_set_font_color(btn2, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn2, 24);
	gt_btn_set_font_family_cn(btn2, 11);
	gt_btn_set_font_family_en(btn2, 41);
	gt_btn_set_font_family_fl(btn2, 53);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, "OK");
	gt_btn_set_color_background(btn2, gt_color_hex(0x00ff40));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn2, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn2,4);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, Run, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

    /** lab2 */
    lab2 = gt_label_create(AutoAccuracyCalibrate5);
    gt_obj_set_pos(lab2, 40, 140);
    gt_obj_set_size(lab2, 400, 80);
    gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
    gt_label_set_font_size(lab2, 32);
    gt_label_set_font_family_cn(lab2, 12);
    gt_label_set_font_family_en(lab2, 43);
    gt_label_set_font_family_fl(lab2, 54);
    gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);

    gt_label_set_text(lab2, title[SystemSetting.langue][1]);

	return AutoAccuracyCalibrate5;
}

