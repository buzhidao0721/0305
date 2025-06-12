#include "ui.h"
#include "up.h"


extern _Bool enterkey;

static const char title[5][4][50]={
	"时间",
	"时"
	"分",
	"秒",

	"Time",
	"H.",
	"M.",
	"S.",

	"Tiempo",
	"H.",
	"M.",
	"S.",

	"時間",
	"時",
	"分",
	"秒",

	"Tempo",
	"H.",
	"M.",
	"S."

};




/** TimeKeyBoard */
gt_obj_st * TimeKeyBoard = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * btn7 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab4 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * lab11 = NULL;
static gt_obj_st * lab12 = NULL;
static gt_obj_st * lab13 = NULL;

static TIME sg_timetemp;
static _Bool sg_flag = true;  //判断是否是第一次进这个键盘
static int ReturnTime = 0;


static void back(gt_event_st * e) {
	sg_flag = true;
	enterkey = false;
	ReturnTime = 0;
//	headvisiable(1);
	gt_disp_stack_go_back(1);
}

static void Confirm(gt_event_st * e) {

	*keyboardt.time = sg_timetemp;
	gt_event_send(gt_scr_stack_get_prev_scr(),MY_EVENT_UPDATA,"1");
	sg_flag = true;
	enterkey = false;
	ReturnTime = 0;
//	headvisiable(1);
	gt_disp_stack_go_back(1);

}


//更改 hour
static void rect2_0_cb(gt_event_st * e) {

	strcpy(keyboardi.title,"时");
	keyboardi.data = &sg_timetemp.hour;
	keyboardi.id=14;
	limit.Pretoplimit = 99;
	limit.Prelowerlimit = 0;
	ReturnTime = 0;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void rect5_0_cb(gt_event_st * e) {
	char buff[50];
	if(my_judge_obj_exists(GT_SCR_ID_7)||my_judge_obj_exists(GT_SCR_ID_84))
	{
		if(++sg_timetemp.hour > 99)
		{
			sg_timetemp.hour = 0;
		}
	}
	else
	{
		if(++sg_timetemp.hour > 23)
		{
			sg_timetemp.hour = 0;
		}
	}
	ReturnTime = 0;
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.hour);
	gt_label_set_text(lab11, buff);

}
static void rect6_0_cb(gt_event_st * e) {
	char buff[50];

	if(my_judge_obj_exists(GT_SCR_ID_7)||my_judge_obj_exists(GT_SCR_ID_84))
	{
		if(--sg_timetemp.hour < 0)
		{
			sg_timetemp.hour = 99;
		}
	}
	else
	{
		if(--sg_timetemp.hour < 0)
		{
			sg_timetemp.hour = 23;
		}
	}
	ReturnTime = 0;
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.hour);
	gt_label_set_text(lab11, buff);
}

//更改 min
static void rect3_0_cb(gt_event_st * e) {
	strcpy(keyboardi.title,"分");
	keyboardi.data = &sg_timetemp.min;
	keyboardi.id=13;
	limit.Pretoplimit = 59;
	limit.Prelowerlimit = 0;
	ReturnTime = 0;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}
static void rect7_0_cb(gt_event_st * e) {
	char buff[50];
	if(++sg_timetemp.min > 59)
	{
		sg_timetemp.min = 0;
	}
	ReturnTime = 0;
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.min);
	gt_label_set_text(lab12, buff);

}
static void rect8_0_cb(gt_event_st * e) {
	char buff[50];
	if(--sg_timetemp.min < 0)
	{
		sg_timetemp.min = 59;
	}
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.min);
	gt_label_set_text(lab12, buff);
}


//更改 sec
static void rect4_0_cb(gt_event_st * e) {
	strcpy(keyboardi.title,"秒");
	keyboardi.data = &sg_timetemp.sec;
	keyboardi.id=12;
	limit.Pretoplimit = 59;
	limit.Prelowerlimit = 0;

	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

}
static void rect9_0_cb(gt_event_st * e) {
	char buff[50];
	if(++sg_timetemp.sec > 59)
	{
		sg_timetemp.sec = 0;
	}
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.sec);
	gt_label_set_text(lab13, buff);
}
static void rect10_0_cb(gt_event_st * e) {
	char buff[50];
	if(--sg_timetemp.sec < 0)
	{
		sg_timetemp.sec = 59;
	}
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.sec);
	gt_label_set_text(lab13, buff);

}
static void EventUpdata(gt_event_st * e)
{
	char buff[50];
	if(atoi(e->param) == 12)  //修改完秒出来的
	{
		snprintf(buff,sizeof(buff),"%d",sg_timetemp.sec);
		gt_label_set_text(lab13, buff);
	}
	if(atoi(e->param) == 13)  //修改完分出来的
	{
		snprintf(buff,sizeof(buff),"%d",sg_timetemp.min);
		gt_label_set_text(lab12, buff);
	}
	if(atoi(e->param) == 14)  //修改完时出来的
	{
		snprintf(buff,sizeof(buff),"%d",sg_timetemp.hour);
		gt_label_set_text(lab11, buff);
	}
}

