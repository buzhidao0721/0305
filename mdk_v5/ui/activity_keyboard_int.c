#include "ui.h"
#include "infusion.h"

static const char title[5][2][40]={

	"确认",
	"取消",

	"Confirm",
	"Cancel",

	"Confirmar ",
	"Cancelar ",

	"確認",
	"取消",

	"Confirmar",
	"Cancelar"
};

/** Screen_KeyBoard_Int */
gt_obj_st * Screen_KeyBoard_Int = NULL;
static gt_obj_st * lab1 = NULL;
static gt_obj_st * rect1 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * btn7 = NULL;
static gt_obj_st * btn8 = NULL;
static gt_obj_st * btn9 = NULL;
static gt_obj_st * btn10 = NULL;
static gt_obj_st * btn11 = NULL;
static gt_obj_st * btn12 = NULL;
static gt_obj_st * btn13 = NULL;
static gt_obj_st * btn15 = NULL;
static gt_obj_st * img2 = NULL;
static gt_obj_st * rect17 = NULL;
static gt_obj_st * input1 = NULL;
static gt_obj_st * lab15 = NULL;
static _gt_timer_st * timer_main_ThirmSec = NULL;


extern _Bool enterkey;
static int ReturnTime = 0;
extern uint8_t touch_state;


static int JudgmentUPAndLowerLimitInt(int flData,Limit uintlimit)
{

	if(flData>=0)
	{
		if((flData>=uintlimit.Prelowerlimit)&&(flData<=uintlimit.Pretoplimit))
		{
			return 0;
		}
		else
		{
			return 2;

		}
	}
	else
	{
		if(uintlimit.FLiimit==FALSE)
		{
			return 2;
		}
		else
		{
			return 0;
		}

	}
}


/* back */
static void Back(gt_event_st * e) {
	//passmessage->screenaddress;

	enterkey = false;
	ReturnTime = 0;
//	headvisiable(1);
	DEL_TIMER_VAL(timer_main_ThirmSec);

	gt_disp_stack_go_back(1);

}


// confirm
static void Confirm(gt_event_st * e) {
	//storage speed number

	char buffer[50];
	int flag;
	flag = JudgmentUPAndLowerLimitInt(atoi(gt_input_get_value(input1)),limit);
	if(flag==2)
	{
		snprintf(buffer,sizeof(buffer),"超限,%d~%d",limit.Prelowerlimit,limit.Pretoplimit);
		gt_label_set_text(lab1,buffer);
		return;
	}
	else
	{
		// gt_disp_st * disp = gt_disp_get_default();
		// if (NULL == disp) {
		// 	return;
		// }
		*keyboardi.data = atoi(gt_input_get_value(input1));
		snprintf(buffer,sizeof(buffer),"%d",keyboardi.id);
		gt_event_send(gt_scr_stack_get_prev_scr(),MY_EVENT_UPDATA,buffer);
	}
	enterkey = false;
	ReturnTime = 0;
//	headvisiable(1);
	DEL_TIMER_VAL(timer_main_ThirmSec);
	gt_disp_stack_go_back(1);

}


//input
static void InputValue(gt_event_st * e) {
	ReturnTime++;
	gt_input_append_value(input1, e->user_data);
}

//delete one
static void DeleteOne(gt_event_st * e) {
	ReturnTime++;
	gt_input_del_value(input1);
}

//delete all
static void DeleteAll(gt_event_st * e) {
	ReturnTime++;
	gt_input_set_value(input1, "");
}


static void Timer_OneSecond(gt_event_st * e){

	char buffer[30];

	if(!strcmp(keyboardi.title,"AD0")||my_judge_obj_exists(GT_SCR_ID_55))
	//if(atoi(e->param) == 11||my_judge_obj_exists(GT_SCR_ID_55))
	{
		gt_obj_set_visible(lab15,GT_VISIBLE);
		gt_obj_set_visible(rect17,GT_VISIBLE);
		snprintf(buffer,sizeof(buffer),"%d",sensorpack.DownPressure);
		gt_label_set_text(lab15,buffer);
	}
	if(touch_state == GT_INDEV_STATE_RELEASED)
	{
		ReturnTime++;
		if(ReturnTime == 15)
		{
			ReturnTime = 0;
			Back(NULL);
		}
	}
	else
		ReturnTime =0;
}

