#include "ui.h"

//注:   注意是否需要传参数来确认是哪个界面过来的(8888 or 6686)





/** PressureCalibrate2 */
gt_obj_st * PressureCalibrate2 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * lab9 = NULL;
static gt_obj_st * lab10 = NULL;
static gt_obj_st * lab11 = NULL;
static gt_obj_st * lab12 = NULL;
static gt_obj_st * lab13 = NULL;
static gt_obj_st * lab14 = NULL;
static gt_obj_st * lab15 = NULL;
static gt_obj_st * rect9 = NULL;
static gt_obj_st * rect10 = NULL;
static gt_obj_st * rect11 = NULL;
static gt_obj_st * rect12 = NULL;
static gt_obj_st * rect13 = NULL;
static gt_obj_st * rect14 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * lab4 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * lab5 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * lab6 = NULL;
static gt_obj_st * rect6 = NULL;
static gt_obj_st * rect15 = NULL;
static gt_obj_st * lab7 = NULL;
static gt_obj_st * rect7 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * rect8 = NULL;
static gt_obj_st * lab20 = NULL;
static _gt_timer_st * timer_main_ThirmSec = NULL;

extern int BrandSerialNumber;

static const char title[5][5][50]={
	"压力校准",
	"返回",
	"确认",
	"运行",
	"暂停",

	"Pressure Calibration",
	"Return",
	"Confirm",
	"Start",
	"Pause",

	"Calibración de Presión",
	"Retorno",
	"Confirmar",
	"Inicio",
	"Pausa",

	"壓力校準",
	"返回",
	"確認",
	"運行",
	"暫停",

	"Pressão de calibração",
	"Retornar",
	"Confirmar",
	"Inicio",
	"Pausar"
		
};



static void Timer_ThirmSec(gt_event_st * e){
	//300ms的定时器
	char buffer[50];
	snprintf(buffer,sizeof(buffer),"%d",sensorpack.DownPressure);
	gt_label_set_text(lab20,buffer);

	if(gpio_input_data_bit_read(GPIOB, GPIO_PINS_11) == RESET)
	{
		TMC2226_MotorRun(0,0,500);
	}
	if(gpio_input_data_bit_read(GPIOB, GPIO_PINS_10) == RESET)
	{
		TMC2226_MotorStop();
	}
}


static void back(gt_event_st * e) {

	TMC2226_MotorStop();
	DEL_TIMER_VAL(timer_main_ThirmSec);
	if(my_judge_obj_exists(GT_SCR_ID_54))
	{
		gt_disp_stack_go_back(3);
	}
	else
	{
		gt_disp_stack_go_back(2);
	}

}

static void Confirm(gt_event_st * e) {
	
	//还要判断这几个值是否都在合理的范围内
	InfusionNode_t* tempnode = fineInfusionNodeByPosit(BrandSerialNumber);
	//取出内容
	tempnode->message.AD0 = infusion_data.Pressure_AD0;
	tempnode->message.AD120 = infusion_data.Pressure_AD120;
	tempnode->message.AD40 = infusion_data.Pressure_AD40;
	tempnode->message.AD70 = infusion_data.Pressure_AD70;
	tempnode->message.P120 = infusion_data.Pressure_value120;
	tempnode->message.P40 = infusion_data.Pressure_value40;
	tempnode->message.P70 = infusion_data.Pressure_value70;


	writeInfusionTubeListToFlash();
	//修改的数据写入flash
	TMC2226_MotorStop();
	
	DEL_TIMER_VAL(timer_main_ThirmSec);
	
	if(my_judge_obj_exists(GT_SCR_ID_54))
	{
		gt_disp_stack_go_back(3);
	}
	else
	{
		gt_disp_stack_go_back(2);
	}
}

static void Run(gt_event_st * e) {
	//电机转动
	TMC2226_MotorRun(1,0,500);
}

static void Pause(gt_event_st * e) {
	//电机停
	TMC2226_MotorStop();
}


