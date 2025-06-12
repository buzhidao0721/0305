#include "ui.h"
#include "up.h"


extern _Bool enterkey;

static const char title[5][4][50]={
	"系统日期",
	"年",
	"月",
	"日",

	"System Date",
	"Y.",
	"M.",
	"D.",

	"Fecha",
	"Año",
	"Mes",
	"Día",

	"系統日期",
	"年",
	"月",
	"日",

	"Data do sistema",
	"Y.",
	"M.",
	"D."

};




/** TimeTodayKeyBoard */
gt_obj_st * TimeTodayKeyBoard = NULL;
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

	gt_event_send(gt_scr_stack_get_prev_scr(),MY_EVENT_UPDATA,"2");
	sg_flag = true;
	enterkey = false;
    ReturnTime = 0;
//	headvisiable(1);
	gt_disp_stack_go_back(1);

}


//更改 year
static void rect2_0_cb(gt_event_st * e) {

	strcpy(keyboardi.title,"年");
	keyboardi.data = &sg_timetemp.year;
	keyboardi.id=14;
	limit.Pretoplimit = 2055;
	limit.Prelowerlimit = 2010;
	ReturnTime = 0;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}
static void rect5_0_cb(gt_event_st * e) {
	char buff[50];
    if(++sg_timetemp.year > 2055)
    {
        sg_timetemp.year = 2010;
    }
	ReturnTime = 0;
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.year);
	gt_label_set_text(lab11, buff);

}
static void rect6_0_cb(gt_event_st * e) {
	char buff[50];

    if(--sg_timetemp.year < 2010)
    {
        sg_timetemp.year = 2055;
    }
    ReturnTime = 0;
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.year);
	gt_label_set_text(lab11, buff);
}

//更改 mon
static void rect3_0_cb(gt_event_st * e) {
	strcpy(keyboardi.title,"月");
	keyboardi.data = &sg_timetemp.mon;
	keyboardi.id=13;
	limit.Pretoplimit = 12;
	limit.Prelowerlimit = 1;
	ReturnTime = 0;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}
static void rect7_0_cb(gt_event_st * e) {
	char buff[50];
	if(++sg_timetemp.mon > 12)
	{
		sg_timetemp.mon = 1;
	}
    ReturnTime = 0;
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.mon);
	gt_label_set_text(lab12, buff);

}
static void rect8_0_cb(gt_event_st * e) {
	char buff[50];
	if(--sg_timetemp.mon < 1)
	{
		sg_timetemp.mon = 12;
	}
    ReturnTime = 0;
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.mon);
	gt_label_set_text(lab12, buff);
}


