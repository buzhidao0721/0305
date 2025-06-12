#include "ui.h"
static const char title[5][23][70]={
	"自动检测",
    "开始测试",
    "喇叭音量是否有变化？",
    "屏幕亮度是否有变化？",
    "请扳动夹管旋钮",
    "请连接电源线",
    "请断开电源线",
    "请打开输液管罗伯特夹",
	"请安装输液管",
    "请更换不同输液管",
    "超声检测已完成",
    "请连接数据线",
    "请将输液器终端放入空的量杯",
    "正在校准...",
    "请将输液器终端连接压力表",
    "检测已完成",
    "是",
    "否",
    "请产生一段气泡",
    "排气",
    "完成",
    "屏幕测试",
    "下一步"


	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
    "",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	""

};

/** AutoCalibration */
gt_obj_st * AutoCalibration = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab1 = NULL;
static gt_obj_st * lab9 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * rect8 = NULL;
static gt_obj_st * clock1 = NULL;

static int step = 0;
static int PrecisionSeq = 0;
static int TMC2226 = 0;
static int tube = 1;
static int power = 1;
static double voice = 1;

/** 返回 */
static void back(gt_event_st * e) {
    step = 0;
    voice = 0;
    tube = 1;
    power = 1;
    TMC2226_MotorStop();
	gt_disp_stack_go_back(1);
}

static void clock1_0_cb(gt_obj_st * obj, void * user_data) {

	//电机停
	TMC2226_MotorStop();

}


