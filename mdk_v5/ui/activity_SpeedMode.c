#include "ui.h"
#include "infusion.h"
#include "up.h"

/** SpeedMode */
gt_obj_st * UiSpeedMode = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab4 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * lab5 = NULL;
static gt_obj_st * lab6 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * lab7 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * rect6 = NULL;
static gt_obj_st * lab10 = NULL;
static gt_obj_st * lab11 = NULL;
static gt_obj_st * rect7 = NULL;
static gt_obj_st * rect8 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn6 = NULL;
static _gt_timer_st * timer_run_300msec = NULL;


extern SpeedAndTimeRun speed_time_run;
extern DripMode_Run DripMode_run;
extern int InstallFlag;


static const char title[5][14][50]={
	"速度模式",
	"流速",
	"待入量",
	"时间",
	"排气",
	"运行",
	"滴数模式",
	"滴系数",
	"滴/mL",
	"请输入滴数",
	"请输入滴系数",
	"右边管路有气泡",
	"请输入流速",
	"请重装输液管",

	"Rate Mode",
	"Rate",
	"VTBI",
	"Time",
	"Purge",
	"Start",
	"Drip Mode",
	"Drip",
	"drip/mL",
	"Please enter the drop count",
	"Please enter the drop factor",
	"Bubbles in the right line",
	"Please enter the flow rate",
	"Bubbles in the right line",

	"Modo de Velocidad",
	"Tasa",
	"VTBI",
	"Tiempo",
	"Purga",
	"Inicio",
	"Patrón de titulación",
	"Gotas",
	"Goteo/mL",
	"Ingrese el conteo de gotas",
	"Ingrese el factor de goteo",
	"Burbujas en la tubería derecha",
	"Por favor, introduzca la tasa de flujo",
	"Burbujas en la tubería derecha",

	"速度模式",
	"流速",
	"待入量",
	"時間",
	"排氣",
	"運行",
	"滴數模式",
	"滴數",
	"滴/mL",
	"請輸入滴數",
	"請輸入滴系數",
	"右邊管路有氣泡",
	"請輸入流速",
	"右邊管路有氣泡",

	"Modo taxa",
	"Taxa",
	"VTBI",
	"Tempo",
	"Purga",
	"Inicio",
	"Selecionar modo",
	"Gotas",
	"Gotas/mL",
	"Insira a contagem de gotas",
	"Insira o fator de gotejamento",
	"Bolhas na tubulação direita",
	"Por favor, insira a taxa de fluxo",
	"Bolhas na tubulação direita"
};




//back
static void img1_0_cb(gt_event_st * e) {
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);
	lab5 = NULL;
	lab10 = NULL;
	lab7 = NULL;
	img1 = NULL;
	// DEL_TIMER_VAL(timer_run_300msec);

	gt_disp_stack_go_back(1);
}

static void ChangeDrip(gt_event_st * e) {
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);

	strcpy(keyboardi.title,title[SystemSetting.langue][1]);
	keyboardi.data = &DripMode.drip;
	keyboardi.id=1;
	limit.Pretoplimit = 400*DripMode.drips/60;
	limit.Prelowerlimit = 1;

	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 300, 0, false);
}

/** SetSpeed_RectEvent */
static void SpeedChange(gt_event_st * e) {
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);

	strcpy(keyboardf.title,title[SystemSetting.langue][1]);
	keyboardf.data = &SpeedMode.speed;
	limit.toplimit=SystemMaintain.MaxSpeed;
	limit.lowerlimit = 0.01;
	keyboardf.id=3;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 50, 0, false);
}



static void ChangeQuantity_Speed(gt_event_st * e) {
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);
	strcpy(keyboardf.title,title[SystemSetting.langue][2]);
	keyboardf.data = &SpeedMode.quantity;
	limit.toplimit = 9999.99;
	limit.lowerlimit = 0.00;
	keyboardf.id=4;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void ChangeQuantity_Drip(gt_event_st * e) {
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);

	strcpy(keyboardf.title,title[SystemSetting.langue][3]);
	keyboardf.data = &DripMode.quantity;
	keyboardf.id=10;
	limit.toplimit = 9999.9;
	limit.lowerlimit = 0.00;

	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 300, 0, false);
}


