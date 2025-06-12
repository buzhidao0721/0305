#include "ui.h"


/** SeqMode1 */
gt_obj_st * SeqMode1 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * rect1 = NULL;
static gt_obj_st * lab1 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab4 = NULL;
static gt_obj_st * lab5 = NULL;
static gt_obj_st * lab6 = NULL;
static gt_obj_st * lab7 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * lab9 = NULL;
static gt_obj_st * lab10 = NULL;
static gt_obj_st * lab11 = NULL;
static gt_obj_st * lab12 = NULL;
static gt_obj_st * lab13 = NULL;
static gt_obj_st * lab14 = NULL;
static gt_obj_st * lab15 = NULL;
static gt_obj_st * lab16 = NULL;
static gt_obj_st * lab17 = NULL;
static gt_obj_st * lab18 = NULL;
static gt_obj_st * lab19 = NULL;
static gt_obj_st * lab20 = NULL;
static gt_obj_st * lab32 = NULL;
static gt_obj_st * lab33 = NULL;
static gt_obj_st * lab34 = NULL;
static gt_obj_st * lab35 = NULL;
static gt_obj_st * inputNum1 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * btn8 = NULL;

extern SeqMode_Run SeqMode_run;

static char buffer[30];
static uint8_t change;
static int  nowpage=1;


static const char title[5][12][70]={
	"序列模式",
	"流速",
	"待入量",
	"时间",
	"当前序列数",
	"运行",
	"排气",
	"增加",
	"删除",
	"请输入序列1流速",
	"请输入序列1待入量",
	"右边管路有气泡",

	"Sequential Mode",
	"Rate",
	"VTBI",
	"Time",
	"sequence number",
	"Start",
	"Purge",
	"Add",
	"Delete",
	"Please enter Sequence 1 flow rate",
	"Please enter Sequence 1 volume to infuse",
	"Bubbles in the right line",

	"El Modo Secuencial",
	"Tasa",
	"VTBI",
	"Tiempo",
	"Número de Secuencia",
	"Inicio",
	"Purga",
	"Agregar",
	"Eliminar",
	"Por favor, introduzca la tasa de flujo de la Secuencia 1",
	"Por favor, introduzca el volumen a infundir de la Secuencia 1",
	"Burbujas en la tubería derecha",

	"序列模式",
	"流速",
	"待入量",
	"時間",
	"當前序列數:",
	"運行",
	"排氣",
	"增加",
	"刪除",
	"請輸入序列1流速",
	"請輸入序列1待入量",
	"右邊管路有氣泡",

	"Modo sequencial",
	"Taxa",
	"VTBI",
	"Tempo",
	"número sequencial",
	"Inicio",
	"Purga",
	"Adicionar",
	"Deletar",
	"Por favor, insira a taxa de fluxo da Sequência 1",
	"Por favor, insira o volume a infundir da Sequência 1",
	"Bolhas na tubulação direita"

};

static void total_time(void)
{
	SequenMode.time_Second = (SequenMode.S1_Time.hour+SequenMode.S2_Time.hour+SequenMode.S3_Time.hour+SequenMode.S4_Time.hour+SequenMode.S5_Time.hour)*3600+(SequenMode.S1_Time.min+SequenMode.S2_Time.min+SequenMode.S3_Time.min+SequenMode.S4_Time.min+SequenMode.S5_Time.min)*60+\
	(SequenMode.S1_Time.sec+SequenMode.S2_Time.sec+SequenMode.S3_Time.sec+SequenMode.S4_Time.sec+SequenMode.S5_Time.sec);
	SequenMode.Sequen_Time.hour = SequenMode.time_Second / 3600;
	SequenMode.Sequen_Time.min = (SequenMode.time_Second / 60) % 60;
	SequenMode.Sequen_Time.sec = SequenMode.time_Second % 60;
}

