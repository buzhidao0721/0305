#include "ui.h"


/** UltrasonicTesting */
gt_obj_st * UltrasonicTesting = NULL;
static gt_obj_st * rect1 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * rect6 = NULL;
static gt_obj_st * lab1 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab4 = NULL;
static gt_obj_st * lab5 = NULL;
static gt_obj_st * lab6 = NULL;
static gt_obj_st * lab7 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static char buffer[50];

// uint32_t RxUltraSonicNum;

uint32_t UltraSonic_num = 2;

static const char title[5][5][65]={
	"超声测试",
	"频率",
    "占空比",
	"运行",
	"停止",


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



static void back(gt_event_st * e) {

	TMC2226_MotorStop();
	gt_disp_stack_go_back(1);
}

static void Run(gt_event_st * e) {

	TMC2226_MotorRun(1,0,5000);
}

static void Stop(gt_event_st * e) {

	TMC2226_MotorStop();
}


static void one_sec_timer(gt_event_st * e)
{
    snprintf(buffer,sizeof(buffer),"%d",sensorpack.DownPressure);
	gt_label_set_text(lab7, buffer);
    if(sensorpack.DownPressure >= (SystemMaintain.AD0_Notube+100) && sensorpack.DownPressure <= (SystemMaintain.AD0_Notube+600))
        UltraSonic_num = 3;
    // else if(sensorpack.DownPressure >= (SystemMaintain.AD0_Notube+100) && sensorpack.DownPressure <= (SystemMaintain.AD0_Notube+600))
    //     UltraSonic_num = 2;
    else
        UltraSonic_num = 2;
	if(UltraSonic_num == 0)
	{
		tmr_base_init(TMR1,29,2); //pr div tmr_clk=240Mhz
        tmr_channel_value_set(TMR1, TMR_SELECT_CHANNEL_1, 15);
        //	tmr_channel_value_set(TMR1, TMR_SELECT_CHANNEL_1, 12);   //c1dt  c1dtΪռ�ձ�		//50%
        //	tmr_channel_value_set(TMR1, TMR_SELECT_CHANNEL_1, 10);   //c1dt  c1dtΪռ�ձ�		//70%
		gt_label_set_text(lab4, "1.8");
		gt_label_set_text(lab5, "50%%");
        snprintf(buffer,sizeof(buffer),"%d",airbubble.sonic_rx_num);
		gt_label_set_text(lab6, buffer);
	}
	else if(UltraSonic_num == 1)
	{
		tmr_base_init(TMR1,27,2); //pr div tmr_clk=240Mhz
        tmr_channel_value_set(TMR1, TMR_SELECT_CHANNEL_1, 15);
		gt_label_set_text(lab4, "1.9");
		gt_label_set_text(lab5, "30%%");
        snprintf(buffer,sizeof(buffer),"%d",airbubble.sonic_rx_num);
		gt_label_set_text(lab6, buffer);
	}
	else if(UltraSonic_num == 2)
	{
		tmr_base_init(TMR1,25,2); //pr div tmr_clk=240Mhz
        tmr_channel_value_set(TMR1, TMR_SELECT_CHANNEL_1, 15);
		gt_label_set_text(lab4, "2.0");
		gt_label_set_text(lab5, "30%%");
        snprintf(buffer,sizeof(buffer),"%d",airbubble.sonic_rx_num);
		gt_label_set_text(lab6, buffer);
	}
	else if(UltraSonic_num == 3)
	{
		tmr_base_init(TMR1,24,2); //pr div tmr_clk=240Mhz
        tmr_channel_value_set(TMR1, TMR_SELECT_CHANNEL_1, 12);
		gt_label_set_text(lab4, "2.1");
		gt_label_set_text(lab5, "50%%");
        snprintf(buffer,sizeof(buffer),"%d",airbubble.sonic_rx_num);
		gt_label_set_text(lab6, buffer);
	}
	else if(UltraSonic_num == 4)
	{
		tmr_base_init(TMR1,23,2); //pr div tmr_clk=240Mhz
        tmr_channel_value_set(TMR1, TMR_SELECT_CHANNEL_1, 15);
		gt_label_set_text(lab4, "2.2");
		gt_label_set_text(lab5, "50%%");
        snprintf(buffer,sizeof(buffer),"%d",airbubble.sonic_rx_num);
		gt_label_set_text(lab6, buffer);
	}
	else
	{
		UltraSonic_num = 0;
	}

}

gt_obj_st * gt_init_UltrasonicTesting(void)
{

    char buffer[50];

	UltrasonicTesting =  gt_obj_create(NULL);
	gt_obj_add_event_cb(UltrasonicTesting,one_sec_timer,MY_ONE_SECONDS_TIME,NULL);
	my_set_obj_title(UltrasonicTesting,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(UltrasonicTesting, gt_color_hex(0x000000));
	rect1 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	rect5 = NULL;
	rect6 = NULL;
	lab1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	lab5 = NULL;
	lab6 = NULL;
	lab7 = NULL;
	img1 = NULL;
	btn1 = NULL;
	btn2 = NULL;

	/** rect1 */
	rect1 = gt_rect_create(UltrasonicTesting);
	gt_obj_set_pos(rect1, 10, 61);
	gt_obj_set_size(rect1, 340, 60);
	gt_obj_set_opa(rect1, GT_OPA_20);
	gt_rect_set_radius(rect1, 0);
	gt_rect_set_bg_color(rect1, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect1, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect1, 1);
	gt_rect_set_border(rect1, 0);

    /** lab1 */
	lab1 = gt_label_create(UltrasonicTesting);
	gt_obj_set_pos(lab1, 10, 61);
	gt_obj_set_size(lab1, 340, 60);
	gt_label_set_font_color(lab1, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab1, 32);
	gt_label_set_font_family_cn(lab1, 12);
	gt_label_set_font_family_en(lab1, 43);
	gt_label_set_font_family_fl(lab1, 54);
	gt_label_set_font_align(lab1, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab1, title[SystemSetting.langue][1]);

    /** lab4 */
	lab4 = gt_label_create(UltrasonicTesting);
	gt_obj_set_pos(lab4, 351, 61);
	gt_obj_set_size(lab4, 119, 60);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 32);
	gt_label_set_font_family_cn(lab4, 12);
	gt_label_set_font_family_en(lab4, 43);
	gt_label_set_font_family_fl(lab4, 54);
	gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab4, "2.0");

    /** rect2 */
	rect2 = gt_rect_create(UltrasonicTesting);
	gt_obj_set_pos(rect2, 351, 61);
	gt_obj_set_size(rect2, 119, 60);
	gt_obj_set_opa(rect2, GT_OPA_20);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect2, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect2, 1);
	gt_rect_set_border(rect2, 0);

	/** lab2 */
	lab2 = gt_label_create(UltrasonicTesting);
	gt_obj_set_pos(lab2, 10, 125);
	gt_obj_set_size(lab2, 340, 60);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 32);
	gt_label_set_font_family_cn(lab2, 12);
	gt_label_set_font_family_en(lab2, 43);
	gt_label_set_font_family_fl(lab2, 54);
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, title[SystemSetting.langue][2]);

    /** rect3 */
	rect3 = gt_rect_create(UltrasonicTesting);
	gt_obj_set_pos(rect3, 10, 125);
	gt_obj_set_size(rect3, 340, 60);
	gt_obj_set_opa(rect3, GT_OPA_20);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect3, 1);
	gt_rect_set_border(rect3, 0);

    /** lab5 */
	lab5 = gt_label_create(UltrasonicTesting);
	gt_obj_set_pos(lab5, 351, 125);
	gt_obj_set_size(lab5, 119, 60);
	gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab5, 32);
	gt_label_set_font_family_cn(lab5, 12);
	gt_label_set_font_family_en(lab5, 43);
	gt_label_set_font_family_fl(lab5, 54);
	gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab5, "30%%");

    /** rect4 */
	rect4 = gt_rect_create(UltrasonicTesting);
	gt_obj_set_pos(rect4, 351, 125);
	gt_obj_set_size(rect4, 119, 60);
	gt_obj_set_opa(rect4, GT_OPA_20);
	gt_rect_set_radius(rect4, 0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect4, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect4, 1);
	gt_rect_set_border(rect4, 0);

    /** lab3 */
	lab3 = gt_label_create(UltrasonicTesting);
	gt_obj_set_pos(lab3, 10, 189);
	gt_obj_set_size(lab3, 340, 60);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 32);
	gt_label_set_font_family_cn(lab3, 12);
	gt_label_set_font_family_en(lab3, 43);
	gt_label_set_font_family_fl(lab3, 54);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab3, "RX");

    /** rect5 */
	rect5 = gt_rect_create(UltrasonicTesting);
	gt_obj_set_pos(rect5, 10, 189);
	gt_obj_set_size(rect5, 340, 60);
	gt_obj_set_opa(rect5, GT_OPA_20);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect5, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect5, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect5, 1);
	gt_rect_set_border(rect5, 0);

    /** lab6 */
	lab6 = gt_label_create(UltrasonicTesting);
	gt_obj_set_pos(lab6, 351, 189);
	gt_obj_set_size(lab6, 119, 60);
	gt_label_set_font_color(lab6, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab6, 32);
	gt_label_set_font_family_cn(lab6, 12);
	gt_label_set_font_family_en(lab6, 43);
	gt_label_set_font_family_fl(lab6, 54);
	gt_label_set_font_align(lab6, GT_ALIGN_CENTER_MID);
    snprintf(buffer,sizeof(buffer),"%d",airbubble.sonic_rx_num);
	gt_label_set_text(lab6, buffer);

    /** lab7 */
	lab7 = gt_label_create(UltrasonicTesting);
	gt_obj_set_pos(lab7, 351, 260);
	gt_obj_set_size(lab7, 119, 60);
	gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab7, 32);
	gt_label_set_font_family_cn(lab7, 12);
	gt_label_set_font_family_en(lab7, 43);
	gt_label_set_font_family_fl(lab7, 54);
	gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
    snprintf(buffer,sizeof(buffer),"%d",sensorpack.DownPressure);
	gt_label_set_text(lab7, buffer);

    /** rect6 */
	rect6 = gt_rect_create(UltrasonicTesting);
	gt_obj_set_pos(rect6, 351, 189);
	gt_obj_set_size(rect6, 119, 60);
	gt_obj_set_opa(rect6, GT_OPA_20);
	gt_rect_set_radius(rect6, 0);
	gt_rect_set_bg_color(rect6, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect6, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect6, 1);
	gt_rect_set_border(rect6, 0);

	/** btn1 */
	btn1 = gt_btn_create(UltrasonicTesting);
	gt_obj_set_pos(btn1, 70, 260);
	gt_obj_set_size(btn1, 120, 50);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn1, 24);
	gt_btn_set_font_family_cn(btn1, 11);
	gt_btn_set_font_family_en(btn1, 41);
	gt_btn_set_font_family_fl(btn1, 53);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, title[SystemSetting.langue][3]);
	gt_btn_set_color_background(btn1, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn1, 2);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, Run, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn2 */
	btn2 = gt_btn_create(UltrasonicTesting);
	gt_obj_set_pos(btn2, 200, 260);
	gt_obj_set_size(btn2, 120, 50);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 24);
	gt_btn_set_font_family_cn(btn2, 11);
	gt_btn_set_font_family_en(btn2, 41);
	gt_btn_set_font_family_fl(btn2, 53);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, title[SystemSetting.langue][4]);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn2, 2);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, Stop, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

    /** img1 */
	img1 = gt_img_create(UltrasonicTesting);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	return UltrasonicTesting;
}

