#include "ui.h"
#include "infusion.h"

#define PassWord1 8888
#define PassWord2 6686
#define PassWord3 6666

static int num; //record the number that you inputed

extern _Bool enterkey;
static const char title[5][6][40]={
		"请输入密码",
		"密码错误",
		"主菜单",
		"系统维护",
		"确认",
		"取消",

		"Please input password",
		"Password error",
		"Main Menu",
		"Maintenance",
		"Confirm",
		"Cancel",

		"Ingrese la contraseña",
		"Error de Contraseña",
		"Menú Principal",
		"Mantenimiento",
		"Confirmar ",
		"Cancelar ",

		"請輸入密碼",
		"密碼錯誤",
		"主菜單",
		"系統維護",
		"確認",
		"取消",

		"Favor inserir senha",
		"Senha incorreta",
		"Menu principal",
		"Manutenção",
		"Confirmar",
		"Cancelar"

};



/** Screen_KeyBoard_Int */
gt_obj_st * Screen_KeyBoard_PassWord = NULL;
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
static gt_obj_st * lab1 = NULL;
static gt_obj_st * img2 = NULL;
static gt_obj_st * rect1 = NULL;
static gt_obj_st * input1 = NULL;
/* back */
static void Back(gt_event_st * e) {
	//passmessage->screenaddress;
	enterkey = false;
//	headvisiable(1);
//	gt_status_bar_set_hide(false);
	my_set_obj_title(ModeSelect,title[SystemSetting.langue][2]);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_HOME, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


// confirm
static void Confirm(gt_event_st * e) {
	#if 1
	int temp;
	gt_obj_st * target_scr;
	temp = atoi(gt_input_get_value(input1));

	if(num != 4)
	{
		num=0;
		//gt_input_set_value(input1, NULL);
		gt_input_set_value(input1, "");
		gt_label_set_text(lab1, title[SystemSetting.langue][1]);
	}
	else
	{
		if(temp == PassWord1)
		{
			//8888
			enterkey = false;
//			headvisiable(1);
			gt_disp_stack_load_scr_anim(GT_SCR_ID_41, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
		}
		else if(temp == PassWord2)
		{
			//6686
			enterkey = false;
//			headvisiable(1);
			gt_disp_stack_load_scr_anim(GT_SCR_ID_46, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
		}else if(temp == PassWord3)
		{
			//6666
			enterkey = false;
//			headvisiable(1);
			gt_disp_stack_load_scr_anim(GT_SCR_ID_47, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
		}
		else
		{
			num=0;
			gt_input_set_value(input1, "");
			gt_label_set_text(lab1, title[SystemSetting.langue][1]);
		}
	}
	#endif
}


//input
static void InputValue(gt_event_st * e) {
	if(++num > 8)
		return ;

	gt_input_append_value(input1, e->user_data);
}

//delete one
static void DeleteOne(gt_event_st * e) {
	if(--num < 0)
		num=0;
	gt_input_del_value(input1);
}

//delete all
static void DeleteAll(gt_event_st * e) {
	num=0;
	gt_input_set_value(input1, "");
}


//create screen
gt_obj_st * gt_init_screen_keyBoard_PassWord()
 {
	//receive the sent message
	num=0;
	enterkey = false;
//	DEL_TIMER_VAL(timer_main_onemin);
	Screen_KeyBoard_PassWord = gt_obj_create(NULL);
	my_set_obj_title(Screen_KeyBoard_PassWord,title[SystemSetting.langue][3]);
	gt_screen_set_bgcolor(Screen_KeyBoard_PassWord, gt_color_hex(0x000000));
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
	lab1 = NULL;
	img2 = NULL;
	rect1 = NULL;
	input1 = NULL;
//	headvisiable(1);

	/** lab1 */
	lab1 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab1, 10, 50);
	gt_obj_set_size(lab1, 310, 45);
	gt_label_set_font_color(lab1, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab1, 24);
	gt_label_set_font_family_cn(lab1, 11);
	gt_label_set_font_family_en(lab1, 41);
	gt_label_set_font_family_fl(lab1, 53);
	gt_label_set_font_align(lab1, GT_ALIGN_LEFT_MID);
	gt_label_set_text(lab1, title[SystemSetting.langue][0]);


	/** headbar */
	rect1 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect1, 0, 50);
	gt_obj_set_size(rect1, 480, 45);
	gt_obj_set_opa(rect1, GT_OPA_20);
	gt_rect_set_radius(rect1, 0);
	gt_rect_set_bg_color(rect1, gt_color_hex(0xffffff));
	gt_btn_set_color_background(rect1, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect1, gt_color_hex(0x778899));
	gt_rect_set_fill(rect1, 1);
	gt_rect_set_border(rect1, 0);

	#if 1
	/** btn1 */
	btn1 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	btn2 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	btn3 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	btn4 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	btn5 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	btn6 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	btn7 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	btn8 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	btn9 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	btn10 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	gt_btn_set_text(btn10, title[SystemSetting.langue][5]);
	gt_btn_set_color_background(btn10, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn10, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn10,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn10, 2);
	gt_btn_set_radius(btn10, 4);
	gt_obj_add_event_cb(btn10, Back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn11 */
	btn11 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	btn12 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	btn13 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	gt_btn_set_text(btn13, title[SystemSetting.langue][4]);
	gt_btn_set_color_background(btn13, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn13, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn13,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn13, 2);
	gt_btn_set_radius(btn13, 4);
	gt_obj_add_event_cb(btn13, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn15 */
	btn15 = gt_btn_create(Screen_KeyBoard_PassWord);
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
	img2 = gt_img_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(img2, 292, 107);
	gt_obj_set_size(img2, 55, 35);
	gt_img_set_src(img2, "f:img_num_del_85x83.png");
	gt_obj_add_event_cb(img2, DeleteOne, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** input1 */
	input1 = gt_input_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(input1, 270,50);
	gt_obj_set_size(input1, 200, 45);
	gt_input_set_font_color(input1, gt_color_hex(0x000000));
	gt_input_set_font_size(input1, 32);
	gt_input_set_font_family_cn(input1, 12);
	gt_input_set_font_family_en(input1, 43);
	gt_input_set_font_family_fl(input1, 54);
	gt_input_set_font_align(input1, GT_ALIGN_LEFT);
	gt_input_set_placeholder(input1,"0");
	gt_input_set_bg_color(input1, gt_color_hex(0xffffff));

	#else

	/** 2 */
	lab2 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab2, 120, 76);
	gt_obj_set_size(lab2, 65, 33);
	gt_label_set_font_color(lab2, gt_color_hex(0x000000));
	gt_label_set_font_size(lab2, 24);
	gt_label_set_font_family_en(lab2, 33);
	gt_label_set_font_family_cn(lab2, 20);
	gt_label_set_font_family_fl(lab2, 50);
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, "1");

	/** 2 */
	lab3 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab3, 204, 74);
	gt_obj_set_size(lab3, 65, 35);
	gt_label_set_font_color(lab3, gt_color_hex(0x000000));
	gt_label_set_font_size(lab3, 24);
	gt_label_set_font_family_en(lab3, 33);
	gt_label_set_font_family_cn(lab3, 20);
	gt_label_set_font_family_fl(lab3, 50);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab3, "2");

	/** 3 */
	lab4 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab4, 285, 74);
	gt_obj_set_size(lab4, 65, 35);
	gt_label_set_font_color(lab4, gt_color_hex(0x000000));
	gt_label_set_font_size(lab4, 24);
	gt_label_set_font_family_en(lab4, 33);
	gt_label_set_font_family_cn(lab4, 20);
	gt_label_set_font_family_fl(lab4, 50);
	gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab4, "3");

	/** 4 */
	lab5 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab5, 120, 165);
	gt_obj_set_size(lab5, 65, 35);
	gt_label_set_font_color(lab5, gt_color_hex(0x000000));
	gt_label_set_font_size(lab5, 24);
	gt_label_set_font_family_en(lab5, 33);
	gt_label_set_font_family_cn(lab5, 20);
	gt_label_set_font_family_fl(lab5, 50);
	gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab5, "4");


	/** 5 */
	lab6 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab6, 206, 165);
	gt_obj_set_size(lab6, 65, 35);
	gt_label_set_font_color(lab6, gt_color_hex(0x000000));
	gt_label_set_font_size(lab6, 24);
	gt_label_set_font_family_en(lab6, 33);
	gt_label_set_font_family_cn(lab6, 20);
	gt_label_set_font_family_fl(lab6, 50);
	gt_label_set_font_align(lab6, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab6, "5");


	/** 6 */
	lab7 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab7, 285, 165);
	gt_obj_set_size(lab7, 65, 35);
	gt_label_set_font_color(lab7, gt_color_hex(0x000000));
	gt_label_set_font_size(lab7, 24);
	gt_label_set_font_family_en(lab7, 33);
	gt_label_set_font_family_cn(lab7, 20);
	gt_label_set_font_family_fl(lab7, 50);
	gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab7, "6");


	/** 7 */
	lab8 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab8, 120, 255);
	gt_obj_set_size(lab8, 65, 35);
	gt_label_set_font_color(lab8, gt_color_hex(0x000000));
	gt_label_set_font_size(lab8, 24);
	gt_label_set_font_family_en(lab8, 33);
	gt_label_set_font_family_cn(lab8, 20);
	gt_label_set_font_family_fl(lab8, 50);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab8, "7");


	/** 8 */
	lab9 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab9, 205, 255);
	gt_obj_set_size(lab9, 65, 35);
	gt_label_set_font_color(lab9, gt_color_hex(0x000000));
	gt_label_set_font_size(lab9, 24);
	gt_label_set_font_family_en(lab9, 33);
	gt_label_set_font_family_cn(lab9, 20);
	gt_label_set_font_family_fl(lab9, 50);
	gt_label_set_font_align(lab9, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab9, "8");


	/** 9 */
	lab10 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab10, 285, 255);
	gt_obj_set_size(lab10, 65, 35);
	gt_label_set_font_color(lab10, gt_color_hex(0x000000));
	gt_label_set_font_size(lab10, 24);
	gt_label_set_font_family_en(lab10, 33);
	gt_label_set_font_family_cn(lab10, 20);
	gt_label_set_font_family_fl(lab10, 50);
	gt_label_set_font_align(lab10, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab10, "9");


	/** back */
	lab11 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab11, 23, 73);
	gt_obj_set_size(lab11, 80, 35);
	gt_label_set_font_color(lab11, gt_color_hex(0x000000));
	gt_label_set_font_size(lab11, 24);
	gt_label_set_font_family_en(lab11, 33);
	gt_label_set_font_family_cn(lab11, 20);
	gt_label_set_font_family_fl(lab11, 50);
	gt_label_set_font_align(lab11, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab11, "Back");


	/**  */
	lab12 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab12, 22, 164);
	gt_obj_set_size(lab12, 80, 35);
	gt_label_set_font_color(lab12, gt_color_hex(0x000000));
	gt_label_set_font_size(lab12, 24);
	gt_label_set_font_family_en(lab12, 33);
	gt_label_set_font_family_cn(lab12, 20);
	gt_label_set_font_family_fl(lab12, 50);
	gt_label_set_font_align(lab12, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab12, "");


	/** 0 */
	lab13 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab13, 23, 255);
	gt_obj_set_size(lab13, 80, 35);
	gt_label_set_font_color(lab13, gt_color_hex(0x000000));
	gt_label_set_font_size(lab13, 24);
	gt_label_set_font_family_en(lab13, 33);
	gt_label_set_font_family_cn(lab13, 20);
	gt_label_set_font_family_fl(lab13, 50);
	gt_label_set_font_align(lab13, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab13, "0");


	/** delete all */
	img1 = gt_img_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(img1, 382, 160);
	gt_obj_set_size(img1, 50, 44);
	gt_img_set_src(img1, "f:img_40_dismiss__50x44.png");


	/** delete one */
	img2 = gt_img_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(img2, 380, 73);
	gt_obj_set_size(img2, 55, 35);
	gt_img_set_src(img2, "f:img_outline_battery_45_55x35.png");


	/** confirm */
	lab14 = gt_label_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(lab14, 367, 257);
	gt_obj_set_size(lab14, 80, 35);
	gt_label_set_font_color(lab14, gt_color_hex(0x000000));
	gt_label_set_font_size(lab14, 24);
	gt_label_set_font_family_en(lab14, 33);
	gt_label_set_font_family_cn(lab14, 20);
	gt_label_set_font_family_fl(lab14, 50);
	gt_label_set_font_align(lab14, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab14, "OK");


	/** back */
	rect2 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect2, 20, 53);
	gt_obj_set_size(rect2, 85, 75);
	gt_obj_set_opa(rect2, GT_OPA_55);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect2, gt_color_hex(0x778899));
	gt_rect_set_fill(rect2, 1);
	gt_rect_set_border(rect2, 4);
	gt_obj_add_event_cb(rect2, Back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** 1 */
	rect3 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect3, 120, 54);
	gt_obj_set_size(rect3, 65, 75);
	gt_obj_set_opa(rect3, GT_OPA_55);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0x778899));
	gt_rect_set_fill(rect3, 1);
	gt_rect_set_border(rect3, 4);
	gt_obj_add_event_cb(rect3, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "1");


	/** 2 */
	rect4 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect4, 204, 54);
	gt_obj_set_size(rect4, 65, 75);
	gt_obj_set_opa(rect4, GT_OPA_55);
	gt_rect_set_radius(rect4, 0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect4, gt_color_hex(0x778899));
	gt_rect_set_fill(rect4, 1);
	gt_rect_set_border(rect4, 4);
	gt_obj_add_event_cb(rect4, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "2");


	/** 3 */
	rect5 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect5, 285, 53);
	gt_obj_set_size(rect5, 65, 75);
	gt_obj_set_opa(rect5, GT_OPA_56);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect5, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect5, gt_color_hex(0x778899));
	gt_rect_set_fill(rect5, 1);
	gt_rect_set_border(rect5, 4);
	gt_obj_add_event_cb(rect5, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "3");

	/** delete one */
	rect6 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect6, 365, 51);
	gt_obj_set_size(rect6, 85, 75);
	gt_obj_set_opa(rect6, GT_OPA_55);
	gt_rect_set_radius(rect6, 0);
	gt_rect_set_bg_color(rect6, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect6, gt_color_hex(0x778899));
	gt_rect_set_fill(rect6, 1);
	gt_rect_set_border(rect6, 4);
	gt_obj_add_event_cb(rect6, DeleteOne, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** . */
	rect7 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect7, 20, 145);
	gt_obj_set_size(rect7, 85, 75);
	gt_obj_set_opa(rect7, GT_OPA_55);
	gt_rect_set_radius(rect7, 0);
	gt_rect_set_bg_color(rect7, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect7, gt_color_hex(0x778899));
	gt_rect_set_fill(rect7, 1);
	gt_rect_set_border(rect7, 4);


	/** 4 */
	rect8 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect8, 120, 145);
	gt_obj_set_size(rect8, 65, 75);
	gt_obj_set_opa(rect8, GT_OPA_55);
	gt_rect_set_radius(rect8, 0);
	gt_rect_set_bg_color(rect8, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect8, gt_color_hex(0x778899));
	gt_rect_set_fill(rect8, 1);
	gt_rect_set_border(rect8, 4);
	gt_obj_add_event_cb(rect8, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "4");


	/** 5 */
	rect9 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect9, 206, 146);
	gt_obj_set_size(rect9, 65, 75);
	gt_obj_set_opa(rect9, GT_OPA_55);
	gt_rect_set_radius(rect9, 0);
	gt_rect_set_bg_color(rect9, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect9, gt_color_hex(0x778899));
	gt_rect_set_fill(rect9, 1);
	gt_rect_set_border(rect9, 4);
	gt_obj_add_event_cb(rect9, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "5");


	/** 6 */
	rect10 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect10, 285, 144);
	gt_obj_set_size(rect10, 65, 75);
	gt_obj_set_opa(rect10, GT_OPA_55);
	gt_rect_set_radius(rect10, 0);
	gt_rect_set_bg_color(rect10, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect10, gt_color_hex(0x778899));
	gt_rect_set_fill(rect10, 1);
	gt_rect_set_border(rect10, 4);
	gt_obj_add_event_cb(rect10, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "6");


	/** delete all */
	rect11 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect11, 365, 144);
	gt_obj_set_size(rect11, 85, 75);
	gt_obj_set_opa(rect11, GT_OPA_55);
	gt_rect_set_radius(rect11, 0);
	gt_rect_set_bg_color(rect11, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect11, gt_color_hex(0x778899));
	gt_rect_set_fill(rect11, 1);
	gt_rect_set_border(rect11, 4);
	gt_obj_add_event_cb(rect11, DeleteAll, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** 0 */
	rect12 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect12, 20, 233);
	gt_obj_set_size(rect12, 85, 75);
	gt_obj_set_opa(rect12, GT_OPA_55);
	gt_rect_set_radius(rect12, 0);
	gt_rect_set_bg_color(rect12, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect12, gt_color_hex(0x778899));
	gt_rect_set_fill(rect12, 1);
	gt_rect_set_border(rect12, 4);
	gt_obj_add_event_cb(rect12, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "0");


	/** 7 */
	rect13 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect13, 120, 235);
	gt_obj_set_size(rect13, 65, 75);
	gt_obj_set_opa(rect13, GT_OPA_55);
	gt_rect_set_radius(rect13, 0);
	gt_rect_set_bg_color(rect13, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect13, gt_color_hex(0x778899));
	gt_rect_set_fill(rect13, 1);
	gt_rect_set_border(rect13, 4);
	gt_obj_add_event_cb(rect13, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "7");


	/** 8 */
	rect14 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect14, 205, 235);
	gt_obj_set_size(rect14, 65, 75);
	gt_obj_set_opa(rect14, GT_OPA_55);
	gt_rect_set_radius(rect14, 0);
	gt_rect_set_bg_color(rect14, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect14, gt_color_hex(0x778899));
	gt_rect_set_fill(rect14, 1);
	gt_rect_set_border(rect14, 4);
	gt_obj_add_event_cb(rect14, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "8");


	/** 9 */
	rect15 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect15, 285, 235);
	gt_obj_set_size(rect15, 65, 75);
	gt_obj_set_opa(rect15, GT_OPA_55);
	gt_rect_set_radius(rect15, 0);
	gt_rect_set_bg_color(rect15, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect15, gt_color_hex(0x778899));
	gt_rect_set_fill(rect15, 1);
	gt_rect_set_border(rect15, 4);
	gt_obj_add_event_cb(rect15, InputValue, GT_EVENT_TYPE_INPUT_RELEASED, "9");


	/** ok */
	rect16 = gt_rect_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(rect16, 365, 235);
	gt_obj_set_size(rect16, 85, 75);
	gt_obj_set_opa(rect16, GT_OPA_55);
	gt_rect_set_radius(rect16, 0);
	gt_rect_set_bg_color(rect16, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect16, gt_color_hex(0x778899));
	gt_rect_set_fill(rect16, 1);
	gt_rect_set_border(rect16, 4);
	gt_obj_add_event_cb(rect16, Confirm, GT_EVENT_TYPE_INPUT_RELEASED,NULL);


	/** input1 */
	input1 = gt_input_create(Screen_KeyBoard_PassWord);
	gt_obj_set_pos(input1, 298, 2);
	gt_obj_set_size(input1, 181, 39);
	gt_input_set_font_color(input1, gt_color_hex(0x000000));
	gt_input_set_font_size(input1, 24);
	gt_input_set_font_family_en(input1, 33);
	gt_input_set_font_align(input1, GT_ALIGN_LEFT);
	gt_input_set_placeholder(input1,"0");
	gt_input_set_bg_color(input1, gt_color_hex(0xffffff));
	#endif

	return Screen_KeyBoard_PassWord;
}