static void showpage(unsigned int Surplus)
{
	switch(Surplus)
	{
		case 2:
			gt_obj_set_visible(lab17,GT_INVISIBLE);
			gt_obj_set_visible(lab18,GT_INVISIBLE);
			gt_obj_set_visible(lab19,GT_INVISIBLE);
			gt_obj_set_visible(lab20,GT_INVISIBLE);

			gt_obj_set_visible(btn8,GT_INVISIBLE);

			gt_obj_set_visible(lab32,GT_VISIBLE);
			gt_obj_set_visible(lab33,GT_VISIBLE);
			gt_obj_set_visible(lab34,GT_VISIBLE);

			gt_obj_set_pos(lab32,0,190);
			gt_obj_set_pos(lab33,208,190);
			gt_obj_set_pos(lab34,359,190);

			SequenMode.S3Rate = 0;
			SequenMode.S3VTBI = 0;
			SequenMode.S3_Time.hour = 0;
			SequenMode.S3_Time.min = 0;
			SequenMode.S3_Time.sec = 0;

			SequenMode.SequenVTBI = SequenMode.S1VTBI+SequenMode.S2VTBI;
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.SequenVTBI);
			gt_label_set_text(lab33,buffer);
			total_time();
			snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SequenMode.Sequen_Time.hour,SequenMode.Sequen_Time.min,SequenMode.Sequen_Time.sec);
			gt_label_set_text(lab34,buffer);

			break;
		case 3:
			gt_obj_set_visible(lab17,GT_VISIBLE);
			gt_obj_set_visible(lab18,GT_VISIBLE);
			gt_obj_set_visible(lab19,GT_VISIBLE);
			gt_obj_set_visible(lab20,GT_VISIBLE);

			gt_obj_set_visible(btn8,GT_VISIBLE);

			gt_obj_set_visible(lab32,GT_INVISIBLE);
			gt_obj_set_visible(lab33,GT_INVISIBLE);
			gt_obj_set_visible(lab34,GT_INVISIBLE);

			break;
		case 4:
			gt_obj_set_visible(lab17,GT_VISIBLE);
			gt_obj_set_visible(lab18,GT_VISIBLE);
			gt_obj_set_visible(lab19,GT_VISIBLE);
			gt_obj_set_visible(lab20,GT_VISIBLE);

			gt_obj_set_visible(btn8,GT_VISIBLE);

			gt_obj_set_visible(lab32,GT_INVISIBLE);
			gt_obj_set_visible(lab33,GT_INVISIBLE);
			gt_obj_set_visible(lab34,GT_INVISIBLE);

			break;
		case 5:
			gt_obj_set_visible(lab17,GT_VISIBLE);
			gt_obj_set_visible(lab18,GT_VISIBLE);
			gt_obj_set_visible(lab19,GT_VISIBLE);
			gt_obj_set_visible(lab20,GT_VISIBLE);

			gt_obj_set_visible(btn8,GT_VISIBLE);

			gt_obj_set_visible(lab32,GT_INVISIBLE);
			gt_obj_set_visible(lab33,GT_INVISIBLE);
			gt_obj_set_visible(lab34,GT_INVISIBLE);
			break;
	}
}



static void img1_0_cb(gt_event_st * e) {
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);
	img1 = NULL;
	rect1 = NULL;
	lab1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	lab5 = NULL;
	lab6 = NULL;
	lab7 = NULL;
	lab8 = NULL;
	lab9 = NULL;
	lab10 = NULL;
	lab11 = NULL;
	lab12 = NULL;
	lab13 = NULL;
	lab14 = NULL;
	lab15 = NULL;
	lab16 = NULL;
	lab17 = NULL;
	lab18 = NULL;
	lab19 = NULL;
	lab20 = NULL;
	lab32 = NULL;
	lab33 = NULL;
	lab34 = NULL;
	lab35 = NULL;
	inputNum1 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn6 = NULL;
	btn8 = NULL;

	gt_disp_stack_go_back(1);
}

