#include "ui.h"


/** Uiweightmode2 */
gt_obj_st * Uiweightmode2 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab4 = NULL;
static gt_obj_st * lab5 = NULL;
static gt_obj_st * lab7 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * lab9 = NULL;
static gt_obj_st * lab10 = NULL;
static gt_obj_st * lab11 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * rect6 = NULL;
static gt_obj_st * rect7 = NULL;
static gt_obj_st * rect8 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * btn9 = NULL;

extern WeightMode_Run WeightMode_run;

static const char title[5][6][50]={
	"体重模式",
	"剂量速度",
	"待入量",
	"流速",
	"排气",
	"运行",


	"BW Mode",
	"Dose Rate",
	"VTBI",
	"Rate",
	"Purge",
	"Start",

	"Modo de PC",
	"Tasa de Dosis",
	"VTBI",
	"Tasa",
	"Purga",
	"Inicio",

	"體重模式",
	"劑量速度",
	"待入量",
	"流速",
	"排氣",
	"運行",

	"Modo peso corporal",
	"Taxa de dose",
	"VTBI",
	"Taxa",
	"Purga",
	"Inicio"

};


static void img1_0_cb(gt_event_st * e) {
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);
	img1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	lab5 = NULL;
	lab7 = NULL;
	lab8 = NULL;
	lab9 = NULL;
	lab10 = NULL;
	lab11 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	rect5 = NULL;
	rect6 = NULL;
	rect7 = NULL;
	rect8 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn6 = NULL;
	btn9 = NULL;

	gt_disp_stack_go_back(2);
}

