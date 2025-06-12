#include "ui.h"
#include "infusion.h"


/** ParamSetting2 */
gt_obj_st * ParamSetting2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab6 = NULL;
static gt_obj_st * lab7 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * rect7 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * lab9 = NULL;
static gt_obj_st * rect8 = NULL;
static gt_obj_st * lab11 = NULL;
static gt_obj_st * rect10 = NULL;
static gt_obj_st * lab10 = NULL;
static gt_obj_st * rect11 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn7 = NULL;
static gt_obj_st * btn8 = NULL;

static const char title[5][5][50]={
		"参数设定",
		"KVO流速",
		"气泡大小",
		"累计气泡",
		"主菜单",


		"Infusion Setting",
		"KVO Rate",
		"Bubble Size",
		"Accum Bubbles",
		"Main Menu",


		"Configuración de Infusión",
		"Tasa de KVO",
		"Tamaño de Burbuja",
		"Burbujas Acumulativas",
		"Menú Principal",

		"輸注設定",
		"KVO流速",
		"氣泡大小",
		"累積氣泡",
		"主菜單",

		"Configuração de Infusão",
		"Taxa de KVO",
		"Tamanho da bolha",
		"Acumulo de bolha",
		"Menu principal"


};









static void back(gt_event_st * e) {
	my_set_obj_title(ParamSetting2,title[SystemSetting.langue][4]);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_HOME, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}




static void UpPage(gt_event_st * e) {
	gt_disp_stack_load_scr(GT_SCR_ID_2);
}

static void DownPage(gt_event_st * e) {
	gt_disp_stack_load_scr(GT_SCR_ID_22);
}

/** 进入键盘修改KVO流速并存储 */
static void ChangKVO(gt_event_st * e) {

	keyboardf.data = &ParamSetting.KVOSpeed;
	strcpy(keyboardf.title,title[SystemSetting.langue][1]);
	keyboardf.id=11;
	limit.lowerlimit=0.10;
	limit.toplimit=5.00;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

}