//run
static void btn1_0_cb(gt_event_st * e) {


	if(DripMode.Switch)
	{
		char buffer[20];
		SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
		ClearAlarm(ALARM_NO_OPERATION);

		#if 1  //运行前检测
		if(DripMode.drip==0){

		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		gt_obj_set_visible(lab3,GT_VISIBLE);
		gt_label_set_text(lab3, title[SystemSetting.langue][9]);

			return;
		}
		else if(DripMode.drips==0){

		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		gt_obj_set_visible(lab3,GT_VISIBLE);
		gt_label_set_text(lab3, title[SystemSetting.langue][10]);
			return;
		}
		else if(sensorpack.BubbleStatus == Bubble_TRUE)
		{

		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		gt_obj_set_visible(lab3,GT_VISIBLE);
		gt_label_set_text(lab3, title[SystemSetting.langue][11]);
			return;
		}
		else if(InstallFlag == FALSE)
		{
			gt_obj_set_visible(rect8,GT_VISIBLE);
			gt_obj_set_visible(btn6,GT_VISIBLE);
			gt_obj_set_visible(lab3,GT_VISIBLE);
			gt_label_set_text(lab3, title[SystemSetting.langue][13]);
			return;
		}
		else
		{
			;
		}
		#endif
		DripMode_run.title = (char*)&title[SystemSetting.langue][0];
		DripMode_run.quantity = &DripMode.quantity;
		DripMode_run.drip 	= &DripMode.drip;
		DripMode_run.time		= &DripMode.time;
		DripMode_run.speed = &DripMode.speed;
		DripMode_run.init_func_cb = gt_init_DripMode;
		press_Data.Pressure_newAD0 = sensorpack.DownPressure;
		// DEL_TIMER_VAL(timer_run_300msec);
		WriteDripModeMessageToFlash();
		gt_disp_stack_load_scr_anim(GT_SCR_ID_99, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
	}
	else
	{
		char buffer[20];
		SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
		ClearAlarm(ALARM_NO_OPERATION);


		#if 1  //运行前检测
		if(SpeedMode.speed==0){

			gt_obj_set_visible(rect8,GT_VISIBLE);
			gt_obj_set_visible(btn6,GT_VISIBLE);
			gt_obj_set_visible(lab3,GT_VISIBLE);
			gt_label_set_text(lab3, title[SystemSetting.langue][12]);
			return;
		}
		else if(sensorpack.BubbleStatus == Bubble_TRUE)
		{
			gt_obj_set_visible(rect8,GT_VISIBLE);
			gt_obj_set_visible(btn6,GT_VISIBLE);
			gt_obj_set_visible(lab3,GT_VISIBLE);
			gt_label_set_text(lab3, title[SystemSetting.langue][11]);
			return;
		}
		else if(InstallFlag == FALSE)
		{
			gt_obj_set_visible(rect8,GT_VISIBLE);
			gt_obj_set_visible(btn6,GT_VISIBLE);
			gt_obj_set_visible(lab3,GT_VISIBLE);
			gt_label_set_text(lab3, title[SystemSetting.langue][13]);
			return;
		}
		else
		{
			;
		}
		#endif
		speed_time_run.title = (char*)&title[SystemSetting.langue][0];
		speed_time_run.quantity = &SpeedMode.quantity;
		speed_time_run.speed 	= &SpeedMode.speed;
		speed_time_run.time		= &SpeedMode.time;
		speed_time_run.init_func_cb = gt_init_SpeedMode;
		press_Data.Pressure_newAD0 = sensorpack.DownPressure;
		WriteSpeedModeMessageToFlash();
		// DEL_TIMER_VAL(timer_run_300msec);
		gt_disp_stack_load_scr_anim(GT_SCR_ID_96, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
	}
}

static void OK(gt_event_st * e) {


	gt_obj_set_visible(rect8,GT_INVISIBLE);
	gt_obj_set_visible(btn6,GT_INVISIBLE);
	gt_obj_set_visible(lab3,GT_INVISIBLE);

}
//purge
static void purge(gt_event_st * e) {
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);
	//DEL_TIMER_VAL(timer_run_300msec);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_85, GT_SCR_ANIM_TYPE_NONE, 50, 0, TRUE);
}


static void EventUpdata(gt_event_st * e)
{
	char buffer[50];
	if(DripMode.Switch)
	{
		if(atoi(e->param) == 1)  //修改完滴数出来的
		{
			UpdateDripModeTheDisplay(CHANGE_DRIP,&DripMode.drip,&DripMode.quantity,&DripMode.time);
			//更新滴数显示
			snprintf(buffer,sizeof(buffer),"%d",DripMode.drip);
			gt_label_set_text(lab5, buffer);
			DripMode.speed = (double)(DripMode.drip*60/DripMode.drips);
			if(DripMode.time.hour>99)
			{
				DripMode.time.hour=100;
				DripMode.time.min=0;
				DripMode.time.sec=0;
				snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
			}
			else
			{
				if(DripMode.quantity!=0.0 && DripMode.drip!=0.0)
				{
					snprintf(buffer,sizeof(buffer),"%d:%d:%d", DripMode.time.hour, DripMode.time.min, DripMode.time.sec);
				}
				else
				{
					snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
				}
			}
			gt_label_set_text(lab10, buffer);
		}
		if(atoi(e->param) == 10)  //修改完待入量出来的
		{
			UpdateDripModeTheDisplay(CHANGE_QUAN,&DripMode.drip,&DripMode.quantity,&DripMode.time);
			//更新待入量
			snprintf(buffer,sizeof(buffer),"%.2f",(float)DripMode.quantity);
			gt_label_set_text(lab7, buffer);
			if(DripMode.time.hour>99)
			{
				DripMode.time.hour=100;
				DripMode.time.min=0;
				DripMode.time.sec=0;
				snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
			}
			else
			{
				if(DripMode.quantity!=0.0 && DripMode.drip!=0.0)
					snprintf(buffer,sizeof(buffer),"%d:%d:%d", DripMode.time.hour, DripMode.time.min, DripMode.time.sec);
				else
					snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
			}
			gt_label_set_text(lab10, buffer);
		}

	}
	else
	{
		if(atoi(e->param) == 3)  //修改完速度出来的
		{

			UpdateSpeedModeTheDisplay(CHANGE_Speed,&SpeedMode.speed,&SpeedMode.quantity,&SpeedMode.time);
			//更新速度显示
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SpeedMode.speed);
			gt_label_set_text(lab5, buffer);
			if(SpeedMode.time.hour>99)
			{
				SpeedMode.time.hour=100;
				SpeedMode.time.min=0;
				SpeedMode.time.sec=0;
				snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
			}
			else
			{
				if(SpeedMode.quantity!=0.0 && SpeedMode.speed!=0.0)
				{
					snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d", SpeedMode.time.hour, SpeedMode.time.min, SpeedMode.time.sec);
				}
				else
				{
					snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
				}
			}
			gt_label_set_text(lab10, buffer);
		}
		if(atoi(e->param) == 4)  //修改完待入量出来的
		{
			UpdateSpeedModeTheDisplay(CHANGE_QUAN,&SpeedMode.speed,&SpeedMode.quantity,&SpeedMode.time);
			//更新待入量
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SpeedMode.quantity);
			gt_label_set_text(lab7, buffer);
			if(SpeedMode.time.hour>99)
			{
				SpeedMode.time.hour=100;
				SpeedMode.time.min=0;
				SpeedMode.time.sec=0;
				snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
			}
			else
			{
				if(SpeedMode.quantity!=0.0 && SpeedMode.speed!=0.0)
				{
					snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d", SpeedMode.time.hour, SpeedMode.time.min, SpeedMode.time.sec);
				}
				else
				{
					snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
				}
			}
			gt_label_set_text(lab10, buffer);
		}
	}