//create screen
gt_obj_st * gt_init_Screen_KeyBoard_Int()
 {
	char temp[50];
	enterkey = false;

	Screen_KeyBoard_Int = gt_obj_create(NULL);
	gt_screen_set_bgcolor(Screen_KeyBoard_Int, gt_color_hex(0x000000));
	gt_obj_add_event_cb(Screen_KeyBoard_Int, Timer_OneSecond,MY_ONE_SECONDS_TIME, NULL);
	lab1 = NULL;
	rect1 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	btn7 = NULL;
	btn8 = NULL;
	btn9 = NULL;
	btn10 = NULL;
	btn11 = NULL;
	btn12 = NULL;
	btn13 = NULL;
	btn15 = NULL;
	img2 = NULL;
	rect17 = NULL;
	input1 = NULL;
	lab15 = NULL;


//	headvisiable(0);

	/** lab1 */
	lab1 = gt_label_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(lab1, 10, 50);
	gt_obj_set_size(lab1, 310, 45);
	gt_label_set_font_color(lab1, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab1, 24);
	gt_label_set_font_family_cn(lab1, 11);
	gt_label_set_font_family_en(lab1, 41);
	gt_label_set_font_family_fl(lab1, 53);
	gt_label_set_font_align(lab1, GT_ALIGN_LEFT_MID);
	snprintf(temp,sizeof(temp),"%s",keyboardi.title);
	gt_label_set_text(lab1,temp);

	/** headbar */
	rect1 = gt_rect_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(rect1, 0, 50);
	gt_obj_set_size(rect1, 480, 45);
	gt_obj_set_opa(rect1, GT_OPA_20);
	gt_rect_set_radius(rect1, 0);
	gt_rect_set_bg_color(rect1, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect1, gt_color_hex(0x778899));
	gt_rect_set_fill(rect1, 1);


	/** lab15 */
	lab15 = gt_label_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(lab15, 180, 55);
	gt_obj_set_size(lab15, 75, 45);
	gt_label_set_font_color(lab15, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab15, 24);
	gt_label_set_font_family_cn(lab15, 11);
	gt_label_set_font_family_en(lab15, 41);
	gt_label_set_font_family_fl(lab15, 53);
	gt_label_set_font_align(lab15, GT_ALIGN_LEFT_MID);
	snprintf(temp,sizeof(temp),"%d",sensorpack.DownPressure);
	gt_label_set_text(lab15,temp);
	gt_obj_set_visible(lab15,GT_INVISIBLE);

	/** headbar */
	rect17 = gt_rect_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(rect17, 180, 50);
	gt_obj_set_size(rect17, 75, 45);
	gt_obj_set_opa(rect17, GT_OPA_40);
	gt_rect_set_radius(rect17, 0);
	gt_rect_set_bg_color(rect17, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect17, gt_color_hex(0x778899));
	gt_rect_set_fill(rect17, 1);
	gt_rect_set_border(rect17, 0);
	gt_obj_set_visible(rect17,GT_INVISIBLE);

	/** btn1 */
	btn1 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn1, 10, 95);
	gt_obj_set_size(btn1, 85, 73);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn1, 32);
	gt_btn_set_font_family_cn(btn1, 12);
	gt_btn_set_font_family_en(btn1, 43);
	gt_btn_set_font_family_fl(btn1, 54);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, "1");
	gt_btn_set_color_background(btn1, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn1, 2);
	gt_btn_set_radius(btn1, 6);
	gt_obj_add_event_cb(btn1, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	/** btn2 */
	btn2 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn2, 99, 95);
	gt_obj_set_size(btn2, 85, 73);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 32);
	gt_btn_set_font_family_cn(btn2, 12);
	gt_btn_set_font_family_en(btn2, 43);
	gt_btn_set_font_family_fl(btn2, 54);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, "2");
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn2, 2);
	gt_btn_set_radius(btn2, 6);
	gt_obj_add_event_cb(btn2, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "2");

	/** btn3 */
	btn3 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn3, 188, 95);
	gt_obj_set_size(btn3, 84, 73);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn3, 32);
	gt_btn_set_font_family_cn(btn3, 12);
	gt_btn_set_font_family_en(btn3, 43);
	gt_btn_set_font_family_fl(btn3, 54);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, "3");
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn3, 2);
	gt_btn_set_radius(btn3, 6);
	gt_obj_add_event_cb(btn3, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "3");

	/** btn4 */
	btn4 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn4, 10, 171);
	gt_obj_set_size(btn4, 85, 73);
	gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn4, 32);
	gt_btn_set_font_family_cn(btn4, 12);
	gt_btn_set_font_family_en(btn4, 43);
	gt_btn_set_font_family_fl(btn4, 54);
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4, "4");
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn4, 2);
	gt_btn_set_radius(btn4, 6);
	gt_obj_add_event_cb(btn4, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "4");

	/** btn5 */
	btn5 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn5, 99, 171);
	gt_obj_set_size(btn5, 85, 73);
	gt_btn_set_font_color(btn5, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn5, 32);
	gt_btn_set_font_family_cn(btn5, 12);
	gt_btn_set_font_family_en(btn5, 43);
	gt_btn_set_font_family_fl(btn5, 54);
	gt_btn_set_font_align(btn5, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn5, "5");
	gt_btn_set_color_background(btn5, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn5, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn5,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn5, 2);
	gt_btn_set_radius(btn5, 6);
	gt_obj_add_event_cb(btn5, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "5");

	/** btn6 */
	btn6 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn6, 188, 171);
	gt_obj_set_size(btn6, 85, 73);
	gt_btn_set_font_color(btn6, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn6, 32);
	gt_btn_set_font_family_cn(btn6, 12);
	gt_btn_set_font_family_en(btn6, 43);
	gt_btn_set_font_family_fl(btn6, 54);
	gt_btn_set_font_align(btn6, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn6, "6");
	gt_btn_set_color_background(btn6, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn6, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn6,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn6, 2);
	gt_btn_set_radius(btn6, 4);
	gt_obj_add_event_cb(btn6, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "6");

	/** btn7 */
	btn7 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn7, 10, 247);
	gt_obj_set_size(btn7, 85, 73);
	gt_btn_set_font_color(btn7, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn7, 32);
	gt_btn_set_font_family_cn(btn7, 12);
	gt_btn_set_font_family_en(btn7, 43);
	gt_btn_set_font_family_fl(btn7, 54);
	gt_btn_set_font_align(btn7, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn7, "7");
	gt_btn_set_color_background(btn7, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn7, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn7,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn7, 2);
	gt_btn_set_radius(btn7, 4);
	gt_obj_add_event_cb(btn7, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "7");

	/** btn8 */
	btn8 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn8, 99, 247);
	gt_obj_set_size(btn8, 85, 73);
	gt_btn_set_font_color(btn8, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn8, 32);
	gt_btn_set_font_family_cn(btn8, 12);
	gt_btn_set_font_family_en(btn8, 43);
	gt_btn_set_font_family_fl(btn8, 54);
	gt_btn_set_font_align(btn8, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn8, "8");
	gt_btn_set_color_background(btn8, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn8, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn8,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn8, 2);
	gt_btn_set_radius(btn8, 4);
	gt_obj_add_event_cb(btn8, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "8");

	/** btn9 */
	btn9 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn9, 188, 247);
	gt_obj_set_size(btn9, 85, 73);
	gt_btn_set_font_color(btn9, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn9, 32);
	gt_btn_set_font_family_cn(btn9, 12);
	gt_btn_set_font_family_en(btn9, 43);
	gt_btn_set_font_family_fl(btn9, 54);
	gt_btn_set_font_align(btn9, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn9, "9");
	gt_btn_set_color_background(btn9, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn9, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn9,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn9, 2);
	gt_btn_set_radius(btn9, 4);
	gt_obj_add_event_cb(btn9, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "9");

	/** btn10 */
	btn10 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn10, 365, 95);
	gt_obj_set_size(btn10, 100, 111);
	gt_btn_set_font_color(btn10, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn10, 32);
		gt_btn_set_font_family_cn(btn10, 12);
		gt_btn_set_font_family_en(btn10, 43);
		gt_btn_set_font_family_fl(btn10, 54);
	}
	else
	{
		gt_btn_set_font_size(btn10, 24);
		gt_btn_set_font_family_cn(btn10, 11);
		gt_btn_set_font_family_en(btn10, 41);
		gt_btn_set_font_family_fl(btn10, 53);
	}
	gt_btn_set_font_align(btn10, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn10, title[SystemSetting.langue][1]);
	gt_btn_set_color_background(btn10, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn10, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn10,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn10, 2);
	gt_btn_set_radius(btn10, 4);
	gt_obj_add_event_cb(btn10, Back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn11 */
	btn11 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn11, 277, 171);
	gt_obj_set_size(btn11, 85, 73);
	gt_btn_set_font_color(btn11, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn11, 32);
	gt_btn_set_font_family_cn(btn11, 12);
	gt_btn_set_font_family_en(btn11, 43);
	gt_btn_set_font_family_fl(btn11, 54);
	gt_btn_set_font_align(btn11, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn11, ".");
	gt_btn_set_color_background(btn11, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn11, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn11,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn11, 2);
	gt_btn_set_radius(btn11, 4);

	/** btn12 */
	btn12 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn12, 277, 247);
	gt_obj_set_size(btn12, 85, 73);
	gt_btn_set_font_color(btn12, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn12, 32);
	gt_btn_set_font_family_cn(btn12, 12);
	gt_btn_set_font_family_en(btn12, 43);
	gt_btn_set_font_family_fl(btn12, 54);
	gt_btn_set_font_align(btn12, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn12, "0");
	gt_btn_set_color_background(btn12, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn12, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn12,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn12, 2);
	gt_btn_set_radius(btn12, 4);
	gt_obj_add_event_cb(btn12, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "0");

	/** btn13 */
	btn13 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn13, 366, 209);
	gt_obj_set_size(btn13, 100, 111);
	gt_btn_set_font_color(btn13, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn13, 32);
		gt_btn_set_font_family_cn(btn13, 12);
		gt_btn_set_font_family_en(btn13, 43);
		gt_btn_set_font_family_fl(btn13, 54);
	}
	else
	{
		gt_btn_set_font_size(btn13, 24);
		gt_btn_set_font_family_cn(btn13, 11);
		gt_btn_set_font_family_en(btn13, 41);
		gt_btn_set_font_family_fl(btn13, 53);
	}
	gt_btn_set_font_align(btn13, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn13, title[SystemSetting.langue][0]);
	gt_btn_set_color_background(btn13, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn13, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn13,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn13, 2);
	gt_btn_set_radius(btn13, 4);
	gt_obj_add_event_cb(btn13, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn15 */
	btn15 = gt_btn_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(btn15, 276, 95);
	gt_obj_set_size(btn15, 85, 73);
	gt_btn_set_font_color(btn15, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn15, 32);
	gt_btn_set_font_family_cn(btn15, 12);
	gt_btn_set_font_family_en(btn15, 43);
	gt_btn_set_font_family_fl(btn15, 54);
	gt_btn_set_font_align(btn15, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn15, "");
	gt_btn_set_color_background(btn15, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn15, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn15,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn15, 2);
	gt_btn_set_radius(btn15, 4);
	gt_obj_add_event_cb(btn15, DeleteOne, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** delete one */
	img2 = gt_img_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(img2, 292, 107);
	gt_obj_set_size(img2, 55, 35);
	gt_img_set_src(img2, "f:img_num_del_85x83.png");
	gt_obj_add_event_cb(img2, DeleteOne, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** input1 */
	input1 = gt_input_create(Screen_KeyBoard_Int);
	gt_obj_set_pos(input1, 270, 50);
	gt_obj_set_size(input1, 200, 45);
	gt_input_set_font_color(input1, gt_color_hex(0x000000));
	gt_input_set_font_size(input1, 24);
	gt_input_set_font_family_cn(input1, 11);
	gt_input_set_font_family_en(input1, 41);
	gt_input_set_font_family_fl(input1, 53);
	gt_input_set_font_align(input1, GT_ALIGN_LEFT);
	gt_input_set_placeholder(input1,"0");
	gt_input_set_bg_color(input1, gt_color_hex(0xffffff));



	return Screen_KeyBoard_Int;
}

