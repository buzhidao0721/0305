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



/** AccuracyCalibrate2 */
gt_obj_st * AccuracyCalibrate2 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab4 = NULL;
static _gt_timer_st * timer_run_1000msec = NULL;
static _gt_timer_st * timer_run_300msec = NULL;


static int CalibrationTimeSec;
static int RecData;
static char buffer[50];

static void Back(gt_event_st * e) {

	TMC2226_MotorStop();
	gt_disp_stack_go_back(2);
	DEL_TIMER_VAL(timer_run_1000msec);
	DEL_TIMER_VAL(timer_run_300msec);

}

static void Next_Step(gt_event_st * e) {

	//电机停
	TMC2226_MotorStop();
	DEL_TIMER_VAL(timer_run_1000msec);
	DEL_TIMER_VAL(timer_run_300msec);
	//进入下个界面
	gt_disp_stack_load_scr_anim(GT_SCR_ID_52, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

}

#if 0
static void clock1_0_cb(gt_obj_st * obj, void * user_data) {

	//电机停
	TMC2226_MotorStop();
	//进入下个界面
	gt_disp_stack_load_scr_anim(GT_SCR_ID_52, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

}
#endif

static void one_sec_timer(gt_event_st * e)
{
    char buffer[50];
    CalibrationTimeSec -- ;
	if(CalibrationTimeSec > 0)
	{
		snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",CalibrationTimeSec/3600,(CalibrationTimeSec/60)%60,CalibrationTimeSec%60);
		gt_label_set_text(lab4, buffer);
	}
	else if(CalibrationTimeSec <= 0)
	{
		CalibrationTimeSec = 0;
		gt_label_set_text(lab4, "00:00:00");
	}

	if(RecData == 1)
	{
		if(MotorControl.s_count >= 640000)
		{

			//电机停
			TMC2226_MotorStop();
			DEL_TIMER_VAL(timer_run_1000msec);
			DEL_TIMER_VAL(timer_run_300msec);
			//进入下个界面
			gt_disp_stack_load_scr_anim(GT_SCR_ID_52, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

		}
	}
	else if(RecData == 2)
	{
		if(MotorControl.s_count >= 160000)
		{
			//电机停
			TMC2226_MotorStop();
			DEL_TIMER_VAL(timer_run_1000msec);
			DEL_TIMER_VAL(timer_run_300msec);
			//进入下个界面
			gt_disp_stack_load_scr_anim(GT_SCR_ID_52, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
		}
	}

}

gt_obj_st * gt_init_AccuracyCalibrate2()
{
	if(calibrate)
	{
		RecData = 2;
	}
	else
	{
		RecData = 1;
	}


	AccuracyCalibrate2 =  gt_obj_create(NULL);
	my_set_obj_title(AccuracyCalibrate2,title[SystemSetting.langue][0]);
	gt_obj_add_event_cb(AccuracyCalibrate2,one_sec_timer,MY_ONE_SECONDS_TIME,NULL);
	gt_screen_set_bgcolor(AccuracyCalibrate2, gt_color_hex(0x000000));
	img1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	timer_run_1000msec = NULL;
	timer_run_300msec = NULL;

	/** img1 */
	img1 = gt_img_create(AccuracyCalibrate2);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, Back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** lab2 */
	lab2 = gt_label_create(AccuracyCalibrate2);
	gt_obj_set_pos(lab2, 120, 95);
	gt_obj_set_size(lab2, 240, 50);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 32);
	gt_label_set_font_family_cn(lab2, 12);
	gt_label_set_font_family_en(lab2, 43);
	gt_label_set_font_family_fl(lab2, 54);
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, title[SystemSetting.langue][1]);


	/** lab3 */
	lab3 = gt_label_create(AccuracyCalibrate2);
	gt_obj_set_pos(lab3, 100, 150);
	gt_obj_set_size(lab3, 100, 40);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 32);
	gt_label_set_font_family_cn(lab3, 12);
	gt_label_set_font_family_en(lab3, 43);
	gt_label_set_font_family_fl(lab3, 54);
	gt_label_set_font_align(lab3, GT_ALIGN_RIGHT_MID);
	gt_label_set_text(lab3, title[SystemSetting.langue][2]);



	/** lab4 */
	lab4 = gt_label_create(AccuracyCalibrate2);
	gt_obj_set_pos(lab4, 200, 150);
	gt_obj_set_size(lab4, 180, 40);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 32);
	gt_label_set_font_family_cn(lab4, 12);
	gt_label_set_font_family_en(lab4, 43);
	gt_label_set_font_family_fl(lab4, 54);
	gt_label_set_font_align(lab4, GT_ALIGN_RIGHT_MID);
	if(RecData == 1)
	{
		CalibrationTimeSec = 360;
		TMC2226_MotorRun(1,0,1000);
	}
	else if(RecData == 2)
	{
		CalibrationTimeSec = 120;
		TMC2226_MotorRun(1,0,3000);
	}
    snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",CalibrationTimeSec/3600,(CalibrationTimeSec/60)%60,CalibrationTimeSec%60);
	gt_label_set_text(lab4, buffer);

	#if 0
	/** clock1 */
	clock1 = gt_clock_create(AccuracyCalibrate2);
	gt_obj_set_pos(clock1, 200, 150);
	gt_obj_set_size(clock1, 180, 40);
	gt_clock_set_font_color(clock1, gt_color_hex(0xffffff));
	gt_clock_set_font_size(clock1, 32);
	gt_clock_set_font_family_en(clock1, 42);
	gt_clock_set_font_align(clock1, GT_ALIGN_LEFT_MID);
	gt_clock_set_alert_time(clock1, 0, 0, 0);
	// gt_clock_get_time(clock1,&remaining_time);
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
	#endif

	return AccuracyCalibrate2;
}