//	WriteSpeedModeMessageToFlash();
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

	if(gpio_input_data_bit_read(GPIOB, GPIO_PINS_11) == RESET)
	{
		btn1_0_cb(NULL);
	}
}

gt_obj_st * gt_init_SpeedMode(void)
{
	char buffer[50];

	img1 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	rect4 = NULL;
	lab5 = NULL;
	lab6 = NULL;
	rect5 = NULL;
	lab7 = NULL;
	lab8 = NULL;
	rect6 = NULL;
	lab10 = NULL;
	lab11 = NULL;
	rect7 = NULL;
	rect8 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn6 = NULL;
	UiSpeedMode =  gt_obj_create(NULL);
	if(DripMode.Switch)
		my_set_obj_title(UiSpeedMode,title[SystemSetting.langue][6]);
	else
		my_set_obj_title(UiSpeedMode,title[SystemSetting.langue][0]);
	gt_obj_add_event_cb(UiSpeedMode,EventUpdata,MY_EVENT_UPDATA,NULL);
	gt_obj_add_event_cb(UiSpeedMode,one_sec_timer,MY_ONE_SECONDS_TIME,NULL);
	gt_screen_set_bgcolor(UiSpeedMode, gt_color_hex(0x000000));

	/** img1 */
	img1 = gt_img_create(UiSpeedMode);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	if(DripMode.Switch)
	{

		/** lab4 */
		lab4 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab4, 325, 70);
		gt_obj_set_size(lab4, 140, 50);
		gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab4, 24);
		gt_label_set_font_family_cn(lab4, 11);
		gt_label_set_font_family_en(lab4, 41);
		gt_label_set_font_family_fl(lab4, 53);
		gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
		gt_label_set_text(lab4, title[SystemSetting.langue][3]);


		/** btn3 */
		btn3 = gt_btn_create(UiSpeedMode);
		gt_obj_set_pos(btn3, 15, 70);
		gt_obj_set_size(btn3, 140, 50);
		gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
		gt_btn_set_font_size(btn3, 24);
		gt_btn_set_font_family_cn(btn3, 11);
		gt_btn_set_font_family_en(btn3, 41);
		gt_btn_set_font_family_fl(btn3, 53);
		gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
		gt_btn_set_text(btn3, title[SystemSetting.langue][7]);
		gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
		gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
		gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
		gt_btn_set_border_width(btn3, 2);
		gt_btn_set_radius(btn3, 4);
		gt_obj_add_event_cb(btn3, ChangeDrip, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** btn4 */
		btn4 = gt_btn_create(UiSpeedMode);
		gt_obj_set_pos(btn4, 170, 70);
		gt_obj_set_size(btn4, 140, 50);
		gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
		gt_btn_set_font_size(btn4, 24);
		gt_btn_set_font_family_cn(btn4, 11);
		gt_btn_set_font_family_en(btn4, 41);
		gt_btn_set_font_family_fl(btn4, 53);
		gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
		gt_btn_set_text(btn4, title[SystemSetting.langue][2]);
		gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
		gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
		gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
		gt_btn_set_border_width(btn4, 2);
		gt_btn_set_radius(btn4, 4);
		gt_obj_add_event_cb(btn4, ChangeQuantity_Drip, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** rect4 */
		rect4 = gt_rect_create(UiSpeedMode);
		gt_obj_set_pos(rect4, 325, 70);
		gt_obj_set_size(rect4, 140, 50);
		gt_obj_set_opa(rect4, GT_OPA_20);
		gt_rect_set_radius(rect4, 0);
		gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
		gt_rect_set_color_border(rect4, gt_color_hex(0x778899));
		gt_rect_set_fill(rect4, 1);
		my_rect_set_feedback(rect4,false);

		/** lab5 */
		lab5 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab5, 15, 130);
		gt_obj_set_size(lab5, 140, 50);
		gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab5, 32);
		gt_label_set_font_family_en(lab5, 43);
		gt_label_set_font_family_cn(lab5, 12);
		gt_label_set_font_family_fl(lab5, 54);
		gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
		if(DripMode.drip)
			snprintf(buffer,sizeof(buffer),"%d",DripMode.drip);
		else
			snprintf(buffer,sizeof(buffer),"--");
		gt_label_set_text(lab5, buffer);

		/** lab6 */
		lab6 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab6, 15, 180);
		gt_obj_set_size(lab6, 140, 50);
		gt_label_set_font_color(lab6, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab6, 24);
		gt_label_set_font_family_en(lab6, 41);
		gt_label_set_font_family_cn(lab6, 11);
		gt_label_set_font_family_fl(lab6, 53);
		gt_label_set_font_align(lab6, GT_ALIGN_CENTER_MID);
		gt_label_set_text(lab6, title[SystemSetting.langue][8]);

		/** rect5 */
		rect5 = gt_rect_create(UiSpeedMode);
		gt_obj_set_pos(rect5, 15, 121);
		gt_obj_set_size(rect5, 140, 120);
		gt_obj_set_opa(rect5, GT_OPA_20);
		gt_rect_set_radius(rect5, 0);
		gt_rect_set_bg_color(rect5, gt_color_hex(0xc0c0c0));
		gt_rect_set_color_border(rect5, gt_color_hex(0xc0c0c0));
		gt_rect_set_fill(rect5, 1);
		gt_obj_add_event_cb(rect5, ChangeDrip, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** lab7 */
		lab7 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab7, 170, 130);
		gt_obj_set_size(lab7, 140, 50);
		gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab7, 32);
		gt_label_set_font_family_en(lab7, 43);
		gt_label_set_font_family_cn(lab7, 12);
		gt_label_set_font_family_fl(lab7, 54);
		gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
		if(DripMode.quantity > 0)
			snprintf(buffer,sizeof(buffer),"%.2f",(float)DripMode.quantity);
		else
			snprintf(buffer,sizeof(buffer),"--");
		gt_label_set_text(lab7, buffer);


		/** lab8 */
		lab8 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab8, 170, 180);
		gt_obj_set_size(lab8, 140, 50);
		gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab8, 24);
		gt_label_set_font_family_en(lab8, 41);
		gt_label_set_font_family_cn(lab8, 11);
		gt_label_set_font_family_fl(lab8, 53);
		gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
		gt_label_set_text(lab8, "mL");


		/** rect6 */
		rect6 = gt_rect_create(UiSpeedMode);
		gt_obj_set_pos(rect6, 170, 121);
		gt_obj_set_size(rect6, 140, 120);
		gt_obj_set_opa(rect6, GT_OPA_20);
		gt_rect_set_radius(rect6, 0);
		gt_rect_set_bg_color(rect6, gt_color_hex(0xc0c0c0));
		gt_rect_set_color_border(rect6, gt_color_hex(0xc0c0c0));
		gt_rect_set_fill(rect6, 1);
		gt_rect_set_border(rect6, 0);
		gt_obj_add_event_cb(rect6, ChangeQuantity_Drip, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** lab10 */
		lab10 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab10, 325, 130);
		gt_obj_set_size(lab10, 140, 50);
		gt_label_set_font_color(lab10, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab10, 32);
		gt_label_set_font_family_en(lab10, 43);
		gt_label_set_font_family_cn(lab10, 12);
		gt_label_set_font_family_fl(lab10, 54);
		gt_label_set_font_align(lab10, GT_ALIGN_CENTER_MID);
		if(DripMode.time.hour>99)
		{
			DripMode.time.hour=100;
			DripMode.time.min=0;
			DripMode.time.sec=0;
			snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
		}
		else
		{
			if(DripMode.quantity!=0.0 && DripMode.drip!=0.0)
			{
				snprintf(buffer,sizeof(buffer),"%d:%d:%d", DripMode.time.hour, DripMode.time.min, DripMode.time.sec);
			}
			else
			{
				snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
			}
		}
		gt_label_set_text(lab10, buffer);


		/** lab11 */
		lab11 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab11, 325, 180);
		gt_obj_set_size(lab11, 140, 50);
		gt_label_set_font_color(lab11, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab11, 24);
		gt_label_set_font_family_en(lab11, 41);
		gt_label_set_font_family_cn(lab11, 11);
		gt_label_set_font_family_fl(lab11, 53);
		gt_label_set_font_align(lab11, GT_ALIGN_CENTER_MID);
		gt_label_set_text(lab11, "hh:mm:ss");


		/** rect7 */
		rect7 = gt_rect_create(UiSpeedMode);
		gt_obj_set_pos(rect7, 325, 121);
		gt_obj_set_size(rect7, 140, 120);
		gt_obj_set_opa(rect7, GT_OPA_20);
		gt_rect_set_radius(rect7, 0);
		gt_rect_set_bg_color(rect7, gt_color_hex(0xc0c0c0));
		gt_rect_set_color_border(rect7, gt_color_hex(0xc0c0c0));
		gt_rect_set_fill(rect7, 1);
		gt_rect_set_border(rect7, 0);
		my_rect_set_feedback(rect7,false);


		/** btn1 */
		btn1 = gt_btn_create(UiSpeedMode);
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
		btn2 = gt_btn_create(UiSpeedMode);
		gt_obj_set_pos(btn2, 110, 249);
		gt_obj_set_size(btn2, 110, 55);
		gt_btn_set_font_color(btn2, gt_color_hex(0x000000));
		gt_btn_set_font_size(btn2, 24);
		gt_btn_set_font_family_cn(btn2, 11);
		gt_btn_set_font_family_en(btn2, 41);
		gt_btn_set_font_family_fl(btn2, 53);
		gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
		gt_btn_set_text(btn2, title[SystemSetting.langue][4]);
		gt_btn_set_color_background(btn2, gt_color_hex(0xc0c0c0));
		gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
		gt_btn_set_color_border(btn2, gt_color_hex(0x778899));
		gt_btn_set_border_width(btn2, 4);
		gt_btn_set_radius(btn2, 4);
		gt_obj_add_event_cb(btn2, purge, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	}
	else
	{


		/** lab4 */
		lab4 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab4, 325, 70);
		gt_obj_set_size(lab4, 140, 50);
		gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab4, 24);
		gt_label_set_font_family_cn(lab4, 11);
		gt_label_set_font_family_en(lab4, 41);
		gt_label_set_font_family_fl(lab4, 53);
		gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
		gt_label_set_text(lab4, title[SystemSetting.langue][3]);

		/** btn3 */
		btn3 = gt_btn_create(UiSpeedMode);
		gt_obj_set_pos(btn3, 15, 70);
		gt_obj_set_size(btn3, 140, 50);
		gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
		gt_btn_set_font_size(btn3, 24);
		gt_btn_set_font_family_cn(btn3, 11);
		gt_btn_set_font_family_en(btn3, 41);
		gt_btn_set_font_family_fl(btn3, 53);
		gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
		gt_btn_set_text(btn3, title[SystemSetting.langue][1]);
		gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
		gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
		gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
		gt_btn_set_border_width(btn3, 2);
		gt_btn_set_radius(btn3, 4);
		gt_obj_add_event_cb(btn3, SpeedChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** btn4 */
		btn4 = gt_btn_create(UiSpeedMode);
		gt_obj_set_pos(btn4, 170, 70);
		gt_obj_set_size(btn4, 140, 50);
		gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
		gt_btn_set_font_size(btn4, 24);
		gt_btn_set_font_family_cn(btn4, 11);
		gt_btn_set_font_family_en(btn4, 41);
		gt_btn_set_font_family_fl(btn4, 53);
		gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
		gt_btn_set_text(btn4, title[SystemSetting.langue][2]);
		gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
		gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
		gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
		gt_btn_set_border_width(btn4, 2);
		gt_btn_set_radius(btn4, 4);
		gt_obj_add_event_cb(btn4, ChangeQuantity_Speed, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** rect4 */
		rect4 = gt_rect_create(UiSpeedMode);
		gt_obj_set_pos(rect4, 325, 70);
		gt_obj_set_size(rect4, 140, 50);
		gt_obj_set_opa(rect4, GT_OPA_20);
		gt_rect_set_radius(rect4, 0);
		gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
		gt_rect_set_color_border(rect4, gt_color_hex(0x778899));
		gt_rect_set_fill(rect4, 1);
		my_rect_set_feedback(rect4,false);


		/** lab5 */
		lab5 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab5, 15, 130);
		gt_obj_set_size(lab5, 140, 50);
		gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab5, 32);
		gt_label_set_font_family_en(lab5, 43);
		gt_label_set_font_family_cn(lab5, 12);
		gt_label_set_font_family_fl(lab5, 54);
		gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
		if(SpeedMode.speed > 0 )
			snprintf(buffer,sizeof(buffer),"%.2f",SpeedMode.speed);
		else
			snprintf(buffer,sizeof(buffer),"--");
		gt_label_set_text(lab5, buffer);


		/** lab6 */
		lab6 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab6, 15, 180);
		gt_obj_set_size(lab6, 140, 50);
		gt_label_set_font_color(lab6, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab6, 24);
		gt_label_set_font_family_en(lab6, 41);
		gt_label_set_font_family_cn(lab6, 11);
		gt_label_set_font_family_fl(lab6, 53);
		gt_label_set_font_align(lab6, GT_ALIGN_CENTER_MID);
		gt_label_set_text(lab6, "mL/h");


		/** rect5 */
		rect5 = gt_rect_create(UiSpeedMode);
		gt_obj_set_pos(rect5, 15, 121);
		gt_obj_set_size(rect5, 140, 120);
		gt_obj_set_opa(rect5, GT_OPA_20);
		gt_rect_set_radius(rect5, 0);
		gt_rect_set_bg_color(rect5, gt_color_hex(0xc0c0c0));
		gt_rect_set_color_border(rect5, gt_color_hex(0xc0c0c0));
		gt_rect_set_fill(rect5, 1);
		gt_rect_set_border(rect5, 0);
		gt_obj_add_event_cb(rect5, SpeedChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** lab7 */
		lab7 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab7, 170, 130);
		gt_obj_set_size(lab7, 140, 50);
		gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab7, 32);
		gt_label_set_font_family_en(lab7, 43);
		gt_label_set_font_family_cn(lab7, 12);
		gt_label_set_font_family_fl(lab7, 54);
		gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
		if(SpeedMode.quantity)
			snprintf(buffer,sizeof(buffer),"%.2lf",SpeedMode.quantity);
		else
			snprintf(buffer,sizeof(buffer),"--");
		gt_label_set_text(lab7, buffer);


		/** lab8 */
		lab8 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab8, 170, 180);
		gt_obj_set_size(lab8, 140, 50);
		gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab8, 24);
		gt_label_set_font_family_en(lab8, 41);
		gt_label_set_font_family_cn(lab8, 11);
		gt_label_set_font_family_fl(lab8, 53);
		gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
		gt_label_set_text(lab8, "mL");


		/** rect6 */
		rect6 = gt_rect_create(UiSpeedMode);
		gt_obj_set_pos(rect6, 170, 121);
		gt_obj_set_size(rect6, 140, 120);
		gt_obj_set_opa(rect6, GT_OPA_20);
		gt_rect_set_radius(rect6, 0);
		gt_rect_set_bg_color(rect6, gt_color_hex(0xc0c0c0));
		gt_rect_set_color_border(rect6, gt_color_hex(0xc0c0c0));
		gt_rect_set_fill(rect6, 1);
		gt_rect_set_border(rect6, 0);
		gt_obj_add_event_cb(rect6, ChangeQuantity_Speed, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** lab10 */
		lab10 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab10, 325, 130);
		gt_obj_set_size(lab10, 140, 50);
		gt_label_set_font_color(lab10, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab10, 32);
		gt_label_set_font_family_en(lab10, 43);
		gt_label_set_font_family_cn(lab10, 12);
		gt_label_set_font_family_fl(lab10, 54);
		gt_label_set_font_align(lab10, GT_ALIGN_CENTER_MID);
		if(SpeedMode.quantity)
			snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d", SpeedMode.time.hour, SpeedMode.time.min, SpeedMode.time.sec);
		else
			snprintf(buffer,sizeof(buffer),"--:--:--");
		gt_label_set_text(lab10, buffer);


		/** lab11 */
		lab11 = gt_label_create(UiSpeedMode);
		gt_obj_set_pos(lab11, 325, 180);
		gt_obj_set_size(lab11, 140, 50);
		gt_label_set_font_color(lab11, gt_color_hex(0xffffff));
		gt_label_set_font_size(lab11, 24);
		gt_label_set_font_family_en(lab11, 41);
		gt_label_set_font_family_cn(lab11, 11);
		gt_label_set_font_family_fl(lab11, 53);
		gt_label_set_font_align(lab11, GT_ALIGN_CENTER_MID);
		gt_label_set_text(lab11, "hh:mm:ss");


		/** rect7 */
		rect7 = gt_rect_create(UiSpeedMode);
		gt_obj_set_pos(rect7, 325, 121);
		gt_obj_set_size(rect7, 140, 120);
		gt_obj_set_opa(rect7, GT_OPA_20);
		gt_rect_set_radius(rect7, 0);
		gt_rect_set_bg_color(rect7, gt_color_hex(0xc0c0c0));
		gt_rect_set_color_border(rect7, gt_color_hex(0xc0c0c0));
		gt_rect_set_fill(rect7, 1);
		gt_rect_set_border(rect7, 0);
		my_rect_set_feedback(rect7,false);


		/** btn1 */
		btn1 = gt_btn_create(UiSpeedMode);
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
		btn2 = gt_btn_create(UiSpeedMode);
		gt_obj_set_pos(btn2, 110, 250);
		gt_obj_set_size(btn2, 110, 55);
		gt_btn_set_font_color(btn2, gt_color_hex(0x000000));
		gt_btn_set_font_size(btn2, 24);
		gt_btn_set_font_family_cn(btn2, 11);
		gt_btn_set_font_family_en(btn2, 41);
		gt_btn_set_font_family_fl(btn2, 53);
		gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
		gt_btn_set_text(btn2, title[SystemSetting.langue][4]);
		gt_btn_set_color_background(btn2, gt_color_hex(0xc0c0c0));
		gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
		gt_btn_set_color_border(btn2, gt_color_hex(0x778899));
		gt_btn_set_border_width(btn2, 4);
		gt_btn_set_radius(btn2, 4);
		gt_obj_add_event_cb(btn2, purge, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	}

	/*对话框外框*/
	/** rect8 */
	rect8 = gt_rect_create(UiSpeedMode);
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
	/** lab3 */
	lab3 = gt_label_create(UiSpeedMode);
	gt_obj_set_pos(lab3, 130, 110);
	gt_obj_set_size(lab3, 200, 120);
	gt_label_set_font_color(lab3, gt_color_hex(0x000000));
	gt_label_set_font_size(lab3, 24);
	gt_label_set_font_family_en(lab3, 41);
	gt_label_set_font_family_cn(lab3, 11);
	gt_label_set_font_family_fl(lab3, 53);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	gt_obj_set_visible(lab3,GT_INVISIBLE);

	/*对话框确认按键*/
	/** btn6 */
	btn6 = gt_btn_create(UiSpeedMode);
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
	gt_btn_set_radius(btn6, 4);
	gt_obj_add_event_cb(btn6, OK, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	gt_obj_set_visible(btn6,GT_INVISIBLE);

	return UiSpeedMode;
}