static void Run(gt_event_st * e) {
	char buffer[20];
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);
	SequenMode.value = gt_input_number_get_value(inputNum1);


	#if 1  //运行前检测
	if(SequenMode.S1Rate==0){
		gt_obj_set_visible(rect1,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		gt_obj_set_visible(lab35,GT_VISIBLE);
		gt_label_set_text(lab35,title[SystemSetting.langue][9]);
		return;
	}
	if(SequenMode.S1VTBI==0){
		gt_obj_set_visible(rect1,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		gt_obj_set_visible(lab35,GT_VISIBLE);
		gt_label_set_text(lab35,title[SystemSetting.langue][10]);
	}

	else if(sensorpack.BubbleStatus == Bubble_TRUE)
	{
		gt_obj_set_visible(rect1,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		gt_obj_set_visible(lab35,GT_VISIBLE);
		gt_label_set_text(lab35,title[SystemSetting.langue][11]);
		return;
	}
	else
	{
		;
	}
	#endif
	img1 = NULL;
	rect1 = NULL;
	lab1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	lab5 = NULL;
	lab6 = NULL;
	lab7 = NULL;
	lab8 = NULL;
	lab9 = NULL;
	lab10 = NULL;
	lab11 = NULL;
	lab12 = NULL;
	lab13 = NULL;
	lab14 = NULL;
	lab15 = NULL;
	lab16 = NULL;
	lab17 = NULL;
	lab18 = NULL;
	lab19 = NULL;
	lab20 = NULL;
	lab32 = NULL;
	lab33 = NULL;
	lab34 = NULL;
	lab35 = NULL;
	inputNum1 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn6 = NULL;
	btn8 = NULL;
	SeqMode_run.title = (char*)&title[SystemSetting.langue][0];
	SeqMode_run.value = &SequenMode.value;
	SeqMode_run.quantity = &SequenMode.SequenVTBI;
	SeqMode_run.quantity1 = &SequenMode.S1VTBI;
	SeqMode_run.quantity2 = &SequenMode.S2VTBI;
	SeqMode_run.quantity3 = &SequenMode.S3VTBI;
	SeqMode_run.quantity4 = &SequenMode.S4VTBI;
	SeqMode_run.quantity5 = &SequenMode.S5VTBI;
	SeqMode_run.speed1 = &SequenMode.S1Rate;
	SeqMode_run.speed2 = &SequenMode.S2Rate;
	SeqMode_run.speed3 = &SequenMode.S3Rate;
	SeqMode_run.speed4 = &SequenMode.S4Rate;
	SeqMode_run.speed5 = &SequenMode.S5Rate;
	SeqMode_run.time1 = &SequenMode.S1_Time;
	SeqMode_run.time2 = &SequenMode.S2_Time;
	SeqMode_run.time3 = &SequenMode.S3_Time;
	SeqMode_run.time4 = &SequenMode.S4_Time;
	SeqMode_run.time5 = &SequenMode.S5_Time;
	SeqMode_run.time = &SequenMode.Sequen_Time;
	SeqMode_run.init_func_cb = gt_init_SeqMode1;
	press_Data.Pressure_newAD0 = sensorpack.DownPressure;
	WriteSeqModeMessageToFlash();
	gt_disp_stack_load_scr_anim(GT_SCR_ID_98, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


static void OK(gt_event_st * e) {

	gt_obj_set_visible(rect1,GT_INVISIBLE);
	gt_obj_set_visible(btn6,GT_INVISIBLE);
	gt_obj_set_visible(lab35,GT_INVISIBLE);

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
		Run(NULL);
	}
}


//下一页
static void Page_Down(gt_event_st * e) {
	img1 = NULL;
	rect1 = NULL;
	lab1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	lab5 = NULL;
	lab6 = NULL;
	lab7 = NULL;
	lab8 = NULL;
	lab9 = NULL;
	lab10 = NULL;
	lab11 = NULL;
	lab12 = NULL;
	lab13 = NULL;
	lab14 = NULL;
	lab15 = NULL;
	lab16 = NULL;
	lab17 = NULL;
	lab18 = NULL;
	lab19 = NULL;
	lab20 = NULL;
	lab32 = NULL;
	lab33 = NULL;
	lab34 = NULL;
	lab35 = NULL;
	inputNum1 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn6 = NULL;
	btn8 = NULL;

	gt_disp_stack_load_scr_anim(GT_SCR_ID_18, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void purge(gt_event_st * e) {
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);

	gt_disp_stack_load_scr_anim(GT_SCR_ID_85, GT_SCR_ANIM_TYPE_NONE, 50, 0, true);
}

static void Add(gt_event_st * e) {
	gt_input_number_increase(inputNum1);
	SequenMode.value = gt_input_number_get_value(inputNum1);
	showpage(SequenMode.value);
}

static void Del(gt_event_st * e) {
	gt_input_number_decrease(inputNum1);
	SequenMode.value = gt_input_number_get_value(inputNum1);
	showpage(SequenMode.value);
}

static void SpeedChange(gt_event_st * e) {
	uint8_t temp;
	temp = atoi(e->user_data);
	change = temp;
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);
	strcpy(keyboardf.title,title[SystemSetting.langue][1]);
	keyboardf.data = &SequenMode.Rate;
	limit.toplimit=SystemMaintain.MaxSpeed;
	limit.lowerlimit = 0.01;
	keyboardf.id=22;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void ChangeQuantity(gt_event_st * e) {
	uint8_t temp;
	temp= atoi(e->user_data);
	change = temp;
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);

	strcpy(keyboardf.title,title[SystemSetting.langue][2]);
	keyboardf.data = &SequenMode.VTBI;
	limit.toplimit = 9999.99;
	limit.lowerlimit = 0.01;
	keyboardf.id=23;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_81, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}


static void EventUpdata(gt_event_st * e)
{
	char buffer[50];
	if(atoi(e->param) == 22)  //修改完速度出来的
	{

		//更新速度显示
		switch(change)
		{
			case 1:
			SequenMode.S1Rate = SequenMode.Rate;
			UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S1Rate,&SequenMode.S1VTBI,&SequenMode.S1_Time);
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S1Rate);
			gt_label_set_text(lab10, buffer);
			break;
			case 2:
			SequenMode.S2Rate = SequenMode.Rate;
			UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S2Rate,&SequenMode.S2VTBI,&SequenMode.S2_Time);
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S2Rate);
			gt_label_set_text(lab14, buffer);
			break;
			case 3:
			break;
			case 4:
			break;
			case 5:
			break;
		}//修改速度后更新时间
		switch(change)
		{
			case 1:
			if(SequenMode.S1VTBI!=0.0 && SequenMode.S1Rate!=0.0)
			{
				if(SequenMode.S1_Time.hour>99)
				{
					SequenMode.S1_Time.hour=100;
					SequenMode.S1_Time.min=0;
					SequenMode.S1_Time.sec=0;
					snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
				}
				else
					snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d", SequenMode.S1_Time.hour, SequenMode.S1_Time.min, SequenMode.S1_Time.sec);
			}
			else
				snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
			gt_label_set_text(lab12,buffer);
			break;
			case 2:
			if(SequenMode.S2VTBI!=0.0 && SequenMode.S2Rate!=0.0)
			{
				if(SequenMode.S2_Time.hour>99)
				{
					SequenMode.S2_Time.hour=100;
					SequenMode.S2_Time.min=0;
					SequenMode.S2_Time.sec=0;
					snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
				}
				else
				snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d", SequenMode.S2_Time.hour, SequenMode.S2_Time.min, SequenMode.S2_Time.sec);
			}
			else
				snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
			gt_label_set_text(lab16,buffer);
			break;
			case 3:
			if(SequenMode.S3VTBI!=0.0 && SequenMode.S3Rate!=0.0)
			{
				if(SequenMode.S3_Time.hour>99)
				{
					SequenMode.S3_Time.hour=100;
					SequenMode.S3_Time.min=0;
					SequenMode.S3_Time.sec=0;
					snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
				}
				else
				snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d", SequenMode.S3_Time.hour, SequenMode.S3_Time.min, SequenMode.S3_Time.sec);
			}
			else
				snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
			gt_label_set_text(lab20,buffer);
			break;
			case 4:
			break;
			case 5:
			break;
		}

		total_time();
		if(SequenMode.Sequen_Time.hour>99)
		{
			SequenMode.Sequen_Time.hour=100;
			SequenMode.Sequen_Time.min=0;
			SequenMode.Sequen_Time.sec=0;
			snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
		}
		snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SequenMode.Sequen_Time.hour,SequenMode.Sequen_Time.min,SequenMode.Sequen_Time.sec);

			gt_label_set_text(lab34,buffer);

	}
	if(atoi(e->param) == 23)  //修改完待入量出来的
	{
		SequenMode.value = gt_input_number_get_value(inputNum1);
		//更新待入量
		switch(change)
		{
			case 1:
			SequenMode.S1VTBI = SequenMode.VTBI;
			UpdateSeqModeTheDisplay(CHANGE_QUAN,&SequenMode.S1Rate,&SequenMode.S1VTBI,&SequenMode.S1_Time);
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S1VTBI);
			gt_label_set_text(lab11, buffer);
			break;
			case 2:
			SequenMode.S2VTBI = SequenMode.VTBI;
			UpdateSeqModeTheDisplay(CHANGE_QUAN,&SequenMode.S2Rate,&SequenMode.S2VTBI,&SequenMode.S2_Time);
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S2VTBI);
			gt_label_set_text(lab15, buffer);
			break;
			case 3:
			SequenMode.S3VTBI = SequenMode.VTBI;
			UpdateSeqModeTheDisplay(CHANGE_QUAN,&SequenMode.S3Rate,&SequenMode.S3VTBI,&SequenMode.S3_Time);
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S3VTBI);
			gt_label_set_text(lab19, buffer);
			break;
			case 4:
			break;
			case 5:
			break;
		}
		SequenMode.SequenVTBI = SequenMode.S1VTBI+SequenMode.S2VTBI+SequenMode.S3VTBI+SequenMode.S4VTBI+SequenMode.S5VTBI;
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.SequenVTBI);

			gt_label_set_text(lab33,buffer);

		switch(change)
		{
			case 1:
			if(SequenMode.S1VTBI!=0.0 && SequenMode.S1Rate!=0.0)
			{
				if(SequenMode.S1_Time.hour>99)
				{
					SequenMode.S1_Time.hour=100;
					SequenMode.S1_Time.min=0;
					SequenMode.S1_Time.sec=0;
					snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
				}
				else
					snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d", SequenMode.S1_Time.hour, SequenMode.S1_Time.min, SequenMode.S1_Time.sec);
			}
			else
				snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
			gt_label_set_text(lab12,buffer);
			break;
			case 2:
			if(SequenMode.S2VTBI!=0.0 && SequenMode.S2Rate!=0.0)
			{
				if(SequenMode.S2_Time.hour>99)
				{
					SequenMode.S2_Time.hour=100;
					SequenMode.S2_Time.min=0;
					SequenMode.S2_Time.sec=0;
					snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
				}
				else
				snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d", SequenMode.S2_Time.hour, SequenMode.S2_Time.min, SequenMode.S2_Time.sec);
			}
			else
				snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
			gt_label_set_text(lab16,buffer);
			break;
			case 3:
			if(SequenMode.S3VTBI!=0.0 && SequenMode.S3Rate!=0.0)
			{
				if(SequenMode.S3_Time.hour>99)
				{
					SequenMode.S3_Time.hour=100;
					SequenMode.S3_Time.min=0;
					SequenMode.S3_Time.sec=0;
					snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
				}
				else
				snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d", SequenMode.S3_Time.hour, SequenMode.S3_Time.min, SequenMode.S3_Time.sec);
			}
			else
				snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
			gt_label_set_text(lab20,buffer);
			break;
			case 4:
			break;
			case 5:
			break;
		}

		total_time();
		if(SequenMode.Sequen_Time.hour>99)
		{
			SequenMode.Sequen_Time.hour=100;
			SequenMode.Sequen_Time.min=0;
			SequenMode.Sequen_Time.sec=0;
			snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
		}
		else
			snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SequenMode.Sequen_Time.hour,SequenMode.Sequen_Time.min,SequenMode.Sequen_Time.sec);

			gt_label_set_text(lab34,buffer);

	}
}