static void ad0(gt_event_st * e) {
	strcpy(keyboardi.title,"AD0");
	keyboardi.data = &infusion_data.Pressure_AD0;
	limit.Pretoplimit=20000;
	limit.Prelowerlimit=16000;
	keyboardi.id=6;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void ad40(gt_event_st * e) {
	strcpy(keyboardi.title,"AD40");
	keyboardi.data = &infusion_data.Pressure_AD40;
	limit.Pretoplimit=21000;
	limit.Prelowerlimit=16000;
	keyboardi.id=7;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void P40(gt_event_st * e) {

	strcpy(keyboardf.title,"P40");
	keyboardf.data = &infusion_data.Pressure_value40;
	limit.lowerlimit=30.00;
	limit.toplimit=50.00;
	keyboardf.id=13;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void ad70(gt_event_st * e) {
	strcpy(keyboardi.title,"AD70");
	keyboardi.data = &infusion_data.Pressure_AD70;
	limit.Pretoplimit=22000;
	limit.Prelowerlimit=16000;
	keyboardi.id=8;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void P70(gt_event_st * e) {
	strcpy(keyboardf.title,"P70");
	keyboardf.data = &infusion_data.Pressure_value70;
	limit.lowerlimit=60.00;
	limit.toplimit=80.00;
	keyboardf.id=14;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}


static void AD120(gt_event_st * e) {
	strcpy(keyboardi.title,"AD120");
	keyboardi.data = &infusion_data.Pressure_AD120;
	limit.Pretoplimit=23000;
	limit.Prelowerlimit=16000;
	keyboardi.id=9;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void P120(gt_event_st * e) {
	strcpy(keyboardf.title,"P120");
	keyboardf.data = &infusion_data.Pressure_value120;
	limit.lowerlimit=110.00;
	limit.toplimit=130.00;
	keyboardf.id=15;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void EventUpdata(gt_event_st * e)
{
	char buffer[50];
	if(atoi(e->param) == 13)  //修改完P40出来的
	{
		snprintf(buffer,sizeof(buffer),"%.1f",infusion_data.Pressure_value40);
		gt_label_set_text(lab11, buffer);
	}
	if(atoi(e->param) == 14)  //修改完P70出来的
	{
		snprintf(buffer,sizeof(buffer),"%.1f",infusion_data.Pressure_value70);
		gt_label_set_text(lab13, buffer);
	}
	if(atoi(e->param) == 15)  //修改完P120出来的
	{
		snprintf(buffer,sizeof(buffer),"%.1f",infusion_data.Pressure_value120);
		gt_label_set_text(lab15, buffer);
	}
	if(atoi(e->param) == 6)  //修改完AD0出来的
	{
		snprintf(buffer,sizeof(buffer),"%d",infusion_data.Pressure_AD0);
		gt_label_set_text(lab9, buffer);
	}
	if(atoi(e->param) == 7)  //修改完AD40出来的
	{
		snprintf(buffer,sizeof(buffer),"%d",infusion_data.Pressure_AD40);
		gt_label_set_text(lab10, buffer);
	}
	if(atoi(e->param) == 8)  //修改完AD70出来的
	{
		snprintf(buffer,sizeof(buffer),"%d",infusion_data.Pressure_AD70);
		gt_label_set_text(lab12, buffer);
	}
	if(atoi(e->param) == 9)  //修改完AD120出来的
	{
		snprintf(buffer,sizeof(buffer),"%d",infusion_data.Pressure_AD120);
		gt_label_set_text(lab14, buffer);
	}
}


gt_obj_st * gt_init_PressureCalibrate2(void)
{
	char buffer[50];
	
	PressureCalibrate2 =  gt_obj_create(NULL);
	my_set_obj_title(PressureCalibrate2,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(PressureCalibrate2, gt_color_hex(0x000000));
	gt_obj_add_event_cb(PressureCalibrate2,EventUpdata,MY_EVENT_UPDATA,NULL);
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	lab9 = NULL;
	lab10 = NULL;
	lab11 = NULL;
	lab12 = NULL;
	lab13 = NULL;
	lab14 = NULL;
	lab15 = NULL;
	rect9 = NULL;
	rect10 = NULL;
	rect11 = NULL;
	rect12 = NULL;
	rect13 = NULL;
	rect14 = NULL;
	lab2 = NULL;
	rect2 = NULL;
	lab3 = NULL;
	rect3 = NULL;
	lab4 = NULL;
	rect4 = NULL;
	lab5 = NULL;
	rect5 = NULL;
	lab6 = NULL;
	rect6 = NULL;
	rect15 = NULL;
	lab7 = NULL;
	rect7 = NULL;
	lab8 = NULL;
	rect8 = NULL;
	lab20 = NULL;

	btn1 = gt_btn_create(PressureCalibrate2);
	gt_obj_set_pos(btn1, 10, 270);
	gt_obj_set_size(btn1,110, 50);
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
	gt_obj_add_event_cb(btn1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	btn2 = gt_btn_create(PressureCalibrate2);
	gt_obj_set_pos(btn2, 130, 270);
	gt_obj_set_size(btn2, 110, 50);
	gt_btn_set_font_color(btn2, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn2, 24);
	gt_btn_set_font_family_cn(btn2, 11);
	gt_btn_set_font_family_en(btn2, 41);
	gt_btn_set_font_family_fl(btn2, 53);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, title[SystemSetting.langue][2]);
	gt_btn_set_color_background(btn2, gt_color_hex(0x00ff40));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn2, 4);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	btn3 = gt_btn_create(PressureCalibrate2);
	gt_obj_set_pos(btn3, 370, 270);
	gt_obj_set_size(btn3, 110, 50);
	gt_btn_set_font_color(btn3, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn3, 24);
	gt_btn_set_font_family_cn(btn3, 11);
	gt_btn_set_font_family_en(btn3, 41);
	gt_btn_set_font_family_fl(btn3, 53);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, title[SystemSetting.langue][3]);
	gt_btn_set_color_background(btn3, gt_color_hex(0x00ff40));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn3, 4);
	gt_btn_set_radius(btn3, 4);
	gt_obj_add_event_cb(btn3, Run, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	btn4 = gt_btn_create(PressureCalibrate2);
	gt_obj_set_pos(btn4, 250, 270);
	gt_obj_set_size(btn4, 110, 50);
	gt_btn_set_font_color(btn4, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn4, 24);
	gt_btn_set_font_family_cn(btn4, 11);
	gt_btn_set_font_family_en(btn4, 41);
	gt_btn_set_font_family_fl(btn4, 53);
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4, title[SystemSetting.langue][4]);
	gt_btn_set_color_background(btn4, gt_color_hex(0xc0c0c0));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn4, 4);
	gt_btn_set_radius(btn4, 4);
	gt_obj_add_event_cb(btn4, Pause, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	 
	 
	/** lab9 */
	lab9 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab9, 75, 69);
	gt_obj_set_size(lab9, 79, 50);
	gt_label_set_font_color(lab9, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab9, 24);
	gt_label_set_font_family_cn(lab9, 11);
	gt_label_set_font_family_en(lab9, 41);
	gt_label_set_font_family_fl(lab9, 53);
	gt_label_set_font_align(lab9, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",infusion_data.Pressure_AD0);
	gt_label_set_text(lab9, buffer);


	/** lab10 */
	lab10 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab10, 75, 136);
	gt_obj_set_size(lab10, 79, 50);
	gt_label_set_font_color(lab10, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab10, 24);
	gt_label_set_font_family_cn(lab10, 11);
	gt_label_set_font_family_en(lab10, 41);
	gt_label_set_font_family_fl(lab10, 53);
	gt_label_set_font_align(lab10, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",infusion_data.Pressure_AD40 );
	gt_label_set_text(lab10, buffer);


	/** lab11 */
	lab11 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab11, 75, 203);
	gt_obj_set_size(lab11, 79, 50);
	gt_label_set_font_color(lab11, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab11, 24);
	gt_label_set_font_family_cn(lab11, 11);
	gt_label_set_font_family_en(lab11, 41);
	gt_label_set_font_family_fl(lab11, 53);
	gt_label_set_font_align(lab11, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%.1f",infusion_data.Pressure_value40);
	gt_label_set_text(lab11, buffer);


	/** lab12 */
	lab12 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab12, 232, 136);
	gt_obj_set_size(lab12, 79, 50);
	gt_label_set_font_color(lab12, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab12, 24);
	gt_label_set_font_family_cn(lab12, 11);
	gt_label_set_font_family_en(lab12, 41);
	gt_label_set_font_family_fl(lab12, 53);
	gt_label_set_font_align(lab12, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",infusion_data.Pressure_AD70);
	gt_label_set_text(lab12, buffer);


	/** lab13 */
	lab13 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab13, 232, 203);
	gt_obj_set_size(lab13, 79, 50);
	gt_label_set_font_color(lab13, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab13, 24);
	gt_label_set_font_family_cn(lab13, 11);
	gt_label_set_font_family_en(lab13, 41);
	gt_label_set_font_family_fl(lab13, 53);
	gt_label_set_font_align(lab13, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%.1f",infusion_data.Pressure_value70);
	gt_label_set_text(lab13, buffer);


	/** lab14 */
	lab14 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab14, 390, 136);
	gt_obj_set_size(lab14, 79, 50);
	gt_label_set_font_color(lab14, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab14, 24);
	gt_label_set_font_family_cn(lab14, 11);
	gt_label_set_font_family_en(lab14, 41);
	gt_label_set_font_family_fl(lab14, 53);
	gt_label_set_font_align(lab14, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",infusion_data.Pressure_AD120);
	gt_label_set_text(lab14, buffer);


	/** lab15 */
	lab15 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab15, 390, 200);
	gt_obj_set_size(lab15, 79, 50);
	gt_label_set_font_color(lab15, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab15, 24);
	gt_label_set_font_family_cn(lab15, 11);
	gt_label_set_font_family_en(lab15, 41);
	gt_label_set_font_family_fl(lab15, 53);
	gt_label_set_font_align(lab15, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%.1f",infusion_data.Pressure_value120);
	gt_label_set_text(lab15, buffer);


	/** rect9 */
	rect9 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect9, 75, 69);
	gt_obj_set_size(rect9, 79, 50);
	gt_obj_set_opa(rect9, GT_OPA_20);
	gt_rect_set_radius(rect9, 0);
	gt_rect_set_bg_color(rect9, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect9, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect9, 1);
	gt_rect_set_border(rect9, 0);
	gt_obj_add_event_cb(rect9, ad0, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect10 */
	rect10 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect10, 75, 136);
	gt_obj_set_size(rect10, 79, 50);
	gt_obj_set_opa(rect10, GT_OPA_20);
	gt_rect_set_radius(rect10, 0);
	gt_rect_set_bg_color(rect10, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect10, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect10, 1);
	gt_rect_set_border(rect10, 0);
	gt_obj_add_event_cb(rect10, ad40, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect11 */
	rect11 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect11, 75, 203);
	gt_obj_set_size(rect11, 79, 50);
	gt_obj_set_opa(rect11, GT_OPA_20);
	gt_rect_set_radius(rect11, 0);
	gt_rect_set_bg_color(rect11, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect11, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect11, 1);
	gt_rect_set_border(rect11, 0);
	gt_obj_add_event_cb(rect11, P40, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** rect12 */
	rect12 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect12, 232, 135);
	gt_obj_set_size(rect12, 79, 50);
	gt_obj_set_opa(rect12, GT_OPA_20);
	gt_rect_set_radius(rect12, 0);
	gt_rect_set_bg_color(rect12, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect12, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect12, 1);
	gt_rect_set_border(rect12, 0);
	gt_obj_add_event_cb(rect12, ad70, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect13 */
	rect13 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect13, 232, 200);
	gt_obj_set_size(rect13, 79, 50);
	gt_obj_set_opa(rect13, GT_OPA_20);
	gt_rect_set_radius(rect13, 0);
	gt_rect_set_bg_color(rect13, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect13, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect13, 1);
	gt_rect_set_border(rect13, 0);
	gt_obj_add_event_cb(rect13, P70, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect14 */
	rect14 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect14, 390, 135);
	gt_obj_set_size(rect14, 79, 50);
	gt_obj_set_opa(rect14, GT_OPA_20);
	gt_rect_set_radius(rect14, 0);
	gt_rect_set_bg_color(rect14, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect14, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect14, 1);
	gt_rect_set_border(rect14, 0);
	gt_obj_add_event_cb(rect14, AD120, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab2 */
	lab2 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab2, 0, 70);
	gt_obj_set_size(lab2, 74, 50);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 24);
	gt_label_set_font_family_cn(lab2, 11);
	gt_label_set_font_family_en(lab2, 41);
	gt_label_set_font_family_fl(lab2, 53);
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, "AD0");


	/** rect2 */
	rect2 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect2, 0, 69);
	gt_obj_set_size(rect2, 74, 50);
	gt_obj_set_opa(rect2, GT_OPA_20);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect2, gt_color_hex(0x778899));
	gt_rect_set_fill(rect2, 1);
	gt_obj_add_event_cb(rect2, ad0, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab3 */
	lab3 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab3, 0, 136);
	gt_obj_set_size(lab3, 74, 50);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 24);
	gt_label_set_font_family_cn(lab3, 11);
	gt_label_set_font_family_en(lab3, 41);
	gt_label_set_font_family_fl(lab3, 53);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab3, "AD40");


	/** rect3 */
	rect3 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect3, 0, 136);
	gt_obj_set_size(rect3, 74, 50);
	gt_obj_set_opa(rect3, GT_OPA_20);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0x778899));
	gt_rect_set_fill(rect3, 1);
	gt_obj_add_event_cb(rect3, ad40, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab4 */
	lab4 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab4, 0, 203);
	gt_obj_set_size(lab4, 74, 50);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 24);
	gt_label_set_font_family_cn(lab4, 11);
	gt_label_set_font_family_en(lab4, 41);
	gt_label_set_font_family_fl(lab4, 53);
	gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab4, "P40");


	/** rect4 */
	rect4 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect4, 0, 203);
	gt_obj_set_size(rect4, 74, 50);
	gt_obj_set_opa(rect4, GT_OPA_20);
	gt_rect_set_radius(rect4, 0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect4, gt_color_hex(0x778899));
	gt_rect_set_fill(rect4, 1);
	gt_obj_add_event_cb(rect4, P40, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab5 */
	lab5 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab5, 157, 135);
	gt_obj_set_size(lab5, 74, 50);
	gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab5, 24);
	gt_label_set_font_family_cn(lab5, 11);
	gt_label_set_font_family_en(lab5, 41);
	gt_label_set_font_family_fl(lab5, 53);
	gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab5, "AD70");


	/** rect5 */
	rect5 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect5, 157, 135);
	gt_obj_set_size(rect5, 74, 50);
	gt_obj_set_opa(rect5, GT_OPA_20);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect5, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect5, gt_color_hex(0x778899));
	gt_rect_set_fill(rect5, 1);
	gt_obj_add_event_cb(rect5, ad70, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab6 */
	lab6 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab6, 158, 203);
	gt_obj_set_size(lab6, 74, 50);
	gt_label_set_font_color(lab6, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab6, 24);
	gt_label_set_font_family_cn(lab6, 11);
	gt_label_set_font_family_en(lab6, 41);
	gt_label_set_font_family_fl(lab6, 53);
	gt_label_set_font_align(lab6, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab6, "P70");


	/** rect6 */
	rect6 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect6, 157, 201);
	gt_obj_set_size(rect6, 74, 50);
	gt_obj_set_opa(rect6, GT_OPA_20);
	gt_rect_set_radius(rect6, 0);
	gt_rect_set_bg_color(rect6, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect6, gt_color_hex(0x778899));
	gt_rect_set_fill(rect6, 1);
	gt_obj_add_event_cb(rect6, P70, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect15 */
	rect15 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect15, 390, 200);
	gt_obj_set_size(rect15, 79, 50);
	gt_obj_set_opa(rect15, GT_OPA_20);
	gt_rect_set_radius(rect15, 0);
	gt_rect_set_bg_color(rect15, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect15, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect15, 1);
	gt_rect_set_border(rect15, 0);
	gt_obj_add_event_cb(rect15, P120, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab7 */
	lab7 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab7, 315, 136);
	gt_obj_set_size(lab7, 74, 50);
	gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab7, 16);
	gt_label_set_font_family_cn(lab7, 9);
	gt_label_set_font_family_en(lab7, 39);
	gt_label_set_font_family_fl(lab7, 50);
	gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab7, "AD120");


	/** rect7 */
	rect7 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect7, 315, 135);
	gt_obj_set_size(rect7, 74, 50);
	gt_obj_set_opa(rect7, GT_OPA_20);
	gt_rect_set_radius(rect7, 0);
	gt_rect_set_bg_color(rect7, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect7, gt_color_hex(0x778899));
	gt_rect_set_fill(rect7, 1);
	gt_obj_add_event_cb(rect7, AD120, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab8 */
	lab8 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab8, 316, 201);
	gt_obj_set_size(lab8, 74, 50);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 24);
	gt_label_set_font_family_cn(lab8, 11);
	gt_label_set_font_family_en(lab8, 41);
	gt_label_set_font_family_fl(lab8, 53);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab8, "P120");


	/** rect8 */
	rect8 = gt_rect_create(PressureCalibrate2);
	gt_obj_set_pos(rect8, 315, 200);
	gt_obj_set_size(rect8, 74, 50);
	gt_obj_set_opa(rect8, GT_OPA_20);
	gt_rect_set_radius(rect8, 0);
	gt_rect_set_bg_color(rect8, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect8, gt_color_hex(0x778899));
	gt_rect_set_fill(rect8, 1);
	gt_obj_add_event_cb(rect8, P120, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab20 */
	lab20 = gt_label_create(PressureCalibrate2);
	gt_obj_set_pos(lab20, 250, 70);
	gt_obj_set_size(lab20, 100, 35);
	gt_label_set_font_color(lab20, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab20, 24);
	gt_label_set_font_family_cn(lab20, 11);
	gt_label_set_font_family_en(lab20, 41);
	gt_label_set_font_family_fl(lab20, 53);
	gt_label_set_font_align(lab20, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",sensorpack.DownPressure);
	gt_label_set_text(lab20,buffer);

	timer_main_ThirmSec =  _gt_timer_create(Timer_ThirmSec,300,NULL);

	return PressureCalibrate2;
}