static void OneSecond(gt_event_st * e){

    if(step == 2)
    {
        WT588F_Send_Data(0xE0 + (uint32_t)voice*2-1);
        delay_ms(8);
        WT588F_Send_Data(0x04); //Play the key.wav
        voice++;
        if(voice >= 8)
            voice = 1;
    }
    else if(step == 3)
    {
	    tmr_channel_value_set(TMR13, TMR_SELECT_CHANNEL_1, (uint32_t)(100+50 * voice -1));   //Divide 50% into eight parts
        voice++;
        if(voice >= 8)
            voice = 1;

    }else if(step == 4)
    {
        if(tube){
            if(sensorpack.RightKnobStatus == 1){
				gt_obj_set_visible(rect8,GT_VISIBLE);
				gt_obj_set_visible(btn6,GT_VISIBLE);
				gt_obj_set_visible(lab9,GT_VISIBLE);

                if(SystemSetting.langue == Chinese)
                    gt_label_set_text(lab9,"夹管旋钮无异常");
                else if(SystemSetting.langue == English)
                    gt_label_set_text(lab9,"Please enter the drop count");
                else if(SystemSetting.langue == Spanish)
                    gt_label_set_text(lab9,"Ingrese el conteo de gotas");
                else if(SystemSetting.langue == Chinese2)
                    gt_label_set_text(lab9,"請輸入滴數");
                else if(SystemSetting.langue == Portuguese)
                    gt_label_set_text(lab9,"Insira a contagem de gotas");
                tube = 0;
            }
        }
    }else if(step == 5)
    {
        if(power){
            if(DC_PWR){
				gt_obj_set_visible(rect8,GT_VISIBLE);
				gt_obj_set_visible(btn6,GT_VISIBLE);
				gt_obj_set_visible(lab9,GT_VISIBLE);
                gt_label_set_text(lab1, title[SystemSetting.langue][6]);
                if(SystemSetting.langue == Chinese)
                    gt_label_set_text(lab9,"电源检测完毕");
                else if(SystemSetting.langue == English)
                    gt_label_set_text(lab9,"Please enter the drop count");
                else if(SystemSetting.langue == Spanish)
                    gt_label_set_text(lab9,"Ingrese el conteo de gotas");
                else if(SystemSetting.langue == Chinese2)
                    gt_label_set_text(lab9,"請輸入滴數");
                else if(SystemSetting.langue == Portuguese)
                    gt_label_set_text(lab9,"Insira a contagem de gotas");
                power = 0;
            }
        }
        voice = 0;

    }else if(step == 6)
    {

		gt_obj_set_visible(btn1,GT_INVISIBLE);
	    gt_obj_set_visible(btn2,GT_INVISIBLE);
	    gt_obj_set_visible(btn3,GT_INVISIBLE);
        if((sensorpack.DownPressure >= (SystemMaintain.AD0_Notube+100)) && sensorpack.RightKnobStatus == 1){
	        gt_label_set_text(lab1, title[SystemSetting.langue][7]);
            voice++;
        }
        if(voice >10){
            TMC2226_MotorRun(1,0,500);
        }
        else if(voice >20){
            TMC2226_MotorStop();
            gt_label_set_text(lab1, title[SystemSetting.langue][9]);
            voice = 0;
        }
        else{
            step = 7;
            gt_label_set_text(lab1, title[SystemSetting.langue][10]);
            voice = 0;
        }
        delay_sec(3);
    }else if(step == 7)
    {
        voice++;
        // PrecisionSeq = 1;
	    gt_label_set_text(lab1, title[SystemSetting.langue][12]);
		// gt_obj_set_visible(clock1,GT_VISIBLE);
        //MotorCALIBRRun(PrecisionSeq);
        if(voice > 5)
        {
            step = 8;
            voice = 0;
        }
        delay_sec(3);

    }else if(step == 8)
    {
        voice++;
	    gt_label_set_text(lab1, title[SystemSetting.langue][13]);
        if(voice < 240)
            TMC2226_MotorRun(1,0,3553);

        else if(voice >= 240 && voice < 360)
            TMC2226_MotorRun(1,0,9000);
        else if(voice >= 360)
        {
            TMC2226_MotorStop();
            step = 9;
            voice = 0;
        }
    }else if(step == 9)
    {
        delay_sec(3);
        gt_label_set_text(lab1, title[SystemSetting.langue][14]);
		gt_obj_set_visible(btn1,GT_INVISIBLE);
	    gt_obj_set_visible(btn2,GT_VISIBLE);
	    gt_obj_set_visible(btn3,GT_VISIBLE);

    }else if(step == 10)
    {
		gt_obj_set_visible(btn1,GT_INVISIBLE);
	    gt_obj_set_visible(btn2,GT_INVISIBLE);
	    gt_obj_set_visible(btn3,GT_INVISIBLE);
        voice++;
        TMC2226_MotorRun(1,0,1000);
        if(voice>60)
            step = 11;

    }else if(step == 11)
    {
        delay_sec(3);
        gt_label_set_text(lab1, title[SystemSetting.langue][15]);
	    gt_btn_set_text(btn1, title[SystemSetting.langue][20]);
		gt_obj_set_visible(btn1,GT_VISIBLE);
	    gt_obj_set_visible(btn2,GT_INVISIBLE);
	    gt_obj_set_visible(btn3,GT_INVISIBLE);
        step = 12;
    }else if(step == 12)
    {
        delay_sec(3);
        gt_label_set_text(lab1, title[SystemSetting.langue][15]);
	    gt_btn_set_text(btn1, title[SystemSetting.langue][20]);
		gt_obj_set_visible(btn1,GT_VISIBLE);
	    gt_obj_set_visible(btn2,GT_INVISIBLE);
	    gt_obj_set_visible(btn3,GT_INVISIBLE);
        step = 13;
    }else if(step == 13)
    {
        delay_sec(3);
        gt_label_set_text(lab1, title[SystemSetting.langue][15]);
	    gt_btn_set_text(btn1, title[SystemSetting.langue][20]);
		gt_obj_set_visible(btn1,GT_VISIBLE);
	    gt_obj_set_visible(btn2,GT_INVISIBLE);
	    gt_obj_set_visible(btn3,GT_INVISIBLE);
        step = 14;
    }else if(step == 14)
    {
        delay_sec(3);
        gt_label_set_text(lab1, title[SystemSetting.langue][15]);
	    gt_btn_set_text(btn1, title[SystemSetting.langue][20]);
		gt_obj_set_visible(btn1,GT_VISIBLE);
	    gt_obj_set_visible(btn2,GT_INVISIBLE);
	    gt_obj_set_visible(btn3,GT_INVISIBLE);
        step = 15;
    }else if(step == 15)
    {
        delay_sec(3);
        gt_label_set_text(lab1, title[SystemSetting.langue][15]);
	    gt_btn_set_text(btn1, title[SystemSetting.langue][20]);
		gt_obj_set_visible(btn1,GT_VISIBLE);
	    gt_obj_set_visible(btn2,GT_INVISIBLE);
	    gt_obj_set_visible(btn3,GT_INVISIBLE);
        step = 16;
    }else if(step == 16)
    {
        delay_sec(3);
        gt_label_set_text(lab1, title[SystemSetting.langue][15]);
	    gt_btn_set_text(btn1, title[SystemSetting.langue][20]);
		gt_obj_set_visible(btn1,GT_VISIBLE);
	    gt_obj_set_visible(btn2,GT_INVISIBLE);
	    gt_obj_set_visible(btn3,GT_INVISIBLE);
        step = 17;
    }else if(step == 17)
    {
        delay_sec(3);
        gt_label_set_text(lab1, title[SystemSetting.langue][15]);
	    gt_btn_set_text(btn1, title[SystemSetting.langue][20]);
		gt_obj_set_visible(btn1,GT_VISIBLE);
	    gt_obj_set_visible(btn2,GT_INVISIBLE);
	    gt_obj_set_visible(btn3,GT_INVISIBLE);
        step = 18;
    }
    else{

    }

}