gt_obj_st * gt_init_SeqMode1(void)
{
	img1 = NULL;
	rect1 = NULL;
	lab1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	lab5 = NULL;
	lab6 = NULL;
	lab7 = NULL;
	lab8 = NULL;
	lab11 = NULL;
	lab12 = NULL;
	lab13 = NULL;
	lab14 = NULL;
	lab15 = NULL;
	lab16 = NULL;
	lab17 = NULL;
	lab18 = NULL;
	lab19 = NULL;
	lab20 = NULL;
	lab32 = NULL;
	lab33 = NULL;
	lab34 = NULL;
	lab35 = NULL;
	inputNum1 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn6 = NULL;
	btn8 = NULL;
	SeqMode1 =  gt_obj_create(NULL);
	my_set_obj_title(SeqMode1,title[SystemSetting.langue][0]);
	gt_obj_add_event_cb(SeqMode1,EventUpdata,MY_EVENT_UPDATA,NULL);
	gt_obj_add_event_cb(SeqMode1,one_sec_timer,MY_ONE_SECONDS_TIME,NULL);
	gt_screen_set_bgcolor(SeqMode1, gt_color_hex(0x000000));


	lab9 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab9, 0, 100);
	gt_obj_set_size(lab9, 40, 35);
	gt_label_set_font_color(lab9, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab9, 24);
	gt_label_set_font_family_en(lab9, 41);
	gt_label_set_font_family_cn(lab9, 11);
	gt_label_set_font_family_fl(lab9, 53);
	gt_label_set_font_align(lab9, GT_ALIGN_LEFT);
	gt_label_set_text(lab9, "S1");

	/** lab10 */
	lab10 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab10, 56, 100);
	gt_obj_set_size(lab10, 120, 35);
	gt_label_set_font_color(lab10, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab10, 24);
	gt_label_set_font_family_en(lab10, 41);
	gt_label_set_font_family_cn(lab10, 11);
	gt_label_set_font_family_fl(lab10, 53);
	gt_label_set_font_align(lab10, GT_ALIGN_CENTER_MID);
	if(SequenMode.S1Rate)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S1Rate);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab10, buffer);
	gt_obj_add_event_cb(lab10, SpeedChange, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	/** lab11 */
	lab11 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab11, 208, 100);
	gt_obj_set_size(lab11, 120, 35);
	gt_label_set_font_color(lab11, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab11, 24);
	gt_label_set_font_family_en(lab11, 41);
	gt_label_set_font_family_cn(lab11, 11);
	gt_label_set_font_family_fl(lab11, 53);
	gt_label_set_font_align(lab11, GT_ALIGN_CENTER_MID);
	if(SequenMode.S1VTBI)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S1VTBI);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab11,buffer);
	gt_obj_add_event_cb(lab11, ChangeQuantity, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	/** lab12 */
	lab12 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab12, 359, 100);
	gt_obj_set_size(lab12, 120, 35);
	gt_label_set_font_color(lab12, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab12, 24);
	gt_label_set_font_family_en(lab12, 41);
	gt_label_set_font_family_cn(lab12, 11);
	gt_label_set_font_family_fl(lab12, 53);
	gt_label_set_font_align(lab12, GT_ALIGN_CENTER_MID);
	if(SequenMode.S1VTBI)
		snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SequenMode.S1_Time.hour, SequenMode.S1_Time.min, SequenMode.S1_Time.sec);
	else
		snprintf(buffer,sizeof(buffer),"--:--:--");
	gt_label_set_text(lab12,buffer);

	/** lab13 */
	lab13 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab13, 0, 145);
	gt_obj_set_size(lab13, 40, 35);
	gt_label_set_font_color(lab13, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab13, 24);
	gt_label_set_font_family_en(lab13, 41);
	gt_label_set_font_family_cn(lab13, 11);
	gt_label_set_font_family_fl(lab13, 53);
	gt_label_set_font_align(lab13, GT_ALIGN_LEFT);
	gt_label_set_text(lab13, "S2");

	/** lab14 */
	lab14 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab14, 56, 145);
	gt_obj_set_size(lab14, 120, 35);
	gt_label_set_font_color(lab14, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab14, 24);
	gt_label_set_font_family_en(lab14, 41);
	gt_label_set_font_family_cn(lab14, 11);
	gt_label_set_font_family_fl(lab14, 53);
	gt_label_set_font_align(lab14, GT_ALIGN_CENTER_MID);
	if(SequenMode.S2Rate)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S2Rate);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab14, buffer);
	gt_obj_add_event_cb(lab14, SpeedChange, GT_EVENT_TYPE_INPUT_RELEASED, "2");

	/** lab15 */
	lab15 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab15, 208, 145);
	gt_obj_set_size(lab15, 120, 35);
	gt_label_set_font_color(lab15, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab15, 24);
	gt_label_set_font_family_en(lab15, 41);
	gt_label_set_font_family_cn(lab15, 11);
	gt_label_set_font_family_fl(lab15, 53);
	gt_label_set_font_align(lab15, GT_ALIGN_CENTER_MID);
	if(SequenMode.S2VTBI)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S2VTBI);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab15,buffer);
	gt_obj_add_event_cb(lab15, ChangeQuantity, GT_EVENT_TYPE_INPUT_RELEASED, "2");

	/** lab16 */
	lab16 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab16, 359, 145);
	gt_obj_set_size(lab16, 120, 35);
	gt_label_set_font_color(lab16, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab16, 24);
	gt_label_set_font_family_en(lab16, 41);
	gt_label_set_font_family_cn(lab16, 11);
	gt_label_set_font_family_fl(lab16, 53);
	gt_label_set_font_align(lab16, GT_ALIGN_CENTER_MID);
	if(SequenMode.S2VTBI)
		snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SequenMode.S2_Time.hour, SequenMode.S2_Time.min, SequenMode.S2_Time.sec);
	else
		snprintf(buffer,sizeof(buffer),"--:--:--");
	gt_label_set_text(lab16, buffer);

	/** lab17 */
	lab17 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab17, 0, 190);
	gt_obj_set_size(lab17, 40, 35);
	gt_label_set_font_color(lab17, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab17, 24);
	gt_label_set_font_family_en(lab17, 41);
	gt_label_set_font_family_cn(lab17, 11);
	gt_label_set_font_family_fl(lab17, 53);
	gt_label_set_font_align(lab17, GT_ALIGN_LEFT);
	gt_label_set_text(lab17, "S3");

	/** lab18 */
	lab18 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab18, 56, 190);
	gt_obj_set_size(lab18, 120, 35);
	gt_label_set_font_color(lab18, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab18, 24);
	gt_label_set_font_family_en(lab18, 41);
	gt_label_set_font_family_cn(lab18, 11);
	gt_label_set_font_family_fl(lab18, 53);
	gt_label_set_font_align(lab18, GT_ALIGN_CENTER_MID);
	if(SequenMode.S3Rate)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S3Rate);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab18, buffer);
	gt_obj_add_event_cb(lab18, SpeedChange, GT_EVENT_TYPE_INPUT_RELEASED, "3");

	/** lab19 */
	lab19 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab19, 208, 190);
	gt_obj_set_size(lab19, 120, 35);
	gt_label_set_font_color(lab19, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab19, 24);
	gt_label_set_font_family_en(lab19, 41);
	gt_label_set_font_family_cn(lab19, 11);
	gt_label_set_font_family_fl(lab19, 53);
	gt_label_set_font_align(lab19, GT_ALIGN_CENTER_MID);
	if(SequenMode.S3VTBI)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S3VTBI);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab19,buffer);
	gt_obj_add_event_cb(lab19, ChangeQuantity, GT_EVENT_TYPE_INPUT_RELEASED, "3");

	/** lab20 */
	lab20 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab20, 359, 190);
	gt_obj_set_size(lab20, 120, 35);
	gt_label_set_font_color(lab20, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab20, 24);
	gt_label_set_font_family_en(lab20, 41);
	gt_label_set_font_family_cn(lab20, 11);
	gt_label_set_font_family_fl(lab20, 53);
	gt_label_set_font_align(lab20, GT_ALIGN_CENTER_MID);
	if(SequenMode.S3VTBI)
		snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SequenMode.S3_Time.hour, SequenMode.S3_Time.min, SequenMode.S3_Time.sec);
	else
		snprintf(buffer,sizeof(buffer),"--:--:--");
	gt_label_set_text(lab20, buffer);

	/** lab32 */
	lab32 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab32, 0, 190);
	gt_obj_set_size(lab32, 40, 35);
	gt_label_set_font_color(lab32, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab32, 24);
	gt_label_set_font_family_en(lab32, 41);
	gt_label_set_font_family_cn(lab32, 11);
	gt_label_set_font_family_fl(lab32, 53);
	gt_label_set_font_align(lab32, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab32, "∑");

	/** lab33 */
	lab33 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab33, 208, 190);
	gt_obj_set_size(lab33, 120, 35);
	gt_label_set_font_color(lab33, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab33, 24);
	gt_label_set_font_family_en(lab33, 41);
	gt_label_set_font_family_cn(lab33, 11);
	gt_label_set_font_family_fl(lab33, 53);
	gt_label_set_font_align(lab33, GT_ALIGN_CENTER_MID);
	if(SequenMode.SequenVTBI)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.SequenVTBI);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab33, buffer);

	/** lab34 */
	lab34 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab34, 359, 190);
	gt_obj_set_size(lab34, 120, 35);
	gt_label_set_font_color(lab34, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab34, 24);
	gt_label_set_font_family_en(lab34, 41);
	gt_label_set_font_family_cn(lab34, 11);
	gt_label_set_font_family_fl(lab34, 53);
	gt_label_set_font_align(lab34, GT_ALIGN_CENTER_MID);
	if(SequenMode.SequenVTBI)
		snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SequenMode.Sequen_Time.hour,SequenMode.Sequen_Time. min,SequenMode.Sequen_Time.sec);
	else
		snprintf(buffer,sizeof(buffer),"--:--:--");
	gt_label_set_text(lab34, buffer);

	/** btn8 */
	btn8 = gt_btn_create(SeqMode1);
	gt_obj_set_pos(btn8, 415, 255);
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
	gt_obj_add_event_cb(btn8, Page_Down, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S1Rate,&SequenMode.S1VTBI,&SequenMode.S1_Time);
	UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S2Rate,&SequenMode.S2VTBI,&SequenMode.S2_Time);
	UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S3Rate,&SequenMode.S3VTBI,&SequenMode.S3_Time);
	UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S4Rate,&SequenMode.S4VTBI,&SequenMode.S4_Time);
	UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S5Rate,&SequenMode.S5VTBI,&SequenMode.S5_Time);
	UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.Rate,&SequenMode.VTBI,&SequenMode.Time);

	/** img1 */
	img1 = gt_img_create(SeqMode1);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 80, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab18 */
	lab1 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab1, 100, 227);
	gt_obj_set_size(lab1, 260, 25);
	gt_label_set_font_color(lab1, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab1, 16);
	gt_label_set_font_family_cn(lab1, 9);
	gt_label_set_font_family_en(lab1, 39);
	gt_label_set_font_family_fl(lab1, 50);
	gt_label_set_font_align(lab1, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab1, title[SystemSetting.langue][4]);

	/** lab2 */
	lab2 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab2, 0, 60);
	gt_obj_set_size(lab2, 37, 35);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 24);
	gt_label_set_font_family_en(lab2, 41);
	gt_label_set_font_family_cn(lab2, 11);
	gt_label_set_font_family_fl(lab2, 53);
	gt_label_set_font_align(lab2, GT_ALIGN_LEFT);
	gt_label_set_text(lab2, "ID");

	/** lab3 */
	lab3 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab3, 54, 55);
	gt_obj_set_size(lab3, 70, 35);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 24);
	gt_label_set_font_family_cn(lab3, 11);
	gt_label_set_font_family_en(lab3, 41);
	gt_label_set_font_family_fl(lab3, 53);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab3, title[SystemSetting.langue][1]);

	/** lab4 */
	lab4 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab4, 205, 55);
	gt_obj_set_size(lab4, 100, 35);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 24);
	gt_label_set_font_family_cn(lab4, 11);
	gt_label_set_font_family_en(lab4, 41);
	gt_label_set_font_family_fl(lab4, 53);
	gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab4,title[SystemSetting.langue][2]);

	/** lab5 */
	lab5 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab5, 351, 55);
	gt_obj_set_size(lab5, 70, 35);
	gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab5, 24);
	gt_label_set_font_family_cn(lab5, 11);
	gt_label_set_font_family_en(lab5, 41);
	gt_label_set_font_family_fl(lab5, 53);
	gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab5,title[SystemSetting.langue][3]);

	/** inputNum1 */
	inputNum1 = gt_input_number_create(SeqMode1);
	gt_obj_set_pos(inputNum1, 345, 226);
	gt_obj_set_size(inputNum1, 35, 24);
	gt_input_number_set_font_color(inputNum1, gt_color_hex(0xffffff));
	gt_input_number_set_font_size(inputNum1, 16);
	gt_input_number_set_font_family_en(inputNum1,38);
	gt_input_number_set_font_align(inputNum1, GT_ALIGN_CENTER_MID);
	gt_input_number_set_value(inputNum1, SequenMode.value);
	gt_input_number_set_step(inputNum1, 1);
	gt_input_number_set_min(inputNum1, 2);
	gt_input_number_set_max(inputNum1, 5);
	gt_input_number_set_fill_zero_front(inputNum1, false);
	gt_input_number_set_display_integer_length(inputNum1, 2);
	gt_input_number_set_display_decimal_length(inputNum1, 0);


	/** btn1 */
	btn1 = gt_btn_create(SeqMode1);
	gt_obj_set_pos(btn1, 76, 260);
	gt_obj_set_size(btn1, 80, 60);
	gt_btn_set_font_color(btn1, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn1, 24);
	gt_btn_set_font_family_cn(btn1, 11);
	gt_btn_set_font_family_en(btn1, 41);
	gt_btn_set_font_family_fl(btn1, 53);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, title[SystemSetting.langue][5]);
	gt_btn_set_color_background(btn1, gt_color_hex(0x00ff00));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1, gt_color_hex(0x228B22));
	gt_btn_set_border_width(btn1, 4);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, Run, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn2 */
	btn2 = gt_btn_create(SeqMode1);
	gt_obj_set_pos(btn2, 161, 260);
	gt_obj_set_size(btn2, 80, 60);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 24);
	gt_btn_set_font_family_cn(btn2, 11);
	gt_btn_set_font_family_en(btn2, 41);
	gt_btn_set_font_family_fl(btn2, 53);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, title[SystemSetting.langue][6]);
	gt_btn_set_color_background(btn2, gt_color_hex(0xc0c0c0));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn2, 4);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, purge, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn3 */
	btn3 = gt_btn_create(SeqMode1);
	gt_obj_set_pos(btn3, 246, 260);
	gt_obj_set_size(btn3, 80, 60);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn3, 24);
	gt_btn_set_font_family_cn(btn3, 11);
	gt_btn_set_font_family_en(btn3, 41);
	gt_btn_set_font_family_fl(btn3, 53);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, title[SystemSetting.langue][7]);
	gt_btn_set_color_background(btn3, gt_color_hex(0xc0c0c0));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn3, 4);
	gt_btn_set_radius(btn3, 4);
	gt_obj_add_event_cb(btn3, Add, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn4 */
	btn4 = gt_btn_create(SeqMode1);
	gt_obj_set_pos(btn4, 331, 260);
	gt_obj_set_size(btn4, 80, 60);
	gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn4, 24);
	gt_btn_set_font_family_cn(btn4, 11);
	gt_btn_set_font_family_en(btn4, 41);
	gt_btn_set_font_family_fl(btn4, 53);
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4,title[SystemSetting.langue][8]);
	gt_btn_set_color_background(btn4, gt_color_hex(0xc0c0c0));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn4, 4);
	gt_btn_set_radius(btn4, 4);
	gt_obj_add_event_cb(btn4, Del, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab19 */
	lab6 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab6, 115, 55);
	gt_obj_set_size(lab6, 70, 35);
	gt_label_set_font_color(lab6, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab6, 24);
	gt_label_set_font_family_cn(lab6, 11);
	gt_label_set_font_family_en(lab6, 41);
	gt_label_set_font_family_fl(lab6, 53);
	gt_label_set_font_align(lab6, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab6, "mL/h");

	/** lab20 */
	lab7 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab7, 294, 55);
	gt_obj_set_size(lab7, 40, 35);
	gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab7, 24);
	gt_label_set_font_family_cn(lab7, 11);
	gt_label_set_font_family_en(lab7, 41);
	gt_label_set_font_family_fl(lab7, 53);
	gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab7, "mL");

	/** lab21 */
	lab8 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab8, 410, 55);
	gt_obj_set_size(lab8, 70, 35);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 16);
	gt_label_set_font_family_cn(lab8, 9);
	gt_label_set_font_family_en(lab8, 39);
	gt_label_set_font_family_fl(lab8, 50);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab8, "hh:mm:ss");


	/*对话框外框*/
	/** rect1 */
	rect1 = gt_rect_create(SeqMode1);
	gt_obj_set_pos(rect1, 130, 110);
	gt_obj_set_size(rect1, 220, 130);
	gt_rect_set_radius(rect1, 0);
	gt_rect_set_bg_color(rect1, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect1, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect1, 1);
	gt_rect_set_border(rect1, 0);
	my_rect_set_feedback(rect1,false);
	gt_obj_set_visible(rect1,GT_INVISIBLE);

	/*对话框文本*/
	/** lab35 */
	lab35 = gt_label_create(SeqMode1);
	gt_obj_set_pos(lab35, 130, 110);
	gt_obj_set_size(lab35, 200, 120);
	gt_label_set_font_color(lab35, gt_color_hex(0x000000));
	gt_label_set_font_size(lab35, 24);
	gt_label_set_font_family_en(lab35, 41);
	gt_label_set_font_family_cn(lab35, 11);
	gt_label_set_font_family_fl(lab35, 53);
	gt_label_set_font_align(lab35, GT_ALIGN_CENTER_MID);
	gt_obj_set_visible(lab35,GT_INVISIBLE);

	/*对话框确认按键*/
	/** btn6 */
	btn6 = gt_btn_create(SeqMode1);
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


	SequenMode.value = gt_input_number_get_value(inputNum1);


	showpage(SequenMode.value);

	return SeqMode1;
}