//更改 day
static void rect4_0_cb(gt_event_st * e) {
	strcpy(keyboardi.title,"日");
	keyboardi.data = &sg_timetemp.day;
	keyboardi.id=12;
	limit.Pretoplimit = 31;
	limit.Prelowerlimit = 1;
	ReturnTime = 0;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

}
static void rect9_0_cb(gt_event_st * e) {
	char buff[50];
	if(++sg_timetemp.day > 31)
	{
		sg_timetemp.day = 1;
	}
    ReturnTime = 0;
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.day);
	gt_label_set_text(lab13, buff);
}
static void rect10_0_cb(gt_event_st * e) {
	char buff[50];
	if(--sg_timetemp.day < 0)
	{
		sg_timetemp.day = 31;
	}
    ReturnTime = 0;
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.day);
	gt_label_set_text(lab13, buff);

}
static void EventUpdata(gt_event_st * e)
{
	char buff[50];
	if(atoi(e->param) == 12)  //修改完年出来的
	{
		snprintf(buff,sizeof(buff),"%d",sg_timetemp.day);
		gt_label_set_text(lab13, buff);
	}
	if(atoi(e->param) == 13)  //修改完月出来的
	{
		snprintf(buff,sizeof(buff),"%d",sg_timetemp.mon);
		gt_label_set_text(lab12, buff);
	}
	if(atoi(e->param) == 14)  //修改完日出来的
	{
		snprintf(buff,sizeof(buff),"%d",sg_timetemp.year);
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

gt_obj_st * gt_init_TimeToday_KeyBoard(void)
{
	if(sg_flag == true) //是第一次进来
	{
		sg_timetemp = *keyboardt.time;
		sg_flag = false;
	}
	enterkey = false;

	char buff[50];
	TimeTodayKeyBoard = gt_obj_create(NULL);
	gt_screen_set_bgcolor(TimeTodayKeyBoard, gt_color_hex(0x000000));
	gt_obj_add_event_cb(TimeTodayKeyBoard,EventUpdata,MY_EVENT_UPDATA,NULL);
	gt_obj_add_event_cb(TimeTodayKeyBoard, Timer_OneSecond,MY_ONE_SECONDS_TIME, NULL);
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
	img1 = gt_img_create(TimeTodayKeyBoard);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn1 */
	btn1 = gt_btn_create(TimeTodayKeyBoard);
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
	lab2 = gt_label_create(TimeTodayKeyBoard);
	gt_obj_set_pos(lab2, 170, 110);
	gt_obj_set_size(lab2, 60, 100);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 32);
	gt_label_set_font_family_cn(lab2, 12);
	gt_label_set_font_family_en(lab2, 43);
	gt_label_set_font_family_fl(lab2, 54);
	gt_label_set_font_align(lab2, GT_ALIGN_LEFT_MID);
	gt_label_set_text(lab2, title[SystemSetting.langue][1]);


	/** lab3 */
	lab3 = gt_label_create(TimeTodayKeyBoard);
	gt_obj_set_pos(lab3, 290, 110);
	gt_obj_set_size(lab3, 60, 100);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 32);
	gt_label_set_font_family_cn(lab3, 12);
	gt_label_set_font_family_en(lab3, 43);
	gt_label_set_font_family_fl(lab3, 54);
	gt_label_set_font_align(lab3, GT_ALIGN_LEFT_MID);
	gt_label_set_text(lab3, title[SystemSetting.langue][2]);


	/** lab4 */
	lab4 = gt_label_create(TimeTodayKeyBoard);
	gt_obj_set_pos(lab4, 420, 110);
	gt_obj_set_size(lab4, 60, 100);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 32);
	gt_label_set_font_family_cn(lab4, 12);
	gt_label_set_font_family_en(lab4, 43);
	gt_label_set_font_family_fl(lab4, 54);
	gt_label_set_font_align(lab4, GT_ALIGN_LEFT_MID);
	gt_label_set_text(lab4, title[SystemSetting.langue][3]);

	/** lab4 */
	lab11 = gt_label_create(TimeTodayKeyBoard);
	gt_obj_set_pos(lab11, 60, 110);
	gt_obj_set_size(lab11, 110, 100);
	gt_label_set_font_color(lab11, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab11, 32);
	gt_label_set_font_family_cn(lab11, 12);
	gt_label_set_font_family_en(lab11, 43);
	gt_label_set_font_family_fl(lab11, 54);
	gt_label_set_font_align(lab11, GT_ALIGN_CENTER_MID);
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.year);
	gt_label_set_text(lab11, buff);

	/** lab12 */
	lab12 = gt_label_create(TimeTodayKeyBoard);
	gt_obj_set_pos(lab12, 210, 110);
	gt_obj_set_size(lab12, 80, 100);
	gt_label_set_font_color(lab12, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab12, 32);
	gt_label_set_font_family_cn(lab12, 12);
	gt_label_set_font_family_en(lab12, 43);
	gt_label_set_font_family_fl(lab12, 54);
	gt_label_set_font_align(lab12, GT_ALIGN_CENTER_MID);
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.mon);
	gt_label_set_text(lab12, buff);

	/*lab13*/
	lab13 = gt_label_create(TimeTodayKeyBoard);
	gt_obj_set_pos(lab13, 340, 110);
	gt_obj_set_size(lab13, 80, 100);
	gt_label_set_font_color(lab13, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab13, 32);
	gt_label_set_font_family_cn(lab13, 12);
	gt_label_set_font_family_en(lab13, 43);
	gt_label_set_font_family_fl(lab13, 54);
	gt_label_set_font_align(lab13, GT_ALIGN_CENTER_MID);
	snprintf(buff,sizeof(buff),"%d",sg_timetemp.day);
	gt_label_set_text(lab13, buff);

	/** rect2 */
	rect2 = gt_rect_create(TimeTodayKeyBoard);
	gt_obj_set_pos(rect2, 60, 110);
	gt_obj_set_size(rect2, 110, 100);
	gt_obj_set_opa(rect2, GT_OPA_20);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect2, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect2, 1);
	gt_rect_set_border(rect2, 0);
	gt_obj_add_event_cb(rect2, rect2_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect3 */
	rect3 = gt_rect_create(TimeTodayKeyBoard);
	gt_obj_set_pos(rect3, 210, 110);
	gt_obj_set_size(rect3, 80, 100);
	gt_obj_set_opa(rect3, GT_OPA_20);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect3, 1);
	gt_rect_set_border(rect3, 0);
	gt_obj_add_event_cb(rect3, rect3_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect4 */
	rect4 = gt_rect_create(TimeTodayKeyBoard);
	gt_obj_set_pos(rect4, 340, 110);
	gt_obj_set_size(rect4, 80, 100);
	gt_obj_set_opa(rect4, GT_OPA_20);
	gt_rect_set_radius(rect4,0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect4, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect4, 1);
	gt_rect_set_border(rect4, 0);
	gt_obj_add_event_cb(rect4, rect4_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	btn2 = gt_btn_create(TimeTodayKeyBoard);
	gt_obj_set_pos(btn2, 60, 50);
	gt_obj_set_size(btn2, 110, 60);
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
	gt_btn_set_radius(btn2, 4);
	gt_btn_set_border_width(btn2,2);
	gt_obj_add_event_cb(btn2, rect5_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	btn3 = gt_btn_create(TimeTodayKeyBoard);
	gt_obj_set_pos(btn3, 60, 210);
	gt_obj_set_size(btn3, 110, 60);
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
	gt_btn_set_radius(btn3, 4);
	gt_btn_set_border_width(btn3,2);
	gt_obj_add_event_cb(btn3, rect6_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	btn4 = gt_btn_create(TimeTodayKeyBoard);
	gt_obj_set_pos(btn4, 210, 50);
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
	gt_btn_set_radius(btn4, 4);
	gt_btn_set_border_width(btn4,2);
	gt_obj_add_event_cb(btn4, rect7_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	btn5 = gt_btn_create(TimeTodayKeyBoard);
	gt_obj_set_pos(btn5, 210, 210);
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
	gt_btn_set_radius(btn5, 4);
	gt_btn_set_border_width(btn5,2);
	gt_obj_add_event_cb(btn5, rect8_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	btn6 = gt_btn_create(TimeTodayKeyBoard);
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
	gt_btn_set_radius(btn6, 4);
	gt_btn_set_border_width(btn6,2);
	gt_obj_add_event_cb(btn6, rect9_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	btn7 = gt_btn_create(TimeTodayKeyBoard);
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
	gt_btn_set_radius(btn7, 4);
	gt_btn_set_border_width(btn7,2);
	gt_obj_add_event_cb(btn7, rect10_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	return TimeTodayKeyBoard;
}