/** 修改气泡大小并存储 */
static void BubbleSize(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_26, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

/** 进入键盘修改累积气泡大小并存储 */
static void AccumBubble(gt_event_st * e) {
	keyboardf.data = &ParamSetting.AccumBubbleSize;
	strcpy(keyboardf.title,title[SystemSetting.langue][3]);
	keyboardf.id=12;
	limit.lowerlimit=0.10;
	limit.toplimit=4.00;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void EventUpdata(gt_event_st * e)
{
	char buffer[50];

	if(atoi(e->param) == 11)  //修改完KVO流速出来的
	{
		snprintf(buffer,sizeof(buffer),"%.1f",ParamSetting.KVOSpeed);
		gt_label_set_text(lab3, buffer);
		not_first_start_write_history_info(EA_Set,Ev_SetKVO,buffer);
	}
	if(atoi(e->param) == 12)  //修改完累积气泡大小出来的
	{
		snprintf(buffer,sizeof(buffer),"%.1f",ParamSetting.AccumBubbleSize);
		gt_label_set_text(lab7, buffer);
		not_first_start_write_history_info(EA_Set,Ev_AccumBubble,buffer);
	}
	WriteParamSettingMessageToFlash();
}


gt_obj_st * gt_init_ParamSetting2(void)
{
	char buffer[50];
	ParamSetting2 =  gt_obj_create(NULL);
	my_set_obj_title(ParamSetting2,title[SystemSetting.langue][0]);
	gt_obj_add_event_cb(ParamSetting2,EventUpdata,MY_EVENT_UPDATA,NULL);
	gt_screen_set_bgcolor(ParamSetting2, gt_color_hex(0x000000));
	lab3 = NULL;
	lab6 = NULL;
	lab7 = NULL;
	img1 = NULL;
	rect3 = NULL;
	rect5 = NULL;
	rect7 = NULL;
	lab8 = NULL;
	lab9 = NULL;
	rect8 = NULL;
	lab11 = NULL;
	rect10 = NULL;
	lab10 = NULL;
	rect11 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn7 = NULL;
	btn8 = NULL;


	/** btn1 */
	btn1 = gt_btn_create(ParamSetting2);
	gt_obj_set_pos(btn1, 10, 61);
	gt_obj_set_size(btn1, 310, 60);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn1, 32);
		gt_btn_set_font_family_cn(btn1, 12);
		gt_btn_set_font_family_en(btn1, 43);
		gt_btn_set_font_family_fl(btn1, 54);
	}
	else
	{
		gt_btn_set_font_size(btn1, 24);
		gt_btn_set_font_family_cn(btn1, 11);
		gt_btn_set_font_family_en(btn1, 41);
		gt_btn_set_font_family_fl(btn1, 53);
	}
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1,title[SystemSetting.langue][1]);
	gt_btn_set_color_background(btn1, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn1, 4);
	gt_btn_set_border_width(btn1,2);
	gt_obj_add_event_cb(btn1, ChangKVO, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** btn2 */
	btn2 = gt_btn_create(ParamSetting2);
	gt_obj_set_pos(btn2, 10, 125);
	gt_obj_set_size(btn2, 310, 60);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn2, 32);
		gt_btn_set_font_family_cn(btn2, 12);
		gt_btn_set_font_family_en(btn2, 43);
		gt_btn_set_font_family_fl(btn2, 54);
	}
	else
	{
		gt_btn_set_font_size(btn2, 24);
		gt_btn_set_font_family_cn(btn2, 11);
		gt_btn_set_font_family_en(btn2, 41);
		gt_btn_set_font_family_fl(btn2, 53);
	}
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2,title[SystemSetting.langue][2]);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn2, 4);
	gt_btn_set_border_width(btn2,2);
	gt_obj_add_event_cb(btn2, BubbleSize, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** btn3 */
	btn3 = gt_btn_create(ParamSetting2);
	gt_obj_set_pos(btn3, 10, 189);
	gt_obj_set_size(btn3, 310, 60);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn3, 32);
		gt_btn_set_font_family_cn(btn3, 12);
		gt_btn_set_font_family_en(btn3, 43);
		gt_btn_set_font_family_fl(btn3, 54);
	}
	else
	{
		gt_btn_set_font_size(btn3, 24);
		gt_btn_set_font_family_cn(btn3, 11);
		gt_btn_set_font_family_en(btn3, 41);
		gt_btn_set_font_family_fl(btn3, 53);
	}
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3,title[SystemSetting.langue][3]);
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn3, 4);
	gt_btn_set_border_width(btn3,2);
	gt_obj_add_event_cb(btn3, AccumBubble, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** rect8 */
	/** KVO流速单位矩形 */
	rect8 = gt_rect_create(ParamSetting2);
	gt_obj_set_pos(rect8, 401, 61);
	gt_obj_set_size(rect8, 69, 60);
	gt_rect_set_radius(rect8, 0);
	gt_rect_set_bg_color(rect8, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect8, gt_color_hex(0xffffff));
	gt_rect_set_border(rect8, 2);
	gt_rect_set_fill(rect8,1);
	gt_obj_add_event_cb(rect8,ChangKVO,GT_EVENT_TYPE_INPUT_RELEASED,NULL);


	/** rect10 */
	/** 累积气泡单位矩形 */
	rect10 = gt_rect_create(ParamSetting2);
	gt_obj_set_pos(rect10, 401, 189);
	gt_obj_set_size(rect10, 69, 60);
	gt_rect_set_radius(rect10, 0);
	gt_rect_set_bg_color(rect10, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect10, gt_color_hex(0xffffff));
	gt_rect_set_border(rect10, 2);
	gt_rect_set_fill(rect10,1);
	gt_obj_add_event_cb(rect10, AccumBubble, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** rect11 */
	/** 气泡大小单位 */
	rect11 = gt_rect_create(ParamSetting2);
	gt_obj_set_pos(rect11, 401, 125);
	gt_obj_set_size(rect11, 69, 60);
	gt_rect_set_radius(rect11, 0);
	gt_rect_set_bg_color(rect11, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect11, gt_color_hex(0xffffff));
	gt_rect_set_border(rect11, 2);
	gt_rect_set_fill(rect11,1);
	gt_obj_add_event_cb(rect11, BubbleSize, GT_EVENT_TYPE_INPUT_RELEASED, NULL);




	/** lab3 */
	/** KVO_Numlab */
	lab3 = gt_label_create(ParamSetting2);
	gt_obj_set_pos(lab3, 321, 61);
	gt_obj_set_size(lab3, 79, 60);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 24);
	gt_label_set_font_family_en(lab3, 41);
	gt_label_set_font_family_cn(lab3, 11);
	gt_label_set_font_family_fl(lab3, 53);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%.1f",ParamSetting.KVOSpeed);
	gt_label_set_text(lab3, buffer);


	/** lab6 */
	/** 气泡大小lab */
	lab6 = gt_label_create(ParamSetting2);
	gt_obj_set_pos(lab6, 321, 125);
	gt_obj_set_size(lab6, 79, 60);
	gt_label_set_font_color(lab6, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab6, 24);
	gt_label_set_font_family_en(lab6, 41);
	gt_label_set_font_family_cn(lab6, 11);
	gt_label_set_font_family_fl(lab6, 53);
	gt_label_set_font_align(lab6, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",ParamSetting.BubbleSize);
	//not_first_start_write_history_info(EA_Set,Ev_SetBubbleSize,buffer);
	gt_label_set_text(lab6, buffer);

	/** lab7 */
	/** 累积气泡lab */
	lab7 = gt_label_create(ParamSetting2);
	gt_obj_set_pos(lab7, 321, 189);
	gt_obj_set_size(lab7, 79, 60);
	gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab7, 24);
	gt_label_set_font_family_en(lab7, 41);
	gt_label_set_font_family_cn(lab7, 11);
	gt_label_set_font_family_fl(lab7, 53);
	gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%.1f",ParamSetting.AccumBubbleSize);
	gt_label_set_text(lab7, buffer);

	/** rect3 */
	/** KVO流速数值设置矩形 */
	rect3 = gt_rect_create(ParamSetting2);
	gt_obj_set_pos(rect3, 321, 61);
	gt_obj_set_size(rect3, 79, 60);
	gt_obj_set_opa(rect3, GT_OPA_20);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0x778899));
	gt_rect_set_fill(rect3, 1);
	gt_obj_add_event_cb(rect3,ChangKVO,GT_EVENT_TYPE_INPUT_RELEASED,NULL);


	/** rect5 */
	/** 气泡大小修改并在气泡大小lab显示事件 */
	rect5 = gt_rect_create(ParamSetting2);
	gt_obj_set_pos(rect5, 321, 125);
	gt_obj_set_size(rect5, 79, 60);
	gt_obj_set_opa(rect5, GT_OPA_20);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect5, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect5, gt_color_hex(0x778899));
	gt_rect_set_fill(rect5, 1);
	gt_obj_add_event_cb(rect5, BubbleSize, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** rect7 */
	/** 累积气泡修改并在累积气泡lab显示事件 */
	rect7 = gt_rect_create(ParamSetting2);
	gt_obj_set_pos(rect7, 321, 189);
	gt_obj_set_size(rect7, 79, 60);
	gt_obj_set_opa(rect7, GT_OPA_20);
	gt_rect_set_radius(rect7, 0);
	gt_rect_set_bg_color(rect7, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect7, gt_color_hex(0x778899));
	gt_rect_set_fill(rect7, 1);
	gt_obj_add_event_cb(rect7, AccumBubble, GT_EVENT_TYPE_INPUT_RELEASED, NULL);




	/** lab9 */
	lab9 = gt_label_create(ParamSetting2);
	gt_obj_set_pos(lab9, 401, 61);
	gt_obj_set_size(lab9, 69, 60);
	gt_label_set_font_color(lab9, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab9, 24);
	gt_label_set_font_family_en(lab9, 41);
	gt_label_set_font_family_cn(lab9, 11);
	gt_label_set_font_family_fl(lab9, 53);
	gt_label_set_font_align(lab9, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab9, "mL/h");

	/** lab11 */
	lab11 = gt_label_create(ParamSetting2);
	gt_obj_set_pos(lab11, 401, 189);
	gt_obj_set_size(lab11, 69, 60);
	gt_label_set_font_color(lab11, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab11, 24);
	gt_label_set_font_family_en(lab11, 41);
	gt_label_set_font_family_cn(lab11, 11);
	gt_label_set_font_family_fl(lab11, 53);
	gt_label_set_font_align(lab11, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab11, "mL");


	/** lab10 */
	lab10 = gt_label_create(ParamSetting2);
	gt_obj_set_pos(lab10, 401, 125);
	gt_obj_set_size(lab10, 69, 60);
	gt_label_set_font_color(lab10, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab10, 24);
	gt_label_set_font_family_en(lab10, 41);
	gt_label_set_font_family_cn(lab10, 11);
	gt_label_set_font_family_fl(lab10, 53);
	gt_label_set_font_align(lab10, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab10, "uL");


	/** img1 */
	img1 = gt_img_create(ParamSetting2);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 75, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn7 */
	btn7 = gt_btn_create(ParamSetting2);
	gt_obj_set_pos(btn7, 140, 255);
	gt_obj_set_size(btn7, 65, 65);
	gt_btn_set_font_color(btn7, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn7, 32);
	gt_btn_set_font_family_cn(btn7, 12);
	gt_btn_set_font_family_en(btn7, 43);
	gt_btn_set_font_family_fl(btn7, 54);
	gt_btn_set_font_align(btn7, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn7, "↑");
	gt_btn_set_color_background(btn7, gt_color_hex(0x000000));
	gt_btn_set_color_pressed(btn7, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn7,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn7, 45);
	gt_btn_set_border_width(btn7,4);
	gt_obj_add_event_cb(btn7, UpPage, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn8 */
	btn8 = gt_btn_create(ParamSetting2);
	gt_obj_set_pos(btn8, 360, 255);
	gt_obj_set_size(btn8, 65, 65);
	gt_btn_set_font_color(btn8, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn8, 32);
	gt_btn_set_font_family_cn(btn8, 12);
	gt_btn_set_font_family_en(btn8, 43);
	gt_btn_set_font_family_fl(btn8, 54);
	gt_btn_set_font_align(btn8, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn8, "↓");
	gt_btn_set_color_background(btn8, gt_color_hex(0x000000));
	gt_btn_set_color_pressed(btn8, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn8,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn8, 45);
	gt_btn_set_border_width(btn8,4);
	gt_obj_add_event_cb(btn8, DownPage, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab8 */
	lab8 = gt_label_create(ParamSetting2);
	gt_obj_set_pos(lab8, 250, 270);
	gt_obj_set_size(lab8, 76, 34);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 24);
	gt_label_set_font_family_en(lab8, 41);
	gt_label_set_font_family_cn(lab8, 11);
	gt_label_set_font_family_fl(lab8, 53);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab8, "2/3");

	return ParamSetting2;
}