static void Timer_OneSecond(gt_event_st * e){

	ReturnTime++;
	if(ReturnTime == 15)
	{
		ReturnTime = 0;
		back(NULL);
	}
}

gt_obj_st * gt_init_TimeKeyBoard(void)
{
	if(sg_flag == true) //是第一次进来
	{
		sg_timetemp = *keyboardt.time;
		sg_flag = false;
	}
	enterkey = false;

	char buff[50];
	TimeKeyBoard = gt_obj_create(NULL);
	gt_screen_set_bgcolor(TimeKeyBoard, gt_color_hex(0x000000));
	gt_obj_add_event_cb(TimeKeyBoard,EventUpdata,MY_EVENT_UPDATA,NULL);
	gt_obj_add_event_cb(TimeKeyBoard, Timer_OneSecond,MY_ONE_SECONDS_TIME, NULL);
//	headvisiable(0);
	img1 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	btn7 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	lab11 = NULL;
	lab12 = NULL;
	lab13 = NULL;

	/** img1 */
	img1 = gt_img_create(TimeKeyBoard);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn1 */
	btn1 = gt_btn_create(TimeKeyBoard);
	gt_obj_set_pos(btn1, 370, 270);
	gt_obj_set_size(btn1, 110, 50);
	gt_btn_set_font_color(btn1, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn1, 32);
	gt_btn_set_font_family_en(btn1, 43);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, "OK");
	gt_btn_set_color_background(btn1, gt_color_hex(0x00ff40));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn1, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn1, 4);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab2 */
	lab2 = gt_label_create(TimeKeyBoard);
	gt_obj_set_pos(lab2, 140, 110);
	gt_obj_set_size(lab2, 60, 100);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 32);
	gt_label_set_font_family_cn(lab2, 12);
	gt_label_set_font_family_en(lab2, 43);
	gt_label_set_font_family_fl(lab2, 54);
	gt_label_set_font_align(lab2, GT_ALIGN_LEFT_MID);
	gt_label_set_text(lab2, "时");


	/** lab3 */
	lab3 = gt_label_create(TimeKeyBoard);
	gt_obj_set_pos(lab3, 280, 110);
	gt_obj_set_size(lab3, 60, 100);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 32);
	gt_label_set_font_family_cn(lab3, 12);
	gt_label_set_font_family_en(lab3, 43);
	gt_label_set_font_family_fl(lab3, 54);
	gt_label_set_font_align(lab3, GT_ALIGN_LEFT_MID);
	gt_label_set_text(lab3, "分");


	/** lab4 */
	lab4 = gt_label_create(TimeKeyBoard);
	gt_obj_set_pos(lab4, 420, 110);
	gt_obj_set_size(lab4, 60, 100);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 32);
	gt_label_set_font_family_cn(lab4, 12);
	gt_label_set_font_family_en(lab4, 43);
	gt_label_set_font_family_fl(lab4, 54);
	gt_label_set_font_align(lab4, GT_ALIGN_LEFT_MID);
	gt_label_set_text(lab4, "秒");

	/** lab4 */
	lab11 = gt_label_create(TimeKeyBoard);
	gt_obj_set_pos(lab11, 60, 110);
	gt_obj_set_size(lab11, 80, 100);
	gt_label_set_font_color(lab11, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab11, 32);
	gt_label_set_font_family_cn(lab11, 12);
	gt_label_set_font_family_en(lab11, 43);
	gt_label_set_font_family_fl(lab11, 54);
	gt_label_set_font_align(lab11, GT_ALIGN_CENTER_MID);
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.hour);
	gt_label_set_text(lab11, buff);

	/** lab12 */
	lab12 = gt_label_create(TimeKeyBoard);
	gt_obj_set_pos(lab12, 200, 110);
	gt_obj_set_size(lab12, 80, 100);
	gt_label_set_font_color(lab12, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab12, 32);
	gt_label_set_font_family_cn(lab12, 12);
	gt_label_set_font_family_en(lab12, 43);
	gt_label_set_font_family_fl(lab12, 54);
	gt_label_set_font_align(lab12, GT_ALIGN_CENTER_MID);
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.min);
	gt_label_set_text(lab12, buff);

	/*lab13*/
	lab13 = gt_label_create(TimeKeyBoard);
	gt_obj_set_pos(lab13, 340, 110);
	gt_obj_set_size(lab13, 80, 100);
	gt_label_set_font_color(lab13, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab13, 32);
	gt_label_set_font_family_cn(lab13, 12);
	gt_label_set_font_family_en(lab13, 43);
	gt_label_set_font_family_fl(lab13, 54);
	gt_label_set_font_align(lab13, GT_ALIGN_CENTER_MID);
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.sec);
	gt_label_set_text(lab13, buff);


	/** rect2 */
	rect2 = gt_rect_create(TimeKeyBoard);
	gt_obj_set_pos(rect2, 60, 110);
	gt_obj_set_size(rect2, 80, 100);
	gt_obj_set_opa(rect2, GT_OPA_20);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect2, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect2, 1);
	gt_rect_set_border(rect2, 0);
	gt_obj_add_event_cb(rect2, rect2_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect3 */
	rect3 = gt_rect_create(TimeKeyBoard);
	gt_obj_set_pos(rect3, 200, 110);
	gt_obj_set_size(rect3, 80, 100);
	gt_obj_set_opa(rect3, GT_OPA_20);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect3, 1);
	gt_rect_set_border(rect3, 0);
	gt_obj_add_event_cb(rect3, rect3_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect4 */
	rect4 = gt_rect_create(TimeKeyBoard);
	gt_obj_set_pos(rect4, 340, 110);
	gt_obj_set_size(rect4, 80, 100);
	gt_obj_set_opa(rect4, GT_OPA_20);
	gt_rect_set_radius(rect4,0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect4, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect4, 1);
	gt_rect_set_border(rect4, 0);
	gt_obj_add_event_cb(rect4, rect4_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	btn2 = gt_btn_create(TimeKeyBoard);
	gt_obj_set_pos(btn2, 60, 50);
	gt_obj_set_size(btn2, 80, 60);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 32);
	gt_btn_set_font_family_cn(btn2, 12);
	gt_btn_set_font_family_en(btn2, 43);
	gt_btn_set_font_family_fl(btn2, 54);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, "+");
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn2, 2);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, rect5_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	btn3 = gt_btn_create(TimeKeyBoard);
	gt_obj_set_pos(btn3, 60, 210);
	gt_obj_set_size(btn3, 80, 60);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn3, 32);
	gt_btn_set_font_family_cn(btn3, 12);
	gt_btn_set_font_family_en(btn3, 43);
	gt_btn_set_font_family_fl(btn3, 54);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, "-");
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn3, 2);
	gt_btn_set_radius(btn3, 4);
	gt_obj_add_event_cb(btn3, rect6_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	btn4 = gt_btn_create(TimeKeyBoard);
	gt_obj_set_pos(btn4, 200, 50);
	gt_obj_set_size(btn4, 80, 60);
	gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn4, 32);
	gt_btn_set_font_family_cn(btn4, 12);
	gt_btn_set_font_family_en(btn4, 43);
	gt_btn_set_font_family_fl(btn4, 54);
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4, "+");
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn4, 2);
	gt_btn_set_radius(btn4, 4);
	gt_obj_add_event_cb(btn4, rect7_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	btn5 = gt_btn_create(TimeKeyBoard);
	gt_obj_set_pos(btn5, 200, 210);
	gt_obj_set_size(btn5, 80, 60);
	gt_btn_set_font_color(btn5, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn5, 32);
	gt_btn_set_font_family_cn(btn5, 12);
	gt_btn_set_font_family_en(btn5, 43);
	gt_btn_set_font_family_fl(btn5, 54);
	gt_btn_set_font_align(btn5, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn5, "-");
	gt_btn_set_color_background(btn5, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn5, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn5,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn5, 2);
	gt_btn_set_radius(btn5, 4);
	gt_obj_add_event_cb(btn5, rect8_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	btn6 = gt_btn_create(TimeKeyBoard);
	gt_obj_set_pos(btn6, 340, 50);
	gt_obj_set_size(btn6, 80, 60);
	gt_btn_set_font_color(btn6, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn6, 32);
	gt_btn_set_font_family_cn(btn6, 12);
	gt_btn_set_font_family_en(btn6, 43);
	gt_btn_set_font_family_fl(btn6, 54);
	gt_btn_set_font_align(btn6, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn6, "+");
	gt_btn_set_color_background(btn6, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn6, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn6,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn6, 2);
	gt_btn_set_radius(btn6, 4);
	gt_obj_add_event_cb(btn6, rect9_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	btn7 = gt_btn_create(TimeKeyBoard);
	gt_obj_set_pos(btn7, 340, 210);
	gt_obj_set_size(btn7, 80, 60);
	gt_btn_set_font_color(btn7, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn7, 32);
	gt_btn_set_font_family_cn(btn7, 12);
	gt_btn_set_font_family_en(btn7, 43);
	gt_btn_set_font_family_fl(btn7, 54);
	gt_btn_set_font_align(btn7, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn7, "-");
	gt_btn_set_color_background(btn7, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn7, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn7,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn7, 2);
	gt_btn_set_radius(btn7, 4);
	gt_obj_add_event_cb(btn7, rect10_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");


	return TimeKeyBoard;
}

