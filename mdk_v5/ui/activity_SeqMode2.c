#include "ui.h"


/** SeqMode2 */
gt_obj_st * SeqMode2 = NULL;
static gt_obj_st * SeqMode_1 = NULL;
static gt_obj_st * SeqMode_2 = NULL;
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
static gt_obj_st * lab21 = NULL;
static gt_obj_st * lab22 = NULL;
static gt_obj_st * lab23 = NULL;
static gt_obj_st * lab24 = NULL;
static gt_obj_st * lab25 = NULL;
static gt_obj_st * lab26 = NULL;
static gt_obj_st * lab27 = NULL;
static gt_obj_st * lab28 = NULL;
static gt_obj_st * lab29 = NULL;
static gt_obj_st * lab30 = NULL;
static gt_obj_st * lab31 = NULL;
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
static gt_obj_st * btn7 = NULL;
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

			break;
		case 3:
			gt_obj_set_visible(lab17,GT_VISIBLE);
			gt_obj_set_visible(lab18,GT_VISIBLE);
			gt_obj_set_visible(lab19,GT_VISIBLE);
			gt_obj_set_visible(lab20,GT_VISIBLE);

			gt_obj_set_visible(lab21,GT_INVISIBLE);
			gt_obj_set_visible(lab22,GT_INVISIBLE);
			gt_obj_set_visible(lab23,GT_INVISIBLE);
			gt_obj_set_visible(lab24,GT_INVISIBLE);

			gt_obj_set_visible(lab25,GT_INVISIBLE);
			gt_obj_set_visible(lab26,GT_INVISIBLE);
			gt_obj_set_visible(lab27,GT_INVISIBLE);
			gt_obj_set_visible(lab28,GT_INVISIBLE);

			gt_obj_set_visible(btn7,GT_VISIBLE);
			gt_obj_set_visible(btn8,GT_VISIBLE);

			gt_obj_set_visible(lab32,GT_INVISIBLE);
			gt_obj_set_visible(lab33,GT_INVISIBLE);
			gt_obj_set_visible(lab34,GT_INVISIBLE);

			gt_obj_set_pos(lab29,0,100);
			gt_obj_set_pos(lab30,208,100);
			gt_obj_set_pos(lab31,359,100);

			SequenMode.S4Rate = 0;
			SequenMode.S4VTBI = 0;
			SequenMode.S4_Time.hour = 0;
			SequenMode.S4_Time.min = 0;
			SequenMode.S4_Time.sec = 0;

			SequenMode.SequenVTBI = SequenMode.S1VTBI+SequenMode.S2VTBI+SequenMode.S3VTBI;
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.SequenVTBI);
			gt_label_set_text(lab30,buffer);
			total_time();
			snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SequenMode.Sequen_Time.hour,SequenMode.Sequen_Time.min,SequenMode.Sequen_Time.sec);
			gt_label_set_text(lab31,buffer);

			break;
		case 4:

			gt_obj_set_visible(lab21,GT_VISIBLE);
			gt_obj_set_visible(lab22,GT_VISIBLE);
			gt_obj_set_visible(lab23,GT_VISIBLE);
			gt_obj_set_visible(lab24,GT_VISIBLE);

			gt_obj_set_visible(lab25,GT_INVISIBLE);
			gt_obj_set_visible(lab26,GT_INVISIBLE);
			gt_obj_set_visible(lab27,GT_INVISIBLE);
			gt_obj_set_visible(lab28,GT_INVISIBLE);

			gt_obj_set_visible(btn7,GT_VISIBLE);
			gt_obj_set_visible(btn8,GT_VISIBLE);

			gt_obj_set_visible(lab32,GT_INVISIBLE);
			gt_obj_set_visible(lab33,GT_INVISIBLE);
			gt_obj_set_visible(lab34,GT_INVISIBLE);

			gt_obj_set_pos(lab29,0,145);
			gt_obj_set_pos(lab30,208,145);
			gt_obj_set_pos(lab31,359,145);

			SequenMode.S5Rate = 0;
			SequenMode.S5VTBI = 0;
			SequenMode.S5_Time.hour = 0;
			SequenMode.S5_Time.min = 0;
			SequenMode.S5_Time.sec = 0;

			SequenMode.SequenVTBI = SequenMode.S1VTBI+SequenMode.S2VTBI+SequenMode.S3VTBI+SequenMode.S4VTBI;
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.SequenVTBI);
			gt_label_set_text(lab30,buffer);
			total_time();
			snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SequenMode.Sequen_Time.hour,SequenMode.Sequen_Time.min,SequenMode.Sequen_Time.sec);
			gt_label_set_text(lab31,buffer);

			break;
		case 5:
			gt_obj_set_visible(lab25,GT_VISIBLE);
			gt_obj_set_visible(lab26,GT_VISIBLE);
			gt_obj_set_visible(lab27,GT_VISIBLE);
			gt_obj_set_visible(lab28,GT_VISIBLE);

			gt_obj_set_visible(btn8,GT_VISIBLE);
			gt_obj_set_visible(btn7,GT_VISIBLE);

			gt_obj_set_visible(lab32,GT_INVISIBLE);
			gt_obj_set_visible(lab33,GT_INVISIBLE);
			gt_obj_set_visible(lab34,GT_INVISIBLE);

			gt_obj_set_pos(lab29,0,190);
			gt_obj_set_pos(lab30,208,190);
			gt_obj_set_pos(lab31,359,190);

			SequenMode.SequenVTBI = SequenMode.S1VTBI+SequenMode.S2VTBI+SequenMode.S3VTBI+SequenMode.S4VTBI+SequenMode.S5VTBI;
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.SequenVTBI);
			gt_label_set_text(lab30,buffer);
			total_time();
			snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SequenMode.Sequen_Time.hour,SequenMode.Sequen_Time.min,SequenMode.Sequen_Time.sec);
			gt_label_set_text(lab31,buffer);
			break;
	}
}



