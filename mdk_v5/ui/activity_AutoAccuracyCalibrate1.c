#include "ui.h"

/*
	将输液器尾端放入空的量杯中

*/





static const char title[5][2][70]={
	"精度校准",
	"请将输液器终端放入空的量杯。",


	"IV Set Calibration",
	"Put the IV set into empty counting cup.",


	"Calibración de IV Conjunto",
	"Pon el conjunto IV en una taza de conteo vacía.",


	"精度校準",
	"請將輸液器終端放入空的量杯。",


	"Calibração de equipo",
	"Coloque o equipo em um copo de contagem vazio."
};




/** AutoAccuracyCalibrate */
gt_obj_st * AutoAccuracyCalibrate1 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * img1 = NULL;
static int RecData;
static int step = 1;
static char buffer = NULL;
static int time = 0;
static double AutoCalibdata1 = 0;


static void Back(gt_event_st * e) {

	gt_disp_stack_go_back(2);
}

static void Run(gt_event_st * e) {
	gt_disp_stack_load_scr_anim(GT_SCR_ID_70, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void Timer_OneSecond(gt_event_st * e){
    if(infusion_data.AutoCalibdata1 > (infusion_data.OldAutoCalibdata1 + 5))
    {
        time++;
        if(infusion_data.AutoCalibdata1 > (infusion_data.OldAutoCalibdata1 + 5) && time >= 5)
        {
            usb_input("%.2f",AutoCalibdata1);
            infusion_data.OldAutoCalibdata1 = AutoCalibdata1;
            Run(NULL);
        }
    }
    else
        time = 0;
}

gt_obj_st * gt_init_AutoAccuracyCalibrate1()
{


	AutoAccuracyCalibrate1 =  gt_obj_create(NULL);
	gt_obj_add_event_cb(AutoAccuracyCalibrate1, Timer_OneSecond,MY_ONE_SECONDS_TIME, NULL);
	my_set_obj_title(AutoAccuracyCalibrate1,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(AutoAccuracyCalibrate1, gt_color_hex(0x000000));
    lab2 = NULL;
    img1 = NULL;
    /** img1 */
    img1 = gt_img_create(AutoAccuracyCalibrate1);
    gt_obj_set_pos(img1, 0, 250);
    gt_obj_set_size(img1, 60, 70);
    gt_img_set_src(img1, "f:img_back_80x70.png");
    gt_obj_add_event_cb(img1, Back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

    /** lab2 */
    lab2 = gt_label_create(AutoAccuracyCalibrate1);
    gt_obj_set_pos(lab2, 40, 140);
    gt_obj_set_size(lab2, 400, 80);
    gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
    gt_label_set_font_size(lab2, 32);
    gt_label_set_font_family_cn(lab2, 12);
    gt_label_set_font_family_en(lab2, 43);
    gt_label_set_font_family_fl(lab2, 54);
    gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);

    gt_label_set_text(lab2, title[SystemSetting.langue][1]);

	return AutoAccuracyCalibrate1;
}

