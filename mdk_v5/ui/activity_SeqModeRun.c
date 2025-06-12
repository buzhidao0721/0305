#include "ui.h"







/** SeqModeRun */
gt_obj_st * SeqModeRun = NULL;
static gt_obj_st * btn1 = NULL;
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
static gt_obj_st * img1 = NULL;
static gt_obj_st * img2 = NULL;
static gt_obj_st * img3 = NULL;
static gt_obj_st * rect1 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * rect6 = NULL;
static gt_obj_st * rect7 = NULL;
static gt_obj_st * rect8 = NULL;
static gt_obj_st * lab12 = NULL;
static gt_obj_st * lab13 = NULL;
static gt_obj_st * bar1 = NULL;
static gt_obj_st * lab14 = NULL;
static gt_obj_st * lab15 = NULL;
static gt_obj_st * lab16 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * lab17 = NULL;
static gt_obj_st * svg1 = NULL;
static gt_obj_st * svg2 = NULL;
static gt_obj_st * svg3 = NULL;
static gt_obj_st * svg4 = NULL;
static gt_obj_st * lab18 = NULL;
static gt_obj_st * lab19 = NULL;
static gt_obj_st * lab20 = NULL;
static gt_obj_st * lab21 = NULL;
static _gt_timer_st * timer_run_300msec = NULL;
static _gt_timer_st * run_progress = NULL;

static char buffer[50];


SeqMode_Run SeqMode_run;

extern uint32_t MotorRunFlag; 
extern int BlevelData[4];

uint32_t current;

static const char title[5][9][50]={
	"序列模式",
	"快进",
	"品牌",
	"累计量",
	"压力",
	"剩余时间",
	"暂停",
	"流速",
	"待入量",

	"Sequential Mode",
	"Bolus",
	"Brand",
	"Total Volume",
	"Pressure",
	"Remain Time",
	"Pause",
	"Rate",
	"VTBI",
	
	"El Modo Secuencial",
	"Bolo",
	"Marca",
	"Volumen total",
	"Presión",
	"Tiempo restante",
	"Pausa",
	"Tasa",
	"VTBI",

	"序列模式",
	"快進",
	"品牌",
	"累計量",
	"壓力",
	"剩餘時間",
	"暫停",
	"流速",
	"待入量",

	"Modo sequencial",
	"Bolus",
	"Marca",
	"Volume total",
	"Pressão",
	"Tempo restante",
	"Pausar",
	"Taxa",
	"VTBI"
		
};

static double sg_quanbegin=0.0; //记录刚开始的待入量
static double sg_cumlant=0.0;	//记录刚开始的累积量
double sg_seqmoderun_NowCumulant=0.0;//记录现在的累积量
static double CurrentnumVTBI=0.0;//记录当前正在运行的序列的代入量
static double sg_seqmoderun_SeqCumulant=0.0;//标志序列累积量

static int temp_timesecond=0,sequen_timesecond=0,surplus_timesecond=0;
static TIME sg_surplustime,SurplusTime_Temp;//记录剩余时间
static int tempseq_timesecond=0;//记录总时间
static unsigned int pressureAD = 0;
static unsigned int UltrasonicTimeMS; //计算当前速度下超声检查时间
static unsigned int AcBubTimeNumMs;   //在当前速度下累计气泡达到设置值需要的毫秒

static _Bool SetcumulantFlag=FALSE;  //在电池耗尽状态下保存当前累计量标志

static uint32_t sequentialnum;//序列
static uint32_t sequentialnum_old;//序列

static double SeqmodeVTBI1;
static double SeqmodeVTBI2;
static double SeqmodeVTBI3;
static double SeqmodeVTBI4;
static double SeqmodeVTBI5;

static double CurrentRate;//当前速度
static double CurrentVTBI;//当前总的待入量
static int num=11;
#define sg_debug 1
void CutSpeed(void)
{
	
	SeqMode_run.speed1 = &CurrentRate;
	if(*SeqMode_run.quantity1 <= 0.0) //当前序列代入量结束,开始下一个序列
	{
		SequenMode.S2VTBI = *SeqMode_run.quantity2;
		SeqMode_run.quantity1 = &SequenMode.S2VTBI;
		SequenMode.S3VTBI = *SeqMode_run.quantity3;
		SeqMode_run.quantity2 = &SequenMode.S3VTBI;
		SequenMode.S4VTBI = *SeqMode_run.quantity4;	
		SeqMode_run.quantity3 = &SequenMode.S4VTBI;
		SequenMode.S5VTBI = *SeqMode_run.quantity5;
		SeqMode_run.quantity4 = &SequenMode.S5VTBI;
		SeqMode_run.quantity5 = NULL;
		
		SequenMode.S2Rate = *SeqMode_run.speed2;
		SeqMode_run.speed1 = &SequenMode.S2Rate;
		SequenMode.S3Rate = *SeqMode_run.speed3;
		SeqMode_run.speed2 = &SequenMode.S3Rate;
		SequenMode.S4Rate = *SeqMode_run.speed4;
		SeqMode_run.speed3 = &SequenMode.S4Rate;
		SequenMode.S5Rate = *SeqMode_run.speed5;
		SeqMode_run.speed4 = &SequenMode.S5Rate;
		SeqMode_run.speed5 = NULL;
		
		SequenMode.S2_Time.hour = SeqMode_run.time2->hour;
		SeqMode_run.time1->hour = SeqMode_run.time2->hour;
		SequenMode.S3_Time.hour = SeqMode_run.time3->hour;
		SeqMode_run.time2->hour = SeqMode_run.time3->hour;
		SequenMode.S4_Time.hour = SeqMode_run.time4->hour;
		SeqMode_run.time3->hour = SeqMode_run.time4->hour;
		SequenMode.S5_Time.hour = SeqMode_run.time5->hour;
		SeqMode_run.time4->hour = SeqMode_run.time5->hour;
		SeqMode_run.time5->hour = 0;
		
		SequenMode.S2_Time.min = SeqMode_run.time2->min;
		SeqMode_run.time1->min = SeqMode_run.time2->min;
		SequenMode.S3_Time.min = SeqMode_run.time3->min;
		SeqMode_run.time2->min = SeqMode_run.time3->min;
		SequenMode.S4_Time.min = SeqMode_run.time4->min;
		SeqMode_run.time3->min = SeqMode_run.time4->min;
		SequenMode.S5_Time.min = SeqMode_run.time5->min;
		SeqMode_run.time4->min = SeqMode_run.time5->min;
		SeqMode_run.time5->min = 0;
		
		SequenMode.S2_Time.sec = SeqMode_run.time2->sec;
		SeqMode_run.time1->sec = SeqMode_run.time2->sec;
		SequenMode.S3_Time.sec = SeqMode_run.time3->sec;
		SeqMode_run.time2->sec = SeqMode_run.time3->sec;
		SequenMode.S4_Time.sec = SeqMode_run.time4->sec;
		SeqMode_run.time3->sec = SeqMode_run.time4->sec;
		SequenMode.S5_Time.sec = SeqMode_run.time5->sec;
		SeqMode_run.time4->sec = SeqMode_run.time5->sec;
		SeqMode_run.time5->sec = 0;

		if(*SeqMode_run.quantity1 <= 0.0)						//所有序列均运行结束
		{
			*SeqMode_run.quantity = 0.0;
			return;
		}
		CurrentRate = *SeqMode_run.speed1;
		SeqMode_run.speed1 = &CurrentRate;
		CurrentnumVTBI = *SeqMode_run.quantity1;
		sequentialnum_old = sequentialnum;
		sequentialnum++;

		if(sequentialnum >= *SeqMode_run.value)
			sequentialnum = *SeqMode_run.value;
		gt_event_send(SeqModeRun,MY_MOTOR_RUN,NULL);
	}
	#if 0
	if(sequentialnum == 1)
		*SeqMode_run.quantity = sg_quanbegin - sg_seqmoderun_NowCumulant;
	else if(sequentialnum == 2)
		*SeqMode_run.quantity = sg_quanbegin - sg_seqmoderun_NowCumulant - SeqmodeVTBI1;
	else if(sequentialnum == 3)
		*SeqMode_run.quantity = sg_quanbegin - sg_seqmoderun_NowCumulant - SeqmodeVTBI1 - SeqmodeVTBI2;
	else if(sequentialnum == 4)
		*SeqMode_run.quantity = sg_quanbegin - sg_seqmoderun_NowCumulant - SeqmodeVTBI1 - SeqmodeVTBI2 - SeqmodeVTBI3;
	else if(sequentialnum == 5)
		*SeqMode_run.quantity = sg_quanbegin - sg_seqmoderun_NowCumulant - SeqmodeVTBI2 - SeqmodeVTBI3 - SeqmodeVTBI3 - SeqmodeVTBI4;
	else 
		*SeqMode_run.quantity = 0.0;
	#else
	*SeqMode_run.quantity = sg_quanbegin - sg_seqmoderun_NowCumulant;
	#endif	
	if(*SeqMode_run.quantity <= 0.0)
	{
		*SeqMode_run.quantity = 0.0;
		sg_seqmoderun_NowCumulant = *SeqMode_run.quantity;
	}
}