static void img1_0_cb(gt_event_st * e) {
	SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
	ClearAlarm(ALARM_NO_OPERATION);

	lab5 = NULL;
	lab10 = NULL;
	lab7 = NULL;
	img1 = NULL;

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
	SeqMode_run.init_func_cb = gt_init_SeqMode2;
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


//上一页
static void Page_Up(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_9, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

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
	if(SequenMode.value == 2)
	{
		gt_disp_stack_load_scr_anim(GT_SCR_ID_9, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
	}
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
			break;
			case 2:
			break;
			case 3:
			break;
			case 4:
			SequenMode.S4Rate = SequenMode.Rate;
			UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S4Rate,&SequenMode.S4VTBI,&SequenMode.S4_Time);
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S4Rate);
			gt_label_set_text(lab22, buffer);
			break;
			case 5:
			SequenMode.S5Rate = SequenMode.Rate;
			UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S5Rate,&SequenMode.S5VTBI,&SequenMode.S5_Time);
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S5Rate);
			gt_label_set_text(lab26, buffer);
			break;
		}//修改速度后更新时间
		switch(change)
		{
			case 1:
			break;
			case 2:
			break;
			case 3:
			break;
			case 4:
			if(SequenMode.S4VTBI!=0.0 && SequenMode.S4Rate!=0.0)
			{
				if(SequenMode.S4_Time.hour>99)
				{
					SequenMode.S4_Time.hour=100;
					SequenMode.S4_Time.min=0;
					SequenMode.S4_Time.sec=0;
					snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
				}
				else
				snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d", SequenMode.S4_Time.hour, SequenMode.S4_Time.min, SequenMode.S4_Time.sec);
			}
			else
				snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
			gt_label_set_text(lab24,buffer);
			break;
			case 5:
			if(SequenMode.S5VTBI!=0.0 && SequenMode.S5Rate!=0.0)
			{
				if(SequenMode.S5_Time.hour>99)
				{
					SequenMode.S5_Time.hour=100;
					SequenMode.S5_Time.min=0;
					SequenMode.S5_Time.sec=0;
					snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
				}
				else
				snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d", SequenMode.S5_Time.hour, SequenMode.S5_Time.min, SequenMode.S5_Time.sec);
			}
			else
				snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
			gt_label_set_text(lab28,buffer);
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
		if(SequenMode.value == 2)
			gt_label_set_text(lab34,buffer);
		else
			gt_label_set_text(lab31,buffer);
	}
	if(atoi(e->param) == 23)  //修改完待入量出来的
	{
		SequenMode.value = gt_input_number_get_value(inputNum1);
		//更新待入量
		switch(change)
		{
			case 1:
			break;
			case 2:
			break;
			case 3:
			break;
			case 4:
			SequenMode.S4VTBI = SequenMode.VTBI;
			UpdateSeqModeTheDisplay(CHANGE_QUAN,&SequenMode.S4Rate,&SequenMode.S4VTBI,&SequenMode.S4_Time);
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S4VTBI);
			gt_label_set_text(lab23, buffer);
			break;
			case 5:
			SequenMode.S5VTBI = SequenMode.VTBI;
			UpdateSeqModeTheDisplay(CHANGE_QUAN,&SequenMode.S5Rate,&SequenMode.S5VTBI,&SequenMode.S5_Time);
			snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S5VTBI);
			gt_label_set_text(lab27, buffer);
			break;
		}
		SequenMode.SequenVTBI = SequenMode.S1VTBI+SequenMode.S2VTBI+SequenMode.S3VTBI+SequenMode.S4VTBI+SequenMode.S5VTBI;
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.SequenVTBI);
		if(SequenMode.value == 2)
			gt_label_set_text(lab33,buffer);
		else
			gt_label_set_text(lab30,buffer);
		switch(change)
		{
			case 1:
			break;
			case 2:
			break;
			case 3:
			break;
			case 4:
			if(SequenMode.S4VTBI!=0.0 && SequenMode.S4Rate!=0.0)
			{
				if(SequenMode.S4_Time.hour>99)
				{
					SequenMode.S4_Time.hour=100;
					SequenMode.S4_Time.min=0;
					SequenMode.S4_Time.sec=0;
					snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
				}
				else
				snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d", SequenMode.S4_Time.hour, SequenMode.S4_Time.min, SequenMode.S4_Time.sec);
			}
			else
				snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
			gt_label_set_text(lab24,buffer);
			break;
			case 5:
			if(SequenMode.S5VTBI!=0.0 && SequenMode.S5Rate!=0.0)
			{
				if(SequenMode.S5_Time.hour>99)
				{
					SequenMode.S5_Time.hour=100;
					SequenMode.S5_Time.min=0;
					SequenMode.S5_Time.sec=0;
					snprintf(buffer,sizeof(buffer),">%d:%d:%d", 99, 59, 59);
				}
				else
				snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d", SequenMode.S5_Time.hour, SequenMode.S5_Time.min, SequenMode.S5_Time.sec);
			}
			else
				snprintf(buffer,sizeof(buffer),"%s:%s:%s","--","--","--");
			gt_label_set_text(lab28,buffer);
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
		if(SequenMode.value == 2)
			gt_label_set_text(lab34,buffer);
		else
			gt_label_set_text(lab31,buffer);
	}
}