static void OK(gt_event_st * e) {


	gt_obj_set_visible(rect8,GT_INVISIBLE);
	gt_obj_set_visible(btn6,GT_INVISIBLE);
	gt_obj_set_visible(lab9,GT_INVISIBLE);

}

static void btn1_0_cb(gt_event_st * e) {
    switch (step)
    {
    case 1:

        step = 2;
	    gt_screen_set_bgcolor(AutoCalibration, gt_color_hex(0xff0000));
	    gt_btn_set_text(btn1, title[SystemSetting.langue][22]);
	    gt_label_set_font_color(lab1, gt_color_hex(0xff0000));
	    gt_obj_set_visible(btn1,GT_INVISIBLE);
	    gt_obj_set_visible(img1,GT_INVISIBLE);

        break;
    case 2:
        step = 3;
	    gt_screen_set_bgcolor(AutoCalibration, gt_color_hex(0x00ff00));
	    gt_label_set_font_color(lab1, gt_color_hex(0x00ff00));
	    gt_obj_set_visible(btn1,GT_INVISIBLE);
	    gt_obj_set_visible(img1,GT_INVISIBLE);
        break;
    case 3:
        step = 4;
	    gt_screen_set_bgcolor(AutoCalibration, gt_color_hex(0x0080ff));
	    gt_label_set_font_color(lab1, gt_color_hex(0x0080ff));
	    gt_obj_set_visible(btn1,GT_INVISIBLE);
	    gt_obj_set_visible(img1,GT_INVISIBLE);
        break;
    case 4:
        step = 5;
	    gt_screen_set_bgcolor(AutoCalibration, gt_color_hex(0xffffff));
	    gt_label_set_font_color(lab1, gt_color_hex(0xffffff));
	    gt_obj_set_visible(btn1,GT_INVISIBLE);
	    gt_obj_set_visible(img1,GT_INVISIBLE);
        break;
    case 5:
        step = 6;
	    gt_screen_set_bgcolor(AutoCalibration, gt_color_hex(0x000000));
	    gt_label_set_font_color(lab1, gt_color_hex(0x000000));
	    gt_obj_set_visible(btn1,GT_INVISIBLE);
	    gt_obj_set_visible(img1,GT_INVISIBLE);
        break;
    case 6:
        step = 7;
	    gt_label_set_text(lab1, title[SystemSetting.langue][2]);
	    gt_label_set_font_color(lab1, gt_color_hex(0xffffff));
	    gt_btn_set_text(btn1, title[SystemSetting.langue][1]);
	    gt_obj_set_visible(lab1,GT_VISIBLE);
		gt_obj_set_visible(btn1,GT_INVISIBLE);
		gt_obj_set_visible(clock1,GT_INVISIBLE);
	    gt_obj_set_visible(btn2,GT_VISIBLE);
	    gt_obj_set_visible(btn3,GT_VISIBLE);
	    gt_obj_set_visible(img1,GT_VISIBLE);

        break;
    case 7:

        step = 8;
	    gt_label_set_text(lab1, title[SystemSetting.langue][3]);

        break;
    case 8:

        step = 9;
	    gt_label_set_text(lab1, title[SystemSetting.langue][4]);

        break;
    case 9:

        step = 10;
	    gt_label_set_text(lab1, title[SystemSetting.langue][5]);

        break;
    case 10:

        step = 11;
	    gt_label_set_text(lab1, title[SystemSetting.langue][8]);

        break;
    case 11:
        break;
    case 12:
        break;
    case 13:
        break;
    case 14:
        step = 15;
        break;
    case 15:

        step = 16;
	    gt_label_set_text(lab1, title[SystemSetting.langue][15]);
	    gt_obj_set_size(btn1, 200, 55);
	    gt_btn_set_text(btn1, title[SystemSetting.langue][20]);
		gt_obj_set_visible(btn1,GT_VISIBLE);
	    gt_obj_set_visible(btn2,GT_INVISIBLE);
	    gt_obj_set_visible(btn3,GT_INVISIBLE);

        break;
    case 16:
        break;
    case 17:
		back(NULL);
        // gt_event_send(img1,GT_EVENT_TYPE_INPUT_RELEASED,NULL);

    break;
    default:
        break;
    }

}