/** enter bolus */
static void bolus(gt_event_st * e) {
	if(GetLockFlag()){return ;}else{SetAutoLockTime(ParamSetting.LockTime);}
	if(GetNowAlarmLeve12()==H_ALARM){return ;}
	if(*SeqMode_run.speed >= SystemMaintain.MaxSpeed){return ;}
	
	//在快进时还要保存运行模式下的初始预置量

	lab11 = NULL;
	lab20 = NULL;
	lab16 = NULL;
	lab13 = NULL;
	lab17 = NULL;
	lab4 = NULL;
	//进度条停
	DEL_TIMER_VAL(run_progress);
	DEL_TIMER_VAL(timer_run_300msec);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_94, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

//drug		
static void drugChoice(gt_event_st * e) {
	if(GetLockFlag()){return ;}else{SetAutoLockTime(ParamSetting.LockTime);}
	if(GetNowAlarmLeve12()==H_ALARM){return ;}

	gt_disp_stack_load_scr_anim(GT_SCR_ID_16, GT_SCR_ANIM_TYPE_NONE, 500, 0,false);
	
}

static void btn2_0_cb(gt_event_st * e) {
	double qua;
	if(GetLockFlag()){ return; }else{SetAutoLockTime(ParamSetting.LockTime);}
	ClearAlarm(ALARM_INFUSION_DRAIN);
	ClearAlarm(ALARM_HYPERACOUSTIC);
	ClearAlarm(ALARM_CUMULANT_BUBBLE);
	ClearAlarm(ALARM_UPPER_OCCLUSION);
	ClearAlarm(ALARM_UNDERBLOCKING);
	ClearAlarm(ALARM_SYSTEM_FAILURE);
	ClearAlarm(ALARM_INFUSION_OFF);
	ClearAlarm(ALARM_NEAR_DONE); 
	SetNerDoneFlag(0);
	SetNowcumulant(sg_seqmoderun_NowCumulant);
	TMC2226_MotorStop();
	qua = sg_quanbegin - sg_seqmoderun_NowCumulant;
	SeqMode_run.quantity = &qua;

	SequenMode.S1Rate = *SeqMode_run.speed1;
	SequenMode.S1VTBI = *SeqMode_run.quantity1;
	SequenMode.S1_Time.hour = sg_surplustime.hour;
	SequenMode.S1_Time.min = sg_surplustime.min;
	SequenMode.S1_Time.sec = sg_surplustime.sec;
	
	SequenMode.S2Rate = *SeqMode_run.speed2;
	SequenMode.S2VTBI = *SeqMode_run.quantity2;

	SequenMode.S3Rate = *SeqMode_run.speed3;
	SequenMode.S3VTBI = *SeqMode_run.quantity3;

	SequenMode.S4Rate = *SeqMode_run.speed4;
	SequenMode.S4VTBI = *SeqMode_run.quantity4;

	SequenMode.S5Rate = *SeqMode_run.speed5;
	SequenMode.S5VTBI = *SeqMode_run.quantity5;

	lab11 = NULL;
	lab19 = NULL;

	//进度条停
	DEL_TIMER_VAL(run_progress);
	DEL_TIMER_VAL(timer_run_300msec);
	snprintf(buffer,sizeof(buffer),"%.2fml",GetNowcumulant());
	not_first_start_write_history_info(EA_stop,Ev_GetVolume,buffer);

	WriteSeqModeMessageToFlash();
	gt_disp_stack_load_scr_anim(GT_SCR_ID_9, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

//lock
static void svg1_0_cb(gt_event_st * e) {

	if(GetLockFlag()) 
	{
		if(GetLockFlag()) 
		{	  
			gt_obj_set_visible(svg1,GT_VISIBLE);
			gt_obj_set_visible(svg2,GT_INVISIBLE);
			if(GetLockFlag()) 
				UnLock(ParamSetting.LockTime); /*解锁*/
		}
	}
	else
	{
		if((InfusionNow.glevel!=H_ALARM))
		{
			gt_obj_set_visible(svg1,GT_INVISIBLE);
			gt_obj_set_visible(svg2,GT_VISIBLE);
			//UpdateWindow (GetDlgItem(hWnd,15), TRUE);
			Lock();   /*上锁*/
		}
	}
	
}


//1s的消息
static void Timer_OneSecond(gt_event_st * e){
	char buffer[50];
	//计算剩余时间
	CutSpeed();
	if(*SeqMode_run.quantity != 0 )
	{
		
		sg_surplustime = CalSurplusTime(*SeqMode_run.quantity1,*SeqMode_run.speed1);//计算当前序列剩余的时间
		SeqMode_run.time1->hour = sg_surplustime.hour;
		SeqMode_run.time1->min = sg_surplustime.min;
		SeqMode_run.time1->sec = sg_surplustime.sec;
		surplus_timesecond = sg_surplustime.hour*3600+sg_surplustime.min*60+sg_surplustime.sec;//记录当前序列剩余的时间
		
		sequen_timesecond = (SeqMode_run.time2->hour+SeqMode_run.time3->hour+SeqMode_run.time4->hour+SeqMode_run.time5->hour)*3600+(SeqMode_run.time2->min+SeqMode_run.time3->min+SeqMode_run.time4->min+SeqMode_run.time5->min)*60+SeqMode_run.time2->sec+SeqMode_run.time3->sec+SeqMode_run.time4->sec+SeqMode_run.time5->sec;//计算尚未进行的序列运行时间
		temp_timesecond = sequen_timesecond + surplus_timesecond;
		
		if(temp_timesecond<=0)
			temp_timesecond = 0;
		SurplusTime_Temp.hour = temp_timesecond/3600;
		SurplusTime_Temp.min = (temp_timesecond/60)%60;
		SurplusTime_Temp.sec = temp_timesecond%60;
		SeqMode_run.time = &SurplusTime_Temp;//记录剩余时间
		snprintf(buffer,sizeof(buffer),"%d:%d:%d",SurplusTime_Temp.hour,SurplusTime_Temp.min,SurplusTime_Temp.sec);
		gt_label_set_text(lab16,buffer);

		if(JudgedYesNoAlarm(ALARM_INFUSION_DRAIN) == false)
		{
			/*接近完成*/
			if(JudgedinfusionNeaeTimeAlarm(&SurplusTime_Temp))
			{
				if(GetNerDoneFlag() == 0)
				{
					AddAlarm(ALARM_NEAR_DONE);
					SetNerDoneFlag(0xFF);
				}
			}
			else
			{
				ClearAlarm(ALARM_NEAR_DONE); 
				SetNerDoneFlag(0);
			}
		}
	}
	//自动锁倒计时、上锁
	if(LockTimeCountDown(ParamSetting.LockState,ParamSetting.LockTime)==0)
	{
		if((!GetLockFlag())&&(InfusionNow.glevel!=H_ALARM))
		{  
			gt_obj_set_visible(svg1,GT_INVISIBLE);
			gt_obj_set_visible(svg2,GT_VISIBLE);

			//ShowWindow(GetDlgItem(hWnd,15),SW_SHOW);
			//UpdateWindow(GetDlgItem(hWnd,15), TRUE);
			Lock();
		} 
	}
	//解锁
	if(GetLockFlag()&&(GetLockNewAFlag()))
	{	  
		gt_obj_set_visible(svg1,GT_VISIBLE);
		gt_obj_set_visible(svg2,GT_INVISIBLE);

		//UpdateWindow(GetDlgItem(hWnd,14), TRUE);
		UnLock(ParamSetting.LockTime); /*解锁*/
	}

	#if VP30
	//上阻塞
	if(JudgedInfusionUpBlock(sensorpack.UpPressure))
	{	 
		if(MotorControl.status == MOTOR_RUN)
		{
			TMC2226_MotorStop();
			/*设置运行条停止*/
			DEL_TIMER_VAL(run_progress);
			if((!JudgedYesNoAlarm(ALARM_INFUSION_OFF)) && (!JudgedYesNoAlarm(ALARM_HYPERACOUSTIC)) && (!JudgedYesNoAlarm(ALARM_CUMULANT_BUBBLE))&& (!JudgedYesNoAlarm(ALARM_BATTERY_DEPLETE)))
				AddAlarm(ALARM_UPPER_OCCLUSION);
		}

	}
	#endif
	//下阻塞自动释放功能
	#if VET_USE
	if(JudgedYesNoAlarm(ALARM_UNDERBLOCKING))	
	{
		if(JudgedDownBlockRelease_AD(ParamSetting.BlockLevel,sensorpack.DownPressure))
		{
			SetNowcumulant(sg_seqmoderun_NowCumulant);
			ClearAlarm(ALARM_UNDERBLOCKING);
			gt_event_send(SeqModeRun,MY_MOTOR_RUN,NULL);
		}
	}
	#endif

	#if sg_debug
	//判断输液器脱落
	if(!sensorpack.RightKnobStatus || JudgedInfusionTubeFallOff_P(sensorpack.DownPressure)) 
	{
		
		if(MotorControl.status == MOTOR_RUN)
		{
			TMC2226_MotorStop();
			DEL_TIMER_VAL(run_progress);
		}
		AddAlarm(ALARM_INFUSION_OFF);
	}
	#endif

	//压力数据变化
	double Pressuredata,Pressuredata_max;
	char temp2[50];
	Pressuredata=PressureConversion(press_Data.Pressure_valuenow,P_mmHg,ParamSetting.PressUint)*10;
	Pressuredata_max=PressureConversion(BlevelData[ParamSetting.BlockLevel],P_mmHg,ParamSetting.PressUint);
	gt_progress_bar_set_pos(bar1, (Pressuredata*100)/Pressuredata_max);
	if((Pressuredata*100)/Pressuredata_max > 50 && (Pressuredata*100)/Pressuredata_max < 100)
		//黄色
		gt_progress_bar_set_color_act(bar1, gt_color_hex(0xfdfd00));
	else if((Pressuredata*100)/Pressuredata_max >= 100)
		//红色
		gt_progress_bar_set_color_act(bar1, gt_color_hex(0xfe1b01));
	else
		//绿色
		gt_progress_bar_set_color_act(bar1, gt_color_hex(0x00ff00));
	snprintf(temp2,sizeof(temp2),"%.1f",(float)Pressuredata);
	gt_label_set_text(lab13,temp2);
	snprintf(buffer,sizeof(buffer),"%.2f",(float)CurrentRate);
	gt_label_set_text(lab4, buffer);
	snprintf(buffer,sizeof(buffer),"%d/%d",sequentialnum,*SeqMode_run.value);
	gt_label_set_text(lab2, buffer);

}

static void run_progress_func(struct _gt_timer_s *timer){
	if(num -- <= 0)
		num = 10;
	gt_obj_set_pos(img2, 8+20*num, 280);
}

static void MotorRun(gt_event_st * e){
	
	//发送motorclear消息
	
	double tempdata;
	CutSpeed();
	
	sg_cumlant = GetNowcumulant();
	//计算超声检查时间
	UltrasonicTimeMS=(unsigned int)(REQUIRED_TIMES(*SeqMode_run.speed1,ParamSetting.BubbleSize)/2);  
	if(UltrasonicTimeMS<=1)
	{
		UltrasonicTimeMS=1;
	}
	//计算累计气泡量在当前速度下速度的时间毫秒
	AcBubTimeNumMs=(unsigned int)CAL_SPEED_ACC_BUB_TIME_MS_NUM(*SeqMode_run.speed1,ParamSetting.AccumBubbleSize);
	
	SetNerDoneFlag(0);
	//计算速度
	tempdata =CalSpeed(*SeqMode_run.speed1); 
	TMC2226_MotorRun(1,0,tempdata);
	//设置运行条运行速度
	DEL_TIMER_VAL(run_progress);
	run_progress = _gt_timer_create(run_progress_func,SetProgressRunSpeed(*SeqMode_run.speed1),NULL);
	
}

//300ms的消息
static void Timer_300mSecond(struct _gt_timer_s *timer){
	char buffer[50];
	CutSpeed();
	sg_cumlant = GetNowcumulant();
	if(MotorControl.status != MOTOR_BACK)
	{
		sg_seqmoderun_NowCumulant = CalCumulant(MotorControl.anglesum,*SeqMode_run.speed1);
		if(sg_seqmoderun_NowCumulant <= 0.0)
			sg_seqmoderun_NowCumulant = 0.0;

		if(*SeqMode_run.quantity != 0)
		{
			
			// if(sequentialnum >= 2)
			// {
			// 	sg_seqmoderun_SeqCumulant = 0;
			// }
			// else
			sg_seqmoderun_SeqCumulant = sg_seqmoderun_NowCumulant;
			if(sequentialnum == 1)
				*SeqMode_run.quantity1 = CurrentnumVTBI - sg_seqmoderun_NowCumulant;//到下一个序列会出现问题  需要另一个累积量做标志位每到一个新的序列都应让标志累积量置零
			else if(sequentialnum == 2)
				*SeqMode_run.quantity1 = CurrentnumVTBI + SeqmodeVTBI1 - sg_seqmoderun_NowCumulant;
			else if(sequentialnum == 3)
				*SeqMode_run.quantity1 = CurrentnumVTBI + SeqmodeVTBI1 + SeqmodeVTBI2 - sg_seqmoderun_NowCumulant;
			else if(sequentialnum == 4)
				*SeqMode_run.quantity1 = CurrentnumVTBI + SeqmodeVTBI1 + SeqmodeVTBI2 + SeqmodeVTBI3 - sg_seqmoderun_NowCumulant;
			else if(sequentialnum == 5)
				*SeqMode_run.quantity1 = CurrentnumVTBI + SeqmodeVTBI1 + SeqmodeVTBI2 + SeqmodeVTBI3 + SeqmodeVTBI4 - sg_seqmoderun_NowCumulant;
			
			snprintf(buffer,sizeof(buffer),"%.2f",(float)*SeqMode_run.quantity);
			gt_label_set_text(lab19, buffer);

			snprintf(buffer,sizeof(buffer),"%.2f",(float)(sg_cumlant+sg_seqmoderun_NowCumulant)); 
			gt_label_set_text(lab11,buffer);
			if(gpio_input_data_bit_read(GPIOB, GPIO_PINS_10) == RESET)
				btn2_0_cb(NULL);
		}
		//输液完成
		if((*SeqMode_run.quantity) <= 0.0)
		{
			(*SeqMode_run.quantity1) = (*SeqMode_run.quantity2) = (*SeqMode_run.quantity3) = (*SeqMode_run.quantity4) = (*SeqMode_run.quantity5) = 0.0;
			SeqMode_run.time1->hour = SeqMode_run.time2->hour = SeqMode_run.time3->hour = SeqMode_run.time4->hour = SeqMode_run.time5->hour = 0;
			SeqMode_run.time1->min = SeqMode_run.time2->min = SeqMode_run.time3->min = SeqMode_run.time4->min = SeqMode_run.time5->min = 0;
			SeqMode_run.time1->sec = SeqMode_run.time2->sec = SeqMode_run.time3->sec = SeqMode_run.time4->sec = SeqMode_run.time5->sec = 0;
			SeqMode_run.time->hour = 0;SeqMode_run.time->min = 0;SeqMode_run.time->sec = 0;
			*SeqMode_run.quantity = 0.0;
			SequenMode.S1VTBI = 0.0;
			SequenMode.S1Rate = 0.0;
			SequenMode.S1_Time.hour = 0;
			SequenMode.S1_Time.min = 0;
			SequenMode.S1_Time.sec = 0;
			sg_seqmoderun_NowCumulant = sg_quanbegin;

			if(SystemMaintain.KVOState)
			{
				SetNowcumulant(sg_seqmoderun_NowCumulant);
				snprintf(buffer,sizeof(buffer),"%.2f",GetNowcumulant()); 
				gt_label_set_text(lab11,buffer);

				snprintf(buffer,sizeof(buffer),"%.2f",(float)*SeqMode_run.quantity);
				gt_label_set_text(lab19,buffer);
				if(JudgedYesNoAlarm(ALARM_NEAR_DONE))
				{ 
					ClearAlarm(ALARM_NEAR_DONE); 
					SetNerDoneFlag(0);
				}
				/*输液完成报警*/
				AddAlarm(ALARM_INFUSION_DRAIN);
				UnLock(ParamSetting.LockTime); /*解锁*/
				//进入kVO模式
				TMC2226_MotorStop(); //电机停
				DEL_TIMER_VAL(run_progress);//运行条停
				DEL_TIMER_VAL(timer_run_300msec); //300ms定时器停
				gt_disp_stack_load_scr(GT_SCR_ID_90);
			}
			else
			{
				if(MotorControl.status == MOTOR_RUN)
				{
					TMC2226_MotorStop();
					
					snprintf(buffer,sizeof(buffer),"%.2f",(float)(GetNowcumulant()+sg_seqmoderun_NowCumulant)); 
					gt_label_set_text(lab11,buffer);

					snprintf(buffer,sizeof(buffer),"%.2f",(float)*SeqMode_run.quantity);
					gt_label_set_text(lab19,buffer);
					/*设置运行条停止*/
					DEL_TIMER_VAL(run_progress);
				}	
				if(JudgedYesNoAlarm(ALARM_NEAR_DONE))
				{ 
					ClearAlarm(ALARM_NEAR_DONE); 
						SetNerDoneFlag(0);
				}
				/*输液完成报警*/
				AddAlarm(ALARM_INFUSION_DRAIN);
			}
		}
	}
/********************************报警判断**************************************/
#if 1
	/*测试临时关闭，正式使用需要打开！！！！！！！！！！！！！！！！！！！*/

	//下阻塞
	if(*SeqMode_run.speed1 >=1000.0)
	{
		pressureAD = sensorpack.DownPressure + 50;
	}
	else if((*SeqMode_run.speed1)>=800.0)
	{
		pressureAD = sensorpack.DownPressure + 30;
	}
	else if((*SeqMode_run.speed1)>=500.0)
	{
		pressureAD = sensorpack.DownPressure + 20;
	}
	else if((*SeqMode_run.speed1)>=300.0)
	{
		pressureAD = sensorpack.DownPressure + 10;
	}
	else if((*SeqMode_run.speed1)>=50.0)
	{
		pressureAD = sensorpack.DownPressure + 8;
	}	
	else if((*SeqMode_run.speed1)>=25.0)
	{
		pressureAD = sensorpack.DownPressure;
	}	
	else if((*SeqMode_run.speed1)>=1.0)
	{
		pressureAD = sensorpack.DownPressure -5;
	}
	else
	{
		pressureAD = sensorpack.DownPressure ;
	}
	#if VET_USE
	if(JudgedInfusionDownBlock_AD(pressureAD))
	{	 
		
		/*判断下阻塞时Anti-Bolus功能*/
		if(MotorControl.status==MOTOR_RUN)
		{
			TMC2226_MotorStop();

			/*设置运行条停止*/
			DEL_TIMER_VAL(run_progress);
			AddAlarm(ALARM_UNDERBLOCKING);
		}
		
	}
	#else
	if(JudgedInfusionDownBlock_AD(pressureAD))
	{	 
		if(SystemMaintain.AntiState && MotorControl.status == MOTOR_RUN)
		{
			//点击反转
			TMC2226_MotorRun(0,0,50);
			/*设置运行条停止*/
			DEL_TIMER_VAL(run_progress);
		}
		else
		{
			TMC2226_MotorStop(); 
			/*设置运行条停止*/
			DEL_TIMER_VAL(run_progress);
		}
		AddAlarm(ALARM_UNDERBLOCKING);
	}
	#endif


	//上超声
	if(JudgeINjection(sensorpack.BubbleStatus,UltrasonicTimeMS))
	{
		
		
		if(MotorControl.status ==MOTOR_RUN)
		{
				
			TMC2226_MotorStop();
			/*设置运行条停止*/
			DEL_TIMER_VAL(run_progress);
			if((JudgedYesNoAlarm(ALARM_INFUSION_OFF) == FALSE) && (JudgedYesNoAlarm(ALARM_UNDERBLOCKING) == FALSE) )
			{
				AddAlarm(ALARM_HYPERACOUSTIC);
			}
		}
	}
	airbubble_Data.airbubble_time++;
	if(airbubble_Data.airbubble_time > 3600)
	{
		airbubble_Data.airbubble_time = 0;
		airbubble_Data.airbubble_num = 0;
	}
	/*计算累计气泡量*/
	if(CalAccumulativeBubble(sensorpack.BubbleStatus,AcBubTimeNumMs))
	{
		if(MotorControl.status == MOTOR_RUN)
		{
			TMC2226_MotorStop();	 
			/*设置运行条停止*/
			DEL_TIMER_VAL(run_progress);
			if((JudgedYesNoAlarm(ALARM_INFUSION_OFF) == FALSE) && (JudgedYesNoAlarm(ALARM_UNDERBLOCKING) == FALSE) )
			{
				AddAlarm(ALARM_CUMULANT_BUBBLE);
			}
		}
	}
	if(JudgedYesNoAlarm(ALARM_HYPERACOUSTIC) || JudgedYesNoAlarm(ALARM_CUMULANT_BUBBLE) || JudgedYesNoAlarm(ALARM_UPPER_OCCLUSION) || JudgedYesNoAlarm(ALARM_INFUSION_OFF) || JudgedYesNoAlarm(ALARM_UNDERBLOCKING))
	{
		if(MotorControl.status == MOTOR_RUN)
		{
			TMC2226_MotorStop();
			/*设置运行条停止*/
			DEL_TIMER_VAL(run_progress);
		}
	}

	//电池耗尽
	if(JudgedYesNoAlarm(ALARM_BATTERY_DEPLETE))
	{
		if(SetcumulantFlag == false)
		{
			SetNowcumulant(sg_seqmoderun_NowCumulant);
			SetcumulantFlag=TRUE;
		}
		DEL_TIMER_VAL(run_progress);
	}

#endif
}

gt_obj_st * gt_init_SeqModeRun(void)
{
	char buffer[50];
	MotorControl.anglesum = 0;
	btn1 = NULL;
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
	img1 = NULL;
	img2 = NULL;
	img3 = NULL;
	rect1 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	rect5 = NULL;
	rect6 = NULL;
	rect7 = NULL;
	rect8 = NULL;
	lab12 = NULL;
	lab13 = NULL;
	bar1 = NULL;
	lab14 = NULL;
	lab15 = NULL;
	lab16 = NULL;
	btn2 = NULL;
	lab17 = NULL;
	svg1 = NULL;
	svg2 = NULL;
	svg3 = NULL;
	svg4 = NULL;
	lab18 = NULL;
	lab19 = NULL;
	lab20 = NULL;
	lab21 = NULL;
	/*创建自动锁时间*/
	SetAutoLockTime(ParamSetting.LockTime);
	sequentialnum=1;
	MotorRunFlag = 0;
	CurrentnumVTBI = *SeqMode_run.quantity1;
	//MotorControl.anglesum = 0;
	SeqmodeVTBI1 =	*SeqMode_run.quantity1;
	SeqmodeVTBI2 =	*SeqMode_run.quantity2;
	SeqmodeVTBI3 =	*SeqMode_run.quantity3;
	SeqmodeVTBI4 =	*SeqMode_run.quantity4;
	SeqmodeVTBI5 =	*SeqMode_run.quantity5;
	CurrentRate = *SeqMode_run.speed1;
	sg_quanbegin = *SeqMode_run.quantity;
//	tempseq_timesecond = SeqMode_run.time->hour*3600+SeqMode_run.time->min*60+SeqMode_run.time->sec;//总的时间
	//写历史记录
	switch(*SeqMode_run.value)
	{
		case 5:
			snprintf(buffer,sizeof(buffer),"S5: %.2fml/h,%.2fml.",(float)*SeqMode_run.speed5,(float)*SeqMode_run.quantity5);
			not_first_start_write_history_info(Ev_StarInjection,EA_start,buffer);
		case 4:
			snprintf(buffer,sizeof(buffer),"S4: %.2fml/h,%.2fml.",(float)*SeqMode_run.speed4,(float)*SeqMode_run.quantity4);
			not_first_start_write_history_info(Ev_StarInjection,EA_start,buffer);
		case 3:
			snprintf(buffer,sizeof(buffer),"S3: %.2fml/h,%.2fml.",(float)*SeqMode_run.speed3,(float)*SeqMode_run.quantity3);
			not_first_start_write_history_info(Ev_StarInjection,EA_start,buffer);
		case 2:
			snprintf(buffer,sizeof(buffer),"S2: %.2fml/h,%.2fml.",(float)*SeqMode_run.speed2,(float)*SeqMode_run.quantity2);
			not_first_start_write_history_info(Ev_StarInjection,EA_start,buffer);

			snprintf(buffer,sizeof(buffer),"S1: %.2fml/h,%.2fml.  %s",(float)*SeqMode_run.speed1,(float)*SeqMode_run.quantity1,InfusionNow.drugname);
			not_first_start_write_history_info(Ev_StarInjection,EA_start,buffer);
			break;
		default:
			break;
	}	

	pressureAD = 0;

	SeqModeRun =  gt_obj_create(NULL);	
	my_set_obj_title(SeqModeRun,SeqMode_run.title);
	gt_screen_set_bgcolor(SeqModeRun, gt_color_hex(0x000000));
	gt_obj_add_event_cb(SeqModeRun, MotorRun,MY_MOTOR_RUN, NULL);
	gt_obj_add_event_cb(SeqModeRun, Timer_OneSecond,MY_ONE_SECONDS_TIME, NULL);


	
	/** btn1 */
	btn1 = gt_btn_create(SeqModeRun);
	gt_obj_set_pos(btn1, 0, 224);
	gt_obj_set_size(btn1, 122, 55);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn1, 32);
	gt_btn_set_font_family_cn(btn1,12);
	gt_btn_set_font_family_en(btn1,43);
	gt_btn_set_font_family_fl(btn1,54);
	gt_btn_set_font_align(btn1, GT_ALIGN_RIGHT_MID);
	gt_btn_set_text(btn1, title[SystemSetting.langue][1]);
	gt_btn_set_color_background(btn1, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn1, gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn1, 1);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, bolus, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab2 */
	lab2 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab2, 0, 50);
	gt_obj_set_size(lab2, 75, 35);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 24);
	gt_label_set_font_family_cn(lab2, 11);
	gt_label_set_font_family_en(lab2, 41);
	gt_label_set_font_family_fl(lab2, 53);
	gt_label_set_font_align(lab2, GT_ALIGN_LEFT);
	snprintf(buffer,sizeof(buffer),"%d/%d",sequentialnum,*SeqMode_run.value);
	gt_label_set_text(lab2, buffer);
	

	/** lab3 */
	lab3 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab3, 170, 139);
	gt_obj_set_size(lab3, 70, 35);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 24);
	gt_label_set_font_family_en(lab3, 41);
	gt_label_set_font_family_cn(lab3, 11);
	gt_label_set_font_family_fl(lab3, 53);
	gt_label_set_font_align(lab3, GT_ALIGN_RIGHT_MID);
	gt_label_set_text(lab3, "mL/h");
	

	/** lab4 */
	lab4 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab4, 0, 85);
	gt_obj_set_size(lab4, 240, 80);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 32);
	gt_label_set_font_family_en(lab4, 43);
	gt_label_set_font_family_cn(lab4, 12);
	gt_label_set_font_family_fl(lab4, 54);
	gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%.2f",(float)*SeqMode_run.speed1);
	gt_label_set_text(lab4, buffer);
	

	/** lab5 */
	lab5 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab5, 252, 50);
	gt_obj_set_size(lab5, 100, 35);
	gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab5, 24);
	gt_label_set_font_family_cn(lab5, 11);
	gt_label_set_font_family_en(lab5, 41);
	gt_label_set_font_family_fl(lab5, 53);
	gt_label_set_font_align(lab5, GT_ALIGN_LEFT);
	gt_label_set_text(lab5, title[SystemSetting.langue][2]);//品牌
	

	/** lab6 */
	lab6 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab6, 252, 127);
	gt_obj_set_size(lab6, 100, 50);
	gt_label_set_font_color(lab6, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab6, 24);
	gt_label_set_font_family_cn(lab6, 11);
	gt_label_set_font_family_en(lab6, 41);
	gt_label_set_font_family_fl(lab6, 53);
	gt_label_set_font_align(lab6, GT_ALIGN_LEFT);
	gt_label_set_text(lab6, title[SystemSetting.langue][3]);//累积量
	
	/** lab7 */
	lab7 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab7, 252, 225);
	gt_obj_set_size(lab7, 100, 30);
	gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab7, 24);
	gt_label_set_font_family_cn(lab7, 11);
	gt_label_set_font_family_en(lab7, 41);
	gt_label_set_font_family_fl(lab7, 53);
	gt_label_set_font_align(lab7, GT_ALIGN_LEFT);
	gt_label_set_text(lab7, title[SystemSetting.langue][4]);//压力
	

	/** lab8 */
	lab8 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab8, 420, 108);
	gt_obj_set_size(lab8, 60, 25);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 16);
	gt_label_set_font_family_en(lab8, 39);
	gt_label_set_font_family_cn(lab8, 9);
	gt_label_set_font_family_fl(lab8, 50);
	gt_label_set_font_align(lab8, GT_ALIGN_RIGHT);
	gt_label_set_text(lab8, "mL");
	

	/** lab9 */
	lab9 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab9, 380, 225);
	gt_obj_set_size(lab9, 100, 30);
	gt_label_set_font_color(lab9, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab9, 24);
	gt_label_set_font_family_en(lab9, 41);
	gt_label_set_font_family_cn(lab9, 11);
	gt_label_set_font_family_fl(lab9, 53);
	gt_label_set_font_align(lab9, GT_ALIGN_RIGHT);
	gt_label_set_text(lab9,  GetPressUintString(ParamSetting.PressUint));
	

	/** lab10 */
	lab10 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab10, 417, 53);
	gt_obj_set_size(lab10, 60, 35);
	gt_label_set_font_color(lab10, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab10, 24);
	gt_label_set_font_family_cn(lab10, 11);
	gt_label_set_font_family_en(lab10, 41);
	gt_label_set_font_family_fl(lab10, 53);
	gt_label_set_font_align(lab10, GT_ALIGN_RIGHT);
	gt_label_set_text(lab10,InfusionNow.tubename);
	gt_label_set_auto_scroll_single_line(lab10,true);
	
	
	/** lab11 */
	lab11 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab11, 410, 130);
	gt_obj_set_size(lab11, 70, 25);
	gt_label_set_font_color(lab11, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab11, 24);
	gt_label_set_font_family_en(lab11, 41);
	gt_label_set_font_family_cn(lab11, 11);
	gt_label_set_font_family_fl(lab11, 53);
	gt_label_set_font_align(lab11, GT_ALIGN_RIGHT);
	snprintf(buffer,sizeof(buffer),"%.2f",GetNowcumulant());
	gt_label_set_text(lab11, buffer);
	

	/** img1 */
	img1 = gt_img_create(SeqModeRun);
	gt_obj_set_pos(img1, 254, 252);
	gt_obj_set_size(img1, 20, 30);
	gt_img_set_src(img1, "f:img_46_keyboard_shift_20x30.png");

	
	/** rect1 */
	rect1 = gt_rect_create(SeqModeRun);
	gt_obj_set_pos(rect1, 0, 53);
	gt_obj_set_size(rect1, 248, 122);
	gt_obj_set_opa(rect1, GT_OPA_20);
	gt_rect_set_radius(rect1, 0);
	gt_rect_set_bg_color(rect1, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect1, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect1, 1);
	gt_rect_set_border(rect1, 0);
	my_rect_set_feedback(rect1,false);


	/** lab12 */
	lab12 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab12, 275, 259);
	gt_obj_set_size(lab12, 70, 30);
	gt_label_set_font_color(lab12, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab12, 24);
	gt_label_set_font_family_en(lab12, 41);
	gt_label_set_font_family_cn(lab12, 11);
	gt_label_set_font_family_fl(lab12, 53);
	gt_label_set_font_align(lab12, GT_ALIGN_LEFT);
	snprintf(buffer,sizeof(buffer),"%.1f",(float)PressureConversion(BlevelData[ParamSetting.BlockLevel],P_mmHg,ParamSetting.PressUint));
	gt_label_set_text(lab12, buffer);
	

	/** lab13 */
	lab13 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab13, 400, 259);
	gt_obj_set_size(lab13, 80, 30);
	gt_label_set_font_color(lab13, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab13, 24);
	gt_label_set_font_family_en(lab13, 41);
	gt_label_set_font_family_cn(lab13, 11); 
	gt_label_set_font_family_fl(lab13, 53);
	gt_label_set_font_align(lab13, GT_ALIGN_RIGHT);
	gt_label_set_text(lab13, "0");
	

	/** bar1 */
	bar1 = gt_progress_bar_create(SeqModeRun);
	gt_obj_set_pos(bar1, 254, 290);
	gt_obj_set_size(bar1, 220, 23);
	gt_progress_bar_set_start_end(bar1, 0, 100);
	gt_progress_bar_set_pos(bar1, 50);
	gt_progress_bar_set_color_act(bar1, gt_color_hex(0x00ff00));
	gt_progress_bar_set_color_ina(bar1, gt_color_hex(0xebeef5));
	gt_progress_bar_set_dir(bar1, GT_BAR_DIR_HOR_R2L);


	/** lab14 */
	lab14 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab14, 252, 175);
	gt_obj_set_size(lab14, 110, 50);
	gt_label_set_font_color(lab14, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab14, 24);
	gt_label_set_font_family_cn(lab14, 11);
	gt_label_set_font_family_en(lab14, 41);
	gt_label_set_font_family_fl(lab14, 53);
	gt_label_set_font_align(lab14, GT_ALIGN_LEFT);
	gt_label_set_text(lab14, title[SystemSetting.langue][5]);//剩余时间

	

	/** lab15 */
	lab15 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab15, 378, 202);
	gt_obj_set_size(lab15, 100, 25);
	gt_label_set_font_color(lab15, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab15, 16);
	gt_label_set_font_family_cn(lab15, 9);
	gt_label_set_font_family_en(lab15, 39);
	gt_label_set_font_family_fl(lab15, 50);
	gt_label_set_font_align(lab15, GT_ALIGN_RIGHT);
	gt_label_set_text(lab15, "h:m:s");

	

	/** lab16 */
	lab16 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab16, 354, 180);
	gt_obj_set_size(lab16, 124, 24);
	gt_label_set_font_color(lab16, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab16, 24);
	gt_label_set_font_family_cn(lab16, 11);
	gt_label_set_font_family_en(lab16, 41);
	gt_label_set_font_family_fl(lab16, 53);
	gt_label_set_font_align(lab16, GT_ALIGN_RIGHT);
	snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",SeqMode_run.time->hour,SeqMode_run.time->min,SeqMode_run.time->sec);
	gt_label_set_text(lab16,buffer);
	

	/** btn2 */
	btn2 = gt_btn_create(SeqModeRun);
	gt_obj_set_pos(btn2, 126, 224);
	gt_obj_set_size(btn2, 122, 55);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 32);
	gt_btn_set_font_family_cn(btn2,12);
	gt_btn_set_font_family_en(btn2,43);
	gt_btn_set_font_family_fl(btn2,54);
	gt_btn_set_font_align(btn2, GT_ALIGN_RIGHT_MID);
	gt_btn_set_text(btn2, title[SystemSetting.langue][6]);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn2,1);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, btn2_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	#if (VET_USE || !CH_USE) //兽用或者国外使用
	/** lab17 */
	lab17 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab17, 50, 177);
	gt_obj_set_size(lab17, 198, 44);
	gt_label_set_font_color(lab17, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab17, 24);
	gt_label_set_font_family_cn(lab17, 11);
	gt_label_set_font_family_en(lab17, 41);
	gt_label_set_font_family_fl(lab17, 53);
	gt_label_set_font_align(lab17, GT_ALIGN_CENTER_MID);
	if(InfusionNow.drugname == NULL)
		gt_label_set_text(lab17, "未选药");
	else
		gt_label_set_text(lab17, InfusionNow.drugname);
	

	/** rect7 */
	rect7 = gt_rect_create(SeqModeRun);
	gt_obj_set_pos(rect7, 50, 177);
	gt_obj_set_size(rect7, 198, 44);
	gt_obj_set_opa(rect7, GT_OPA_20);
	gt_rect_set_radius(rect7, 0);
	gt_rect_set_bg_color(rect7, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect7, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect7, 1);
	gt_rect_set_border(rect7, 0);
	gt_obj_add_event_cb(rect7, drugChoice, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	#endif

	/** svg1 */
	svg1 = gt_img_create(SeqModeRun);
	gt_obj_set_pos(svg1, 0, 177);
	gt_obj_set_size(svg1, 48, 48);
	gt_img_set_src(svg1, "f:img_electronic_locks_open_51_28_48x48.png");
	gt_obj_add_event_cb(svg1, svg1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	

	/** svg2 */
	svg2 = gt_img_create(SeqModeRun);
	gt_obj_set_pos(svg2, 0, 177);
	gt_obj_set_size(svg2, 48, 48);
	gt_img_set_src(svg2, "f:img_electronic_locks_close_51_29_48x48.png");
//	gt_obj_add_event_cb(svg2, svg2_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	gt_obj_set_visible(svg2,GT_INVISIBLE);

		/** svg3 */
	svg3 = gt_img_create(SeqModeRun);
	gt_obj_set_pos(svg3, 131, 230);
	gt_obj_set_size(svg3, 45, 40);
	gt_img_set_src(svg3, "f:img_stop2_45x40.png");
//	gt_obj_add_event_cb(svg3, svg2_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** svg4 */
	svg4 = gt_img_create(SeqModeRun);
	gt_obj_set_pos(svg4, 5, 230);
	gt_obj_set_size(svg4, 45, 40);
	gt_img_set_src(svg4, "f:img_forward_45x40.png");
//	gt_obj_add_event_cb(svg4, svg2_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


/** rect2 */
	rect2 = gt_rect_create(SeqModeRun);
	gt_obj_set_pos(rect2, 250, 53);
	gt_obj_set_size(rect2, 230, 31);
	gt_obj_set_opa(rect2, GT_OPA_20);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect2, gt_color_hex(0x778899));
	gt_rect_set_fill(rect2, 1);
	my_rect_set_feedback(rect2,false);

	/** rect3 */
	rect3 = gt_rect_create(SeqModeRun);
	gt_obj_set_pos(rect3, 250, 86);
	gt_obj_set_size(rect3, 230, 42);
	gt_obj_set_opa(rect3, GT_OPA_20);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0x778899));
	gt_rect_set_fill(rect3, 1);
	my_rect_set_feedback(rect3,false);

	/** rect4 */
	rect4 = gt_rect_create(SeqModeRun);
	gt_obj_set_pos(rect4, 250, 130);
	gt_obj_set_size(rect4, 230, 45);
	gt_obj_set_opa(rect4, GT_OPA_20);
	gt_rect_set_radius(rect4, 0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect4, gt_color_hex(0x778899));
	gt_rect_set_fill(rect4, 1);
	my_rect_set_feedback(rect4,false);

	/** rect5 */
	rect5 = gt_rect_create(SeqModeRun);
	gt_obj_set_pos(rect5, 250, 177);
	gt_obj_set_size(rect5, 230, 44);
	gt_obj_set_opa(rect5, GT_OPA_20);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect5, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect5, gt_color_hex(0x778899));
	gt_rect_set_fill(rect5, 1);
	my_rect_set_feedback(rect5,false);

	/** rect6 */
	rect6 = gt_rect_create(SeqModeRun);
	gt_obj_set_pos(rect6, 250, 223);
	gt_obj_set_size(rect6, 230, 97);
	gt_obj_set_opa(rect6, GT_OPA_20);
	gt_rect_set_radius(rect6, 0);
	gt_rect_set_bg_color(rect6, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect6, gt_color_hex(0x778899));
	gt_rect_set_fill(rect6, 1);
	my_rect_set_feedback(rect6,false);
	
	/** rect8 */
	rect8 = gt_rect_create(SeqModeRun);
	gt_obj_set_pos(rect8, 0, 177);
	gt_obj_set_size(rect8, 48, 44);
	gt_obj_set_opa(rect8, GT_OPA_20);
	gt_rect_set_radius(rect8, 0);
	gt_rect_set_bg_color(rect8, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect8, gt_color_hex(0x778899));
	gt_rect_set_fill(rect8, 1);
	// if(GetLockFlag() == true)
	// 	gt_obj_add_event_cb(rect8, svg2_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	// else
		gt_obj_add_event_cb(rect8, svg1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab18 */
	lab18 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab18, 39, 50);
	gt_obj_set_size(lab18, 80, 35);
	gt_label_set_font_color(lab18, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab18, 24);
	gt_label_set_font_family_cn(lab18, 11);
	gt_label_set_font_family_en(lab18, 41);
	gt_label_set_font_family_fl(lab18, 53);
	gt_label_set_font_align(lab18, GT_ALIGN_LEFT);
	gt_label_set_text(lab18, title[SystemSetting.langue][7]);//流速


	

	/** 待入量 */
	lab19 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab19, 380, 85);
	gt_obj_set_size(lab19, 100, 25);
	gt_label_set_font_color(lab19, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab19, 24);
	gt_label_set_font_family_en(lab19, 41);
	gt_label_set_font_family_cn(lab19, 11);
	gt_label_set_font_family_fl(lab19, 53);
	gt_label_set_font_align(lab19, GT_ALIGN_RIGHT_MID);
	snprintf(buffer,sizeof(buffer),"%.2f",(float)*SeqMode_run.quantity);
	gt_label_set_text(lab19, buffer);

	/** lab20 */
	lab20 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab20, 252, 84);
	gt_obj_set_size(lab20, 100, 30);
	gt_label_set_font_color(lab20, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab20, 24);
	gt_label_set_font_family_cn(lab20, 11);
	gt_label_set_font_family_en(lab20, 41);
	gt_label_set_font_family_fl(lab20, 53);
	gt_label_set_font_align(lab20, GT_ALIGN_LEFT_MID);
	gt_label_set_text(lab20, title[SystemSetting.langue][8]);//待入量

	

	/** lab21 */
	lab21 = gt_label_create(SeqModeRun);
	gt_obj_set_pos(lab21, 420, 156);
	gt_obj_set_size(lab21, 60, 25);
	gt_label_set_font_color(lab21, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab21, 16);
	gt_label_set_font_family_en(lab21, 39);
	gt_label_set_font_family_cn(lab21, 9);
	gt_label_set_font_family_fl(lab21, 50);
	gt_label_set_font_align(lab21, GT_ALIGN_RIGHT_MID);
	gt_label_set_text(lab21, "mL");

	/** img3 */
	img3 = gt_img_create(SeqModeRun);
	gt_obj_set_pos(img3, 10, 280);
	gt_obj_set_size(img3, 214, 30);
	gt_img_set_src(img3, "f:img_Runstrip_214x30.png");

	/** img2 */
	img2 = gt_img_create(SeqModeRun);
	gt_obj_set_pos(img2, 8+20*num, 280);
	gt_obj_set_size(img2, 19, 30);
	gt_img_set_src(img2, "f:img_Run_19x30.png");
	
	timer_run_300msec = _gt_timer_create(Timer_300mSecond,300,NULL);

	return SeqModeRun;
}