gt_obj_st * gt_init_SeqMode2(void)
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
	lab21 = NULL;
	lab22 = NULL;
	lab23 = NULL;
	lab24 = NULL;
	lab25 = NULL;
	lab26 = NULL;
	lab27 = NULL;
	lab28 = NULL;
	lab29 = NULL;
	lab30 = NULL;
	lab31 = NULL;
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
	btn7 = NULL;
	btn8 = NULL;
	SeqMode2 =  gt_obj_create(NULL);
	my_set_obj_title(SeqMode2,title[SystemSetting.langue][0]);
	gt_obj_add_event_cb(SeqMode2,EventUpdata,MY_EVENT_UPDATA,NULL);
	gt_obj_add_event_cb(SeqMode2,one_sec_timer,MY_ONE_SECONDS_TIME,NULL);
	gt_screen_set_bgcolor(SeqMode2, gt_color_hex(0x000000));

	 	/** lab21 */
	lab21 = gt_label_create(SeqMode2);
	gt_obj_set_pos(lab21, 0, 100);
	gt_obj_set_size(lab21, 40, 35);
	gt_label_set_font_color(lab21, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab21, 24);
	gt_label_set_font_family_en(lab21, 41);
	gt_label_set_font_family_cn(lab21, 11);
	gt_label_set_font_family_fl(lab21, 53);
	gt_label_set_font_align(lab21, GT_ALIGN_LEFT);
	gt_label_set_text(lab21, "S4");

	/** lab22 */
	lab22 = gt_label_create(SeqMode2);
	gt_obj_set_pos(lab22, 56, 100);
	gt_obj_set_size(lab22, 120, 35);
	gt_label_set_font_color(lab22, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab22, 24);
	gt_label_set_font_family_en(lab22, 41);
	gt_label_set_font_family_cn(lab22, 11);
	gt_label_set_font_family_fl(lab22, 53);
	gt_label_set_font_align(lab22, GT_ALIGN_CENTER_MID);
	if(SequenMode.S4Rate)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S4Rate);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab22, buffer);
	gt_obj_add_event_cb(lab22, SpeedChange, GT_EVENT_TYPE_INPUT_RELEASED, "4");

	/** lab23 */
	lab23 = gt_label_create(SeqMode2);
	gt_obj_set_pos(lab23, 208, 100);
	gt_obj_set_size(lab23, 120, 35);
	gt_label_set_font_color(lab23, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab23, 24);
	gt_label_set_font_family_en(lab23, 41);
	gt_label_set_font_family_cn(lab23, 11);
	gt_label_set_font_family_fl(lab23, 53);
	gt_label_set_font_align(lab23, GT_ALIGN_CENTER_MID);
	if(SequenMode.S4VTBI)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S4VTBI);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab23,buffer);
	gt_obj_add_event_cb(lab23, ChangeQuantity, GT_EVENT_TYPE_INPUT_RELEASED, "4");

	/** lab24 */
	lab24 = gt_label_create(SeqMode2);
	gt_obj_set_pos(lab24, 359, 100);
	gt_obj_set_size(lab24, 120, 35);
	gt_label_set_font_color(lab24, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab24, 24);
	gt_label_set_font_family_en(lab24, 41);
	gt_label_set_font_family_cn(lab24, 11);
	gt_label_set_font_family_fl(lab24, 53);
	gt_label_set_font_align(lab24, GT_ALIGN_CENTER_MID);
	if(SequenMode.S4VTBI)
		snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SequenMode.S4_Time.hour, SequenMode.S4_Time.min, SequenMode.S4_Time.sec);
	else
		snprintf(buffer,sizeof(buffer),"--:--:--");
	gt_label_set_text(lab24, buffer);

	/** lab25 */
	lab25 = gt_label_create(SeqMode2);
	gt_obj_set_pos(lab25, 0, 145);
	gt_obj_set_size(lab25, 40, 35);
	gt_label_set_font_color(lab25, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab25, 24);
	gt_label_set_font_family_en(lab25, 41);
	gt_label_set_font_family_cn(lab25, 11);
	gt_label_set_font_family_fl(lab25, 53);
	gt_label_set_font_align(lab25, GT_ALIGN_LEFT);
	gt_label_set_text(lab25, "S5");

	/** lab26 */
	lab26 = gt_label_create(SeqMode2);
	gt_obj_set_pos(lab26, 56, 145);
	gt_obj_set_size(lab26, 120, 35);
	gt_label_set_font_color(lab26, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab26, 24);
	gt_label_set_font_family_en(lab26, 41);
	gt_label_set_font_family_cn(lab26, 11);
	gt_label_set_font_family_fl(lab26, 53);
	gt_label_set_font_align(lab26, GT_ALIGN_CENTER_MID);
	if(SequenMode.S5Rate)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S5Rate);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab26, buffer);
	gt_obj_add_event_cb(lab26, SpeedChange, GT_EVENT_TYPE_INPUT_RELEASED, "5");

	/** lab27 */
	lab27 = gt_label_create(SeqMode2);
	gt_obj_set_pos(lab27, 208, 145);
	gt_obj_set_size(lab27, 120, 35);
	gt_label_set_font_color(lab27, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab27, 24);
	gt_label_set_font_family_en(lab27, 41);
	gt_label_set_font_family_cn(lab27, 11);
	gt_label_set_font_family_fl(lab27, 53);
	gt_label_set_font_align(lab27, GT_ALIGN_CENTER_MID);
	if(SequenMode.S5VTBI)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.S5VTBI);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab27,buffer);
	gt_obj_add_event_cb(lab27, ChangeQuantity, GT_EVENT_TYPE_INPUT_RELEASED, "5");

	/** lab28 */
	lab28 = gt_label_create(SeqMode2);
	gt_obj_set_pos(lab28, 359, 145);
	gt_obj_set_size(lab28, 120, 35);
	gt_label_set_font_color(lab28, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab28, 24);
	gt_label_set_font_family_en(lab28, 41);
	gt_label_set_font_family_cn(lab28, 11);
	gt_label_set_font_family_fl(lab28, 53);
	gt_label_set_font_align(lab28, GT_ALIGN_CENTER_MID);
	if(SequenMode.S5VTBI)
		snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SequenMode.S5_Time.hour, SequenMode.S5_Time.min, SequenMode.S5_Time.sec);
	else
		snprintf(buffer,sizeof(buffer),"--:--:--");
	gt_label_set_text(lab28, buffer);

	/** lab29 */
	lab29 = gt_label_create(SeqMode2);
	gt_obj_set_pos(lab29, 0, 190);
	gt_obj_set_size(lab29, 40, 35);
	gt_label_set_font_color(lab29, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab29, 24);
	gt_label_set_font_family_en(lab29, 41);
	gt_label_set_font_family_cn(lab29, 11);
	gt_label_set_font_family_fl(lab29, 53);
	gt_label_set_font_align(lab29, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab29, "∑");

	/** lab30 */
	lab30 = gt_label_create(SeqMode2);
	gt_obj_set_pos(lab30, 208, 190);
	gt_obj_set_size(lab30, 120, 35);
	gt_label_set_font_color(lab30, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab30, 24);
	gt_label_set_font_family_en(lab30, 41);
	gt_label_set_font_family_cn(lab30, 11);
	gt_label_set_font_family_fl(lab30, 53);
	gt_label_set_font_align(lab30, GT_ALIGN_CENTER_MID);
	if(SequenMode.SequenVTBI)
		snprintf(buffer,sizeof(buffer),"%.2f",(float)SequenMode.SequenVTBI);
	else
		snprintf(buffer,sizeof(buffer),"--");
	gt_label_set_text(lab30, buffer);

	/** lab31 */
	lab31 = gt_label_create(SeqMode2);
	gt_obj_set_pos(lab31, 359, 190);
	gt_obj_set_size(lab31, 120, 35);
	gt_label_set_font_color(lab31, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab31, 24);
	gt_label_set_font_family_en(lab31, 41);
	gt_label_set_font_family_cn(lab31, 11);
	gt_label_set_font_family_fl(lab31, 53);
	gt_label_set_font_align(lab31, GT_ALIGN_CENTER_MID);
	if(SequenMode.SequenVTBI)
		snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SequenMode.Sequen_Time.hour,SequenMode.Sequen_Time.min,SequenMode.Sequen_Time.sec);
	else
		snprintf(buffer,sizeof(buffer),"--:--:--");
	gt_label_set_text(lab31, buffer);

	/** btn7 */
	btn7 = gt_btn_create(SeqMode2);
	gt_obj_set_pos(btn7, 415, 255);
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
	gt_obj_add_event_cb(btn7, Page_Up, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S1Rate,&SequenMode.S1VTBI,&SequenMode.S1_Time);
	UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S2Rate,&SequenMode.S2VTBI,&SequenMode.S2_Time);
	UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S3Rate,&SequenMode.S3VTBI,&SequenMode.S3_Time);
	UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S4Rate,&SequenMode.S4VTBI,&SequenMode.S4_Time);
	UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.S5Rate,&SequenMode.S5VTBI,&SequenMode.S5_Time);
	UpdateSeqModeTheDisplay(CHANGE_Speed,&SequenMode.Rate,&SequenMode.VTBI,&SequenMode.Time);

	/** img1 */
	img1 = gt_img_create(SeqMode2);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 80, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab18 */
	lab1 = gt_label_create(SeqMode2);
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
	lab2 = gt_label_create(SeqMode2);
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
	lab3 = gt_label_create(SeqMode2);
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
	lab4 = gt_label_create(SeqMode2);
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
	lab5 = gt_label_create(SeqMode2);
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
	inputNum1 = gt_input_number_create(SeqMode2);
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
	btn1 = gt_btn_create(SeqMode2);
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
	btn2 = gt_btn_create(SeqMode2);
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
	btn3 = gt_btn_create(SeqMode2);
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
	btn4 = gt_btn_create(SeqMode2);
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
	lab6 = gt_label_create(SeqMode2);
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
	lab7 = gt_label_create(SeqMode2);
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
	lab8 = gt_label_create(SeqMode2);
	gt_obj_set_pos(lab8, 400, 55);
	gt_obj_set_size(lab8, 80, 35);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 16);
	gt_label_set_font_family_cn(lab8, 9);
	gt_label_set_font_family_en(lab8, 39);
	gt_label_set_font_family_fl(lab8, 50);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab8, "hh:mm:ss");


	/*对话框外框*/
	/** rect1 */
	rect1 = gt_rect_create(SeqMode2);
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
	lab35 = gt_label_create(SeqMode2);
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
	btn6 = gt_btn_create(SeqMode2);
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

	return SeqMode2;
}