static void ChangeDoseSpeed(gt_event_st * e) {
	strcpy(keyboardf.title,title[SystemSetting.langue][1]);
	keyboardf.data = &WeightMode.DoseSpeed;
	keyboardf.id=8;
	limit.toplimit = 999.99;
	limit.lowerlimit = 0.01;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void ChangeWQuantity(gt_event_st * e) {
	strcpy(keyboardf.title,title[SystemSetting.langue][2]);
	keyboardf.data = &WeightMode.W_Quantity;
	keyboardf.id=9;
	limit.toplimit = 9999.99;
	limit.lowerlimit = 0.01;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void btn1_0_cb(gt_event_st * e) {

	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);
	img1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	lab5 = NULL;
	lab7 = NULL;
	lab8 = NULL;
	lab9 = NULL;
	lab10 = NULL;
	lab11 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	rect5 = NULL;
	rect6 = NULL;
	rect7 = NULL;
	rect8 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn6 = NULL;
	btn9 = NULL;
	if(WeightMode.Body == 0){
		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(lab11,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		if(SystemSetting.langue == Chinese)

			gt_label_set_text(lab11,"请输入体重!");
		else if(SystemSetting.langue == English)
			gt_label_set_text(lab11,"Please enter the weight!");
		else if(SystemSetting.langue == Spanish)
			gt_label_set_text(lab11,"¡Por favor, introduzca el peso!");
		else if(SystemSetting.langue == Chinese2)
			gt_label_set_text(lab11,"請輸入體重!");
		else if(SystemSetting.langue == Portuguese)
			gt_label_set_text(lab11,"Por favor, insira o peso!");
		return;
	}
	else if(WeightMode.Medicine == 0){
		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(lab11,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		if(SystemSetting.langue == Chinese)
			gt_label_set_text(lab11,"请输入药量!");
		else if(SystemSetting.langue == English)
			gt_label_set_text(lab11,"Please enter the dosage!");
		else if(SystemSetting.langue == Spanish)
			gt_label_set_text(lab11,"¡Por favor, introduzca la cantidad de medicamento!");
		else if(SystemSetting.langue == Chinese2)
			gt_label_set_text(lab11,"請輸入藥量!");
		else if(SystemSetting.langue == Portuguese)
			gt_label_set_text(lab11,"Por favor, insira a dose!");
		return;
	}
	else if(WeightMode.Liquid==0){
		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(lab11,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		if(SystemSetting.langue == Chinese)
			gt_label_set_text(lab11,"请输入液量");
		else if(SystemSetting.langue == English)
			gt_label_set_text(lab11,"Please enter the volume");
		else if(SystemSetting.langue == Spanish)
			gt_label_set_text(lab11,"Por favor, introduzca el volumen");
		else if(SystemSetting.langue == Chinese2)
			gt_label_set_text(lab11,"請輸入液量");
		else if(SystemSetting.langue == Portuguese)
			gt_label_set_text(lab11,"Por favor, insira o volume");
		return;
	}
	else if(WeightMode.DoseSpeed==0){
		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(lab11,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		if(SystemSetting.langue == Chinese)
			gt_label_set_text(lab11,"请输入剂量速度");
		else if(SystemSetting.langue == English)
			gt_label_set_text(lab11,"Please enter the dose rate");
		else if(SystemSetting.langue == Spanish)
			gt_label_set_text(lab11,"Por favor, introduzca la velocidad de dosis");
		else if(SystemSetting.langue == Chinese2)
			gt_label_set_text(lab11,"請輸入劑量速度");
		else if(SystemSetting.langue == Portuguese)
			gt_label_set_text(lab11,"Por favor, insira a taxa de dose");
		return;
	}
	else if(sensorpack.BubbleStatus == Bubble_TRUE)
	{
		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(lab11,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		if(SystemSetting.langue == Chinese)
			gt_label_set_text(lab11,"右边管路有气泡");
		else if(SystemSetting.langue == English)
			gt_label_set_text(lab11,"Bubbles in right pipe");
		else if(SystemSetting.langue == Spanish)
			gt_label_set_text(lab11,"Burbujas en tubo derecho");
		else if(SystemSetting.langue == Chinese2)
			gt_label_set_text(lab11,"右邊管路有氣泡");
		else if(SystemSetting.langue == Portuguese)
			gt_label_set_text(lab11,"Bolhas no tubo da direita");
		return;
	}
	else
	{
		;
	}
	WeightMode_run.title = (char*)&title[SystemSetting.langue][0];
	WeightMode_run.Body = &WeightMode.Body;
	WeightMode_run.DoseSpeed = &WeightMode.DoseSpeed;
	WeightMode_run.quantity = &WeightMode.W_Quantity;
	WeightMode_run.speed 	= &WeightMode.Speed;
	WeightMode_run.init_func_cb = gt_init_WeightMode2;
	press_Data.Pressure_newAD0 = sensorpack.DownPressure;
	WriteWeightModeMessageToFlash();
	gt_disp_stack_load_scr_anim(GT_SCR_ID_97, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void OK(gt_event_st * e) {


	gt_obj_set_visible(rect8,GT_INVISIBLE);
	gt_obj_set_visible(lab11,GT_INVISIBLE);
	gt_obj_set_visible(btn6,GT_INVISIBLE);

}

//purge
static void btn2_0_cb(gt_event_st * e) {
		img1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	lab5 = NULL;
	lab7 = NULL;
	lab8 = NULL;
	lab9 = NULL;
	lab10 = NULL;
	lab11 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	rect5 = NULL;
	rect6 = NULL;
	rect7 = NULL;
	rect8 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn6 = NULL;
	btn9 = NULL;
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_85, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void UpPage(gt_event_st * e) {
		img1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	lab5 = NULL;
	lab7 = NULL;
	lab8 = NULL;
	lab9 = NULL;
	lab10 = NULL;
	lab11 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	rect5 = NULL;
	rect6 = NULL;
	rect7 = NULL;
	rect8 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn6 = NULL;
	btn9 = NULL;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_8, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}



static void DoseUintChange(gt_event_st * e) {
	gt_obj_st * target_scr = gt_init_DoseUnit();

	gt_disp_stack_load_scr_anim(GT_SCR_ID_89, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void EventUpdata(gt_event_st * e)
{
	char buffer[50];

	if(atoi(e->param) == 8)  //修改完剂量速度出来的
	{

		UpdateWeightModeTheDisplay(CHANGE_DOS);
		//更新流速
		snprintf(buffer,sizeof(buffer),"%.2f",(float)WeightMode.DoseSpeed);
		gt_label_set_text(lab5,buffer);
		if(WeightMode.Speed!=0.0)
		{
			snprintf(buffer,sizeof(buffer),"%.2f",(float)WeightMode.Speed);
			WeightMode.Speed= atof(buffer);
		}
		else
		{
			snprintf(buffer,sizeof(buffer),"%s","--");
			WeightMode.Speed= 0.0;
		}
		gt_label_set_text(lab8, buffer);
		if(WeightMode.Speed >= SystemMaintain.MaxSpeed)
		{
		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(lab11,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
			gt_label_set_text(lab11,"流速超限!");
			gt_label_set_text(lab8, "--");
		}
	}
	if(atoi(e->param) == 9)  //修改完待入量出来的
	{
		UpdateWeightModeTheDisplay(CHANGE_QUANTITY);
		//更新流速
		snprintf(buffer,sizeof(buffer),"%.2f",(float)WeightMode.W_Quantity);
		gt_label_set_text(lab7, buffer);
		if(WeightMode.Speed!=0.0)
		{
			snprintf(buffer,sizeof(buffer),"%.2f",(float)WeightMode.Speed);
			WeightMode.Speed= atof(buffer);
		}
		else
		{
			snprintf(buffer,sizeof(buffer),"%s","--");
			WeightMode.Speed= 0.0;
		}
		if(WeightMode.Speed >= SystemMaintain.MaxSpeed)
		{
		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(lab11,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
			gt_label_set_text(lab11,"流速超限!");
		}
		gt_label_set_text(lab8, buffer);
		if(WeightMode.Speed >= SystemMaintain.MaxSpeed)
		{
		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(lab11,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
			gt_label_set_text(lab11,"流速超限!");
			gt_label_set_text(lab8, "--");
		}
	}
}

static void one_sec_timer(gt_event_st * e)
{
	if(MotorControl.status != MOTOR_STOP)
	{
		TMC2226_MotorStop();
	}
	/*无操作功能*/
	if(sensorpack.RightKnobStatus)
	{
		if(MotorControl.status == MOTOR_STOP)
		{
			if(NoOperFunctionTimeCountDown(ParamSetting.NoOperationState))
			{
				ClearAlarm(ALARM_NO_OPERATION);

			}
			else
			{
				if(InfusionNow.ReminderFlag == 1)
				{
					AddAlarm(ALARM_NO_OPERATION);
				}
			}
		}
	}
	else
	{
		ClearAlarm(ALARM_NO_OPERATION);
	}
	if(gpio_input_data_bit_read(GPIOB, GPIO_PINS_11) == RESET)				//按键操控是否运行
	{
		btn1_0_cb(NULL);
	}
}

gt_obj_st * gt_init_WeightMode2(void)
{
	char buffer[50];
	img1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	lab5 = NULL;
	lab7 = NULL;
	lab8 = NULL;
	lab9 = NULL;
	lab10 = NULL;
	lab11 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	rect5 = NULL;
	rect6 = NULL;
	rect7 = NULL;
	rect8 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn6 = NULL;
	btn9 = NULL;
	Uiweightmode2 =  gt_obj_create(NULL);
	my_set_obj_title(Uiweightmode2,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(Uiweightmode2, gt_color_hex(0x000000));
	gt_obj_add_event_cb(Uiweightmode2,one_sec_timer,MY_ONE_SECONDS_TIME,NULL);
	gt_obj_add_event_cb(Uiweightmode2,EventUpdata,MY_EVENT_UPDATA,NULL);


	if(WeightMode.Speed >= SystemMaintain.MaxSpeed)
	{
		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(lab11,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		gt_label_set_text(lab11,"流速超限!");
		gt_label_set_text(lab8, "--");
	}

	/** img1 */
	img1 = gt_img_create(Uiweightmode2);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 75, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

		/** rect2 */
	rect2 = gt_rect_create(Uiweightmode2);
	gt_obj_set_pos(rect2, 15, 70);
	gt_obj_set_size(rect2, 140, 50);
	gt_rect_set_bg_color(rect2, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect2, gt_color_hex(0xffffff));
	gt_rect_set_border(rect2, 2);
	gt_rect_set_fill(rect2,1);
	gt_rect_set_radius(rect2,4);
	gt_obj_add_event_cb(rect2, ChangeDoseSpeed, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect3 */
	rect3 = gt_rect_create(Uiweightmode2);
	gt_obj_set_pos(rect3, 170, 70);
	gt_obj_set_size(rect3, 140, 50);
	gt_rect_set_bg_color(rect3, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect3, gt_color_hex(0xffffff));
	gt_rect_set_border(rect3, 2);
	gt_rect_set_fill(rect3,1);
	gt_rect_set_radius(rect3,4);
	gt_obj_add_event_cb(rect3, ChangeWQuantity, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab2 */
	lab2 = gt_label_create(Uiweightmode2);
	gt_obj_set_pos(lab2, 15, 70);
	gt_obj_set_size(lab2, 140, 50);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 24);
	gt_label_set_font_family_cn(lab2, 11);
	gt_label_set_font_family_en(lab2, 41);
	gt_label_set_font_family_fl(lab2, 53);
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, title[SystemSetting.langue][1]);
	gt_obj_add_event_cb(lab2, ChangeDoseSpeed, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab3 */
	lab3 = gt_label_create(Uiweightmode2);
	gt_obj_set_pos(lab3, 170, 70);
	gt_obj_set_size(lab3, 140, 50);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 24);
	gt_label_set_font_family_cn(lab3, 11);
	gt_label_set_font_family_en(lab3, 41);
	gt_label_set_font_family_fl(lab3, 53);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab3, title[SystemSetting.langue][2]);
	gt_obj_add_event_cb(lab3, ChangeWQuantity, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab4 */
	lab4 = gt_label_create(Uiweightmode2);
	gt_obj_set_pos(lab4, 325, 70);
	gt_obj_set_size(lab4, 140, 50);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 24);
	gt_label_set_font_family_cn(lab4, 11);
	gt_label_set_font_family_en(lab4, 41);
	gt_label_set_font_family_fl(lab4, 53);
	gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab4, title[SystemSetting.langue][3]);





	/** rect4 */
	rect4 = gt_rect_create(Uiweightmode2);
	gt_obj_set_pos(rect4, 325, 70);
	gt_obj_set_size(rect4, 140, 50);
	gt_obj_set_opa(rect4, GT_OPA_20);
	gt_rect_set_radius(rect4, 0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect4, gt_color_hex(0x778899));
	gt_rect_set_fill(rect4, 1);
	my_rect_set_feedback(rect4,false);


	/** lab5 */
	lab5 = gt_label_create(Uiweightmode2);
	gt_obj_set_pos(lab5, 15, 130);
	gt_obj_set_size(lab5, 140, 50);
	gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab5, 32);
	gt_label_set_font_family_en(lab5, 43);
	gt_label_set_font_family_cn(lab5, 12);
	gt_label_set_font_family_fl(lab5, 54);
	gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
	UpdateWeightModeTheDisplay(CHANGE_DOS);
	if(WeightMode.DoseSpeed)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)WeightMode.DoseSpeed);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab5,buffer);


	/** rect5 */
	rect5 = gt_rect_create(Uiweightmode2);
	gt_obj_set_pos(rect5, 15, 121);
	gt_obj_set_size(rect5, 140, 120);
	gt_obj_set_opa(rect5, GT_OPA_20);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect5, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect5, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect5, 1);
	gt_rect_set_border(rect5, 0);
	gt_obj_add_event_cb(rect5, ChangeDoseSpeed, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab7 */
	lab7 = gt_label_create(Uiweightmode2);
	gt_obj_set_pos(lab7, 170, 130);
	gt_obj_set_size(lab7, 140, 50);
	gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab7, 32);
	gt_label_set_font_family_en(lab7, 43);
	gt_label_set_font_family_cn(lab7, 12);
	gt_label_set_font_family_fl(lab7, 54);
	gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
	UpdateWeightModeTheDisplay(CHANGE_QUANTITY);
	if(WeightMode.W_Quantity)
	snprintf(buffer,sizeof(buffer),"%.2f",(float)WeightMode.W_Quantity);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab7, buffer);


	/** lab8 */
	lab8 = gt_label_create(Uiweightmode2);
	gt_obj_set_pos(lab8, 325, 130);
	gt_obj_set_size(lab8, 140, 50);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 32);
	gt_label_set_font_family_en(lab8, 43);
	gt_label_set_font_family_cn(lab8, 12);
	gt_label_set_font_family_fl(lab8, 54);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	if(WeightMode.Speed)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)WeightMode.Speed);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab8, buffer);


	/** lab9 */
	lab9 = gt_label_create(Uiweightmode2);
	gt_obj_set_pos(lab9, 325, 180);
	gt_obj_set_size(lab9, 140, 50);
	gt_label_set_font_color(lab9, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab9, 24);
	gt_label_set_font_family_en(lab9, 41);
	gt_label_set_font_family_cn(lab9, 11);
	gt_label_set_font_family_fl(lab9, 53);
	gt_label_set_font_align(lab9, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab9, "mL/h");


	/** rect6 */
	rect6 = gt_rect_create(Uiweightmode2);
	gt_obj_set_pos(rect6, 325, 121);
	gt_obj_set_size(rect6, 140, 120);
	gt_obj_set_opa(rect6, GT_OPA_20);
	gt_rect_set_radius(rect6, 0);
	gt_rect_set_bg_color(rect6, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect6, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect6, 1);
	gt_rect_set_border(rect6, 0);
	my_rect_set_feedback(rect6,false);


	/** btn1 */
	btn1 = gt_btn_create(Uiweightmode2);
	gt_obj_set_pos(btn1, 270, 250);
	gt_obj_set_size(btn1, 110, 55);
	gt_btn_set_font_color(btn1, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn1, 24);
	gt_btn_set_font_family_cn(btn1, 11);
	gt_btn_set_font_family_en(btn1, 41);
	gt_btn_set_font_family_fl(btn1, 53);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, title[SystemSetting.langue][5]);
	gt_btn_set_color_background(btn1, gt_color_hex(0x00ff40));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1, gt_color_hex(0x228B22));
	gt_btn_set_border_width(btn1, 4);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(Uiweightmode2);
	gt_obj_set_pos(btn2, 110, 250);
	gt_obj_set_size(btn2, 110, 55);
	gt_btn_set_font_color(btn2, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn2, 24);
	gt_btn_set_font_family_cn(btn2, 11);
	gt_btn_set_font_family_en(btn2, 41);
	gt_btn_set_font_family_fl(btn2, 53);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, title[SystemSetting.langue][4]);
	gt_btn_set_color_border(btn2, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn2, 4);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, btn2_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

#if 0
	/** svg1 */
	svg1 = gt_img_create(Uiweightmode2);
	gt_obj_set_pos(svg1, 410, 245);
	gt_obj_set_size(svg1, 65, 65);
	gt_img_set_src(svg1, "f:img_up_65x65.png");
	gt_obj_add_event_cb(svg1, UpPage, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
		#else
/** btn9 */
	btn9 = gt_btn_create(Uiweightmode2);
	gt_obj_set_pos(btn9, 410, 245);
	gt_obj_set_size(btn9, 65, 65);
	gt_btn_set_font_color(btn9, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn9, 32);
	gt_btn_set_font_family_cn(btn9, 12);
	gt_btn_set_font_family_en(btn9, 41);
	gt_btn_set_font_family_fl(btn9, 54);
	gt_btn_set_font_align(btn9, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn9, "↑");
	gt_btn_set_color_background(btn9, gt_color_hex(0x000000));
	gt_btn_set_color_pressed(btn9, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn9,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn9, 45);
	gt_btn_set_border_width(btn9,4);
	gt_obj_add_event_cb(btn9, UpPage, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	#endif


	/** lab10 */
	lab10 = gt_label_create(Uiweightmode2);
	gt_obj_set_pos(lab10, 170, 180);
	gt_obj_set_size(lab10, 140, 50);
	gt_label_set_font_color(lab10, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab10, 24);
	gt_label_set_font_family_en(lab10, 41);
	gt_label_set_font_family_cn(lab10, 11);
	gt_label_set_font_family_fl(lab10, 53);
	gt_label_set_font_align(lab10, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab10, "mL");


	/** rect7 */
	rect7 = gt_rect_create(Uiweightmode2);
	gt_obj_set_pos(rect7, 170, 121);
	gt_obj_set_size(rect7, 140, 120);
	gt_obj_set_opa(rect7, GT_OPA_20);
	gt_rect_set_radius(rect7, 0);
	gt_rect_set_bg_color(rect7, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect7, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect7, 1);
	gt_rect_set_border(rect7, 0);
	gt_obj_add_event_cb(rect7, ChangeWQuantity, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn3 */
	btn3 = gt_btn_create(Uiweightmode2);
	gt_obj_set_pos(btn3, 40, 185);
	gt_obj_set_size(btn3, 90, 40);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn3, 16);
	gt_btn_set_font_family_cn(btn3, 9);
	gt_btn_set_font_family_en(btn3, 39);
	gt_btn_set_font_family_fl(btn3, 50);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3,GetDoseUintString(WeightMode.DS_Uint));
	gt_btn_set_color_border(btn3, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn3, 4);
	gt_btn_set_radius(btn3, 4);
	gt_obj_add_event_cb(btn3, DoseUintChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/*对话框外框*/
	/** rect8 */
	rect8 = gt_rect_create(Uiweightmode2);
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
	/** lab11 */
	lab11 = gt_label_create(Uiweightmode2);
	gt_obj_set_pos(lab11, 130, 110);
	gt_obj_set_size(lab11, 200, 120);
	gt_label_set_font_color(lab11, gt_color_hex(0x000000));
	gt_label_set_font_size(lab11, 24);
	gt_label_set_font_family_en(lab11, 41);
	gt_label_set_font_family_cn(lab11, 11);
	gt_label_set_font_family_fl(lab11, 53);
	gt_label_set_font_align(lab11, GT_ALIGN_CENTER_MID);
	gt_obj_set_visible(lab11,GT_INVISIBLE);

	/*对话框确认按键*/
	/** btn6 */
	btn6 = gt_btn_create(Uiweightmode2);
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

	// timer_run_300msec = _gt_timer_create(Timer_300mSecond,300,NULL);

	return Uiweightmode2;
}