gt_obj_st * gt_init_AutoCalibration(void)
{
    step = 1;
	AutoCalibration =  gt_obj_create(NULL);
	my_set_obj_title(AutoCalibration,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(AutoCalibration, gt_color_hex(0x000000));
    gt_obj_add_event_cb(AutoCalibration, OneSecond, MY_ONE_SECONDS_TIME, NULL);
	img1 = NULL;
	lab1 = NULL;
	lab9 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn6 = NULL;
	rect8 = NULL;
	clock1 = NULL;

    /** img1 */
	img1 = gt_img_create(AutoCalibration);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 75, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab1 */
	lab1 = gt_label_create(AutoCalibration);
	gt_obj_set_pos(lab1,0, 50);
	gt_obj_set_size(lab1, 480, 270);
	gt_label_set_font_color(lab1, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab1, 32);
	gt_label_set_font_family_cn(lab1, 12);
	gt_label_set_font_family_en(lab1, 43);
	gt_label_set_font_family_fl(lab1, 54);
	gt_label_set_font_align(lab1, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab1, title[SystemSetting.langue][1]);
	gt_obj_add_event_cb(lab1, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

    /** btn1 */
	btn1 = gt_btn_create(AutoCalibration);
	gt_obj_set_pos(btn1, 140, 255);
	gt_obj_set_size(btn1, 200, 55);
	gt_btn_set_font_color(btn1, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn1, 24);
	gt_btn_set_font_family_cn(btn1, 11);
	gt_btn_set_font_family_en(btn1, 41);
	gt_btn_set_font_family_fl(btn1, 53);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, title[SystemSetting.langue][1]);
	gt_btn_set_color_background(btn1, gt_color_hex(0xc0c0c0));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn1, 4);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

    /** btn2 */
	btn2 = gt_btn_create(AutoCalibration);
	gt_obj_set_pos(btn2, 300, 255);
	gt_obj_set_size(btn2, 110, 50);
	gt_btn_set_font_color(btn2, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn2, 24);
	gt_btn_set_font_family_cn(btn2, 11);
	gt_btn_set_font_family_en(btn2, 41);
	gt_btn_set_font_family_fl(btn2, 53);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, title[SystemSetting.langue][16]);
	gt_btn_set_color_border(btn2, gt_color_hex(0x00ff40));
	gt_btn_set_color_background(btn2, gt_color_hex(0x00ff40));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_border_width(btn2, 4);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	gt_obj_set_visible(btn2,GT_INVISIBLE);

    /** btn3 */
	btn3 = gt_btn_create(AutoCalibration);
	gt_obj_set_pos(btn3, 70, 255);
	gt_obj_set_size(btn3, 110, 50);
	gt_btn_set_font_color(btn3, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn3, 24);
	gt_btn_set_font_family_cn(btn3, 11);
	gt_btn_set_font_family_en(btn3, 41);
	gt_btn_set_font_family_fl(btn3, 53);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, title[SystemSetting.langue][17]);
	gt_btn_set_color_border(btn3, gt_color_hex(0x778899));
	gt_btn_set_color_background(btn3, gt_color_hex(0xc0c0c0));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_border_width(btn3, 4);
	gt_btn_set_radius(btn3, 4);
	gt_obj_add_event_cb(btn3, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	gt_obj_set_visible(btn3,GT_INVISIBLE);

    /** clock1 */
	clock1 = gt_clock_create(AutoCalibration);
	gt_obj_set_pos(clock1, 200, 200);
	gt_obj_set_size(clock1, 180, 40);
	gt_clock_set_font_color(clock1, gt_color_hex(0xffffff));
	gt_clock_set_font_size(clock1, 32);
	gt_clock_set_font_family_en(clock1, 42);
	gt_clock_set_font_align(clock1, GT_ALIGN_LEFT_MID);
	gt_clock_set_alert_time(clock1, 0, 0, 0);
	gt_clock_set_mode(clock1, GT_CLOCK_MODE_COUNTDOWN);
	if(PrecisionSeq == 1)
	{
		gt_clock_set_time(clock1, 00, 06, 00);
	}
	else if(PrecisionSeq == 2)
	{
		gt_clock_set_time(clock1, 00, 02, 00);
	}

	gt_clock_set_format(clock1, "hh:mm:ss");
	gt_clock_start(clock1);
	//添加倒计时结束回调事件及函数
	gt_clock_set_alert_cb(clock1, clock1_0_cb, NULL);
	gt_obj_set_visible(clock1,GT_INVISIBLE);



	/*对话框外框*/
	/** rect8 */
	rect8 = gt_rect_create(UiWeightMode);
	gt_obj_set_pos(rect8, 130, 110);
	gt_obj_set_size(rect8, 220, 130);
	gt_rect_set_radius(rect8, 0);
	gt_rect_set_bg_color(rect8, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect8, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect8, 1);
	gt_rect_set_border(rect8, 0);
	my_rect_set_feedback(rect8,false);
	gt_obj_set_visible(rect8,GT_INVISIBLE);


	/*对话框文本*/
	/** lab9 */
	lab9 = gt_label_create(UiWeightMode);
	gt_obj_set_pos(lab9, 130, 110);
	gt_obj_set_size(lab9, 200, 120);
	gt_label_set_font_color(lab9, gt_color_hex(0x000000));
	gt_label_set_font_size(lab9, 24);
	gt_label_set_font_family_en(lab9, 41);
	gt_label_set_font_family_cn(lab9, 11);
	gt_label_set_font_family_fl(lab9, 53);
	gt_label_set_font_align(lab9, GT_ALIGN_CENTER_MID);
	gt_obj_set_visible(lab9,GT_INVISIBLE);

	/*对话框确认按键*/
	/** btn6 */
	btn6 = gt_btn_create(UiWeightMode);
	gt_obj_set_pos(btn6, 260, 195);
	gt_obj_set_size(btn6, 80, 45);
	gt_btn_set_font_color(btn6, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn6, 24);
	gt_btn_set_font_family_cn(btn6, 11);
	gt_btn_set_font_family_en(btn6, 41);
	gt_btn_set_font_family_fl(btn6, 53);
	gt_btn_set_font_align(btn6, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn6, "OK");
	gt_btn_set_color_background(btn6, gt_color_hex(0x0080ff));
	gt_btn_set_color_pressed(btn6, gt_color_hex(0x00a8ff));
	// gt_btn_set_color_border(btn6, gt_color_hex(0x228B22));
	// gt_btn_set_border_width(btn6, 4);
	gt_btn_set_radius(btn6, 4);
	gt_obj_add_event_cb(btn6, OK, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	gt_obj_set_visible(btn6,GT_INVISIBLE);

	MotorCALIBRRun(PrecisionSeq);

	return AutoCalibration;
}