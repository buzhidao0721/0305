#include "ui.h"

/*

	正在校准 6min

*/


static const char title[5][3][50]={
	"精度校准",
	"正在校准...",
	"时间：",

	"IV Set Calibration",
	"Calibrating...",
	"Time:",

	"Calibración de IV Conjunto",
	"En Calibración",
	"Tiempo:",

	"精度校準",
	"正在校準...",
	"時間:",

	"Calibração de equipo",
	"Calibrando",
	"Tempo:"

};



/** AutoAccuracyCalibrate4 */
gt_obj_st * AutoAccuracyCalibrate4 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * clock1 = NULL;


extern int BrandSerialNumber;
static int RecData;
static double AutoCalibdata2 = 0;
static void Back(gt_event_st * e) {

	TMC2226_MotorStop();
	gt_disp_stack_go_back(4);

}

static void clock1_0_cb(gt_obj_st * obj, void * user_data) {

	//电机停
	TMC2226_MotorStop();
    usb_input("%.2f",AutoCalibdata2);
    infusion_data.OldAutoCalibdata2 = AutoCalibdata2;
    infusion_data.AutoCalibdata2 = infusion_data.OldAutoCalibdata2 - infusion_data.AutoCalibdata1;

    //保存数据
    InfusionNode_t* tempnode = fineInfusionNodeByPosit(BrandSerialNumber);
    //取出内容
    tempnode->message.Calibdata1 = infusion_data.AutoCalibdata1;
    tempnode->message.Calibdata2 = infusion_data.AutoCalibdata2;
    //并且写入结构体

    writeInfusionTubeListToFlash();
    //校准后数据写入flash

	//进入下个界面
	gt_disp_stack_load_scr_anim(GT_SCR_ID_71, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

}

gt_obj_st * gt_init_AutoAccuracyCalibrate4()
{
	if(calibrate)
	{
		RecData = 2;
	}
	else
	{
		RecData = 1;
	}

	AutoAccuracyCalibrate4 =  gt_obj_create(NULL);
	my_set_obj_title(AutoAccuracyCalibrate4,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(AutoAccuracyCalibrate4, gt_color_hex(0x000000));
	img1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	clock1 = NULL;

	/** img1 */
	img1 = gt_img_create(AutoAccuracyCalibrate4);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, Back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab2 */
	lab2 = gt_label_create(AutoAccuracyCalibrate4);
	gt_obj_set_pos(lab2, 140, 95);
	gt_obj_set_size(lab2, 200, 50);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 32);
	gt_label_set_font_family_cn(lab2, 12);
	gt_label_set_font_family_en(lab2, 43);
	gt_label_set_font_family_fl(lab2, 54);
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, title[SystemSetting.langue][1]);


	/** lab3 */
	lab3 = gt_label_create(AutoAccuracyCalibrate4);
	gt_obj_set_pos(lab3, 100, 150);
	gt_obj_set_size(lab3, 100, 40);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 32);
	gt_label_set_font_family_cn(lab3, 12);
	gt_label_set_font_family_en(lab3, 43);
	gt_label_set_font_family_fl(lab3, 54);
	gt_label_set_font_align(lab3, GT_ALIGN_RIGHT_MID);
	gt_label_set_text(lab3, title[SystemSetting.langue][2]);


	/** clock1 */
	clock1 = gt_clock_create(AutoAccuracyCalibrate4);
	gt_obj_set_pos(clock1, 200, 150);
	gt_obj_set_size(clock1, 180, 40);
	gt_clock_set_font_color(clock1, gt_color_hex(0xffffff));
	gt_clock_set_font_size(clock1, 32);
	gt_clock_set_font_family_en(clock1, 42);
	gt_clock_set_font_align(clock1, GT_ALIGN_LEFT_MID);
	gt_clock_set_alert_time(clock1, 0, 0, 0);
	gt_clock_set_mode(clock1, GT_CLOCK_MODE_COUNTDOWN);
	if(RecData == 1)
	{
		gt_clock_set_time(clock1, 00, 06, 00);
	}
	else if(RecData == 2)
	{
		gt_clock_set_time(clock1, 00, 02, 00);
	}

	gt_clock_set_format(clock1, "hh:mm:ss");
	gt_clock_start(clock1);
	//添加倒计时结束回调事件及函数
	gt_clock_set_alert_cb(clock1, clock1_0_cb, NULL);

	MotorCALIBRRun(RecData);


	return AutoAccuracyCalibrate4;
}

