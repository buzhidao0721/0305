
#include "ui.h"



/** logo */
gt_obj_st * Logo = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * clock1 = NULL;
static gt_obj_st * head = NULL;
gt_obj_st * RightVoltagevalue  =  NULL;				//电量百分比
gt_obj_st * RightTime  =  NULL;						//时间
gt_obj_st * RightVoltagevalueimg  =  NULL;			//电量图标
gt_obj_st * Rightwarning  =  NULL;					//报警信息
gt_obj_st * content  =  NULL;						//主菜单
gt_obj_st * Mute  =  NULL;							//静音图标
gt_obj_st * mute = NULL;							//静音信息
gt_obj_st * BlackWarning = NULL;					//普通报警背景
gt_obj_st * WhiteWarning= NULL;						//高级报警背景
extern int AlarmPause;
extern _Bool NewALARMFLAG;
extern _Bool WarningFlag;							//报警暂停标志
extern int warning;
static const gt_scr_list_st gt_scr_list[]={
	{GT_SCR_ID_HOME,gt_init_MainScreen},
	{GT_SCR_ID_1,gt_init_ModeSelect}, 
	{GT_SCR_ID_2,gt_init_ParamSetting1},
	{GT_SCR_ID_3,gt_init_SystemSetting1},
	{GT_SCR_ID_4,gt_init_screen_keyBoard_PassWord},
	{GT_SCR_ID_5,gt_init_ClearAccumVol},
	{GT_SCR_ID_6,gt_init_SpeedMode},
	{GT_SCR_ID_7,gt_init_TimeMode},
	{GT_SCR_ID_8,gt_init_WeightMode},
	{GT_SCR_ID_9,gt_init_SeqMode1},
	{GT_SCR_ID_10,gt_init_DripMode},
	{GT_SCR_ID_11,NULL},
	{GT_SCR_ID_12,NULL},
	{GT_SCR_ID_13,NULL},
	{GT_SCR_ID_14,NULL},
	{GT_SCR_ID_15,NULL},
	{GT_SCR_ID_16,gt_init_DrugChoice},
	{GT_SCR_ID_17,gt_init_WeightMode2},
	{GT_SCR_ID_18,gt_init_SeqMode2},
	{GT_SCR_ID_19,NULL},
	{GT_SCR_ID_20,NULL},
	{GT_SCR_ID_21,gt_init_ParamSetting2},
	{GT_SCR_ID_22,gt_init_ParamSetting3},
	{GT_SCR_ID_23,NULL},
	{GT_SCR_ID_24,gt_init_PressureNumSel},
	{GT_SCR_ID_25,gt_init_PressureUnit},
	{GT_SCR_ID_26,gt_init_PurgeSizeSetting},
	{GT_SCR_ID_27,NULL},
	{GT_SCR_ID_28,NULL},
	{GT_SCR_ID_29,NULL},
	{GT_SCR_ID_30,gt_init_TimeToday_KeyBoard},
	{GT_SCR_ID_31,gt_init_SystemSetting2},
	{GT_SCR_ID_32,gt_init_HistoryView},
	{GT_SCR_ID_33,gt_init_Version},
	{GT_SCR_ID_34,gt_init_NightSetting},
	{GT_SCR_ID_35,NULL},
	{GT_SCR_ID_36,gt_init_AutoCalibration},
	{GT_SCR_ID_37,NULL},
	{GT_SCR_ID_38,NULL},
	{GT_SCR_ID_39,NULL},
	{GT_SCR_ID_40,NULL},
	{GT_SCR_ID_41,gt_init_Maintenance1_1},
	{GT_SCR_ID_42,gt_init_Maintenance1_2},
	{GT_SCR_ID_43,NULL},
	{GT_SCR_ID_44,NULL},
	{GT_SCR_ID_45,NULL},
	{GT_SCR_ID_46,gt_init_Maintenance2_1},
	{GT_SCR_ID_47,gt_init_Maintenance2_2},
	{GT_SCR_ID_48,gt_init_DrugDelete},
	{GT_SCR_ID_49,gt_init_DeleteBrand},
	{GT_SCR_ID_50,gt_init_AccuracyCalibrate1},
	{GT_SCR_ID_51,gt_init_AccuracyCalibrate2},
	{GT_SCR_ID_52,gt_init_AccuracyCalibrate3},
	{GT_SCR_ID_53,gt_init_AccuracyCalibrate4},
	{GT_SCR_ID_54,gt_init_PressureCalibrate1},
	{GT_SCR_ID_55,gt_init_PressureCalibrate2},
	{GT_SCR_ID_56,gt_init_ExportHistory},
	{GT_SCR_ID_57,gt_init_RestoreFactory},
	{GT_SCR_ID_58,gt_init_SystemLanguageSetting},
	{GT_SCR_ID_59,gt_init_SystemDataTimeSetting},
	{GT_SCR_ID_60,gt_init_SystemCheck},
	{GT_SCR_ID_61,gt_init_AccuracyCalibrate2_1},
	{GT_SCR_ID_62,gt_init_SensorMonitor},
	{GT_SCR_ID_63,gt_init_DeleteHistory},
	{GT_SCR_ID_64,NULL},
	{GT_SCR_ID_65,gt_init_PowerOff},
	{GT_SCR_ID_66,gt_init_InfusionSet},
	{GT_SCR_ID_67,gt_init_DrugSet},
	{GT_SCR_ID_68,gt_init_AccuracyCalibrate},
	{GT_SCR_ID_69,gt_init_AutoAccuracyCalibrate1},
	{GT_SCR_ID_70,gt_init_AutoAccuracyCalibrate2},
	{GT_SCR_ID_71,gt_init_AutoAccuracyCalibrate3},
	{GT_SCR_ID_72,gt_init_AutoAccuracyCalibrate4},
	{GT_SCR_ID_73,NULL},
	{GT_SCR_ID_74,gt_init_UltrasonicTesting},
	{GT_SCR_ID_75,gt_init_System_Upgrade},
	{GT_SCR_ID_76,NULL},
	{GT_SCR_ID_77,NULL},
	{GT_SCR_ID_78,NULL},
	{GT_SCR_ID_79,NULL},
	{GT_SCR_ID_80,gt_init_Screen_KeyBoard_Int},
	{GT_SCR_ID_81,gt_init_screen_keyBoard_float},
	{GT_SCR_ID_82,gt_init_TimeKeyBoard},
	{GT_SCR_ID_83,gt_init_Screen_KeyBoard_Soft},
	{GT_SCR_ID_84,gt_init_Standby},
	{GT_SCR_ID_85,gt_init_Purge},
	{GT_SCR_ID_86,gt_init_PurgeRun},
	{GT_SCR_ID_87,gt_init_BrandChoice},
	{GT_SCR_ID_88,gt_init_BrandChoice2},
	{GT_SCR_ID_89,gt_init_DoseUnit},
	{GT_SCR_ID_90,gt_init_KVORun},
	{GT_SCR_ID_91,gt_init_DrugUnit},
	{GT_SCR_ID_92,gt_init_GeneralBolus},
	{GT_SCR_ID_93,gt_init_GeneralBolusRun},
	{GT_SCR_ID_94,gt_init_SeqBolus},
	{GT_SCR_ID_95,gt_init_SeqBolusRun},
	{GT_SCR_ID_96,gt_init_SpeedAndTimeModeRun},
	{GT_SCR_ID_97,gt_init_WeightModeRun},
	{GT_SCR_ID_98,gt_init_SeqModeRun},
	{GT_SCR_ID_99,gt_init_DripModeRun},
	{GT_SCR_ID_100,gt_init_shutdown},
};


//报警音暂停 关闭
static void btn_callback(gt_event_st * e){

    #if 1
	if(GetAlarmLevel(ALARM_Message) == H_ALARM){

		return;

	}
	else{
		warning = 1;
		if((80 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 100))
			gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_4_55x30.png");
		else if((60 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 80))
			gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_3_55x30.png");
		else if((40 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 60))
			gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_2_55x30.png");
		else if((20 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 40))
			gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_1_55x30.png");
		else if((5 <  sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 20))
			gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_0_55x30.png");
		else if((0 <=  sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 5))
			gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_00_50x30.png");
		else
			gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_5_55x30.png");
		gt_status_bar_set_bg_color(gt_color_hex(0x000000));
		gt_status_bar_set_font_color(gt_color_hex(0xffffff));  
		gt_obj_set_visible(Mute,GT_INVISIBLE);
		gt_obj_set_visible(mute,GT_INVISIBLE);
		gt_obj_set_visible(BlackWarning,GT_INVISIBLE);
		gt_obj_set_visible(WhiteWarning,GT_INVISIBLE);
		gt_obj_set_visible(Rightwarning ,GT_INVISIBLE);
		gt_obj_set_visible(content,GT_VISIBLE);
	}



    if(JudgedYesNoAlarm(ALARM_NO_OPERATION))
    { 
        InfusionNow.ReminderFlag=0;
        SetNoOperFunctionTimeAlarm(ParamSetting.NoOperationTime);
    }
    ClearAlarm(ALARM_NO_OPERATION);
    #if VET_USE
    if(JudgedYesNoAlarm(ALARM_NET_POWER_OFF))
    {
        ClearAlarm(ALARM_NET_POWER_OFF);
    }
    #endif
    /*if((GetNowAlarmLeve12()!=H_ALARM)&&(GetNowAlarmLeve12()!=M_ALARM)&&(GetNowAlarmLeve12()!=L_ALARM))
    {
        ClearLowAlarm();
    }*/
    
    alarmflag=AlarmSoundSwitch(InfusionNow.glevel,JudgedYesNoAlarm(ALARM_BATTERY_DEPLETE)); //静音   灭灯
    AlarmPause = 2;
    if(alarmflag!=4)
    {
        if(alarmflag==3)
        {
            CleargHintAlarm(); //清除提示信息
			NewALARMFLAG = FALSE;
			gt_obj_set_visible(Mute,GT_VISIBLE);
        }
        else if(alarmflag==5)
        {
            ClearLowAlarm();
			NewALARMFLAG = FALSE;
            gt_obj_set_visible(Mute,GT_VISIBLE);
        }
        
        #if wait
        SendMessage(hWnd,MSG_CLOSE,0,0);
        #endif
    }
	
	
		#endif
}


/** 返回 */
static void exitlogo(gt_event_st * e) {

	char buffer[50];

	//喇叭、灯、蜂鸣器

	
	
	WT588F_Send_Data(0x04);  //bi
	led_on(ARM_RLED);
	delay_ms(500);

	WT588F_Send_Data(0x04);
	led_off(ARM_RLED);
	led_on(ARM_YLED);
	WT588F_Send_Data(0x04);
	delay_ms(500);

	TMC2226_MotorRun(1,0,2000);
	delay_ms(1500);
	TMC2226_MotorStop();

	BeepStart();
	led_off(ARM_YLED);
	led_on(M4_RLED);
	WT588F_Send_Data(0x04);

	delay_ms(500);
	BeepStop();
	led_off(M4_RLED);
	

	ObDefValue();
	//gt_disp_stack_load_scr(gt_init_BootUp);

	/** status_bar1 */
	head = gt_status_bar_create(true);
	gt_status_bar_set_height(50);
	gt_status_bar_set_scale(200, 180, 110);
	gt_status_bar_show_bg(true);
	gt_status_bar_set_bg_color(gt_color_hex(0x000000));
	//strcpy(buffer,str);
	//content = gt_status_bar_left_add_text(buffer,80);
	
	if(SystemSetting.langue == Chinese)
		content = gt_status_bar_left_add_text("主菜单",260);
	else if(SystemSetting.langue == English)
		content = gt_status_bar_left_add_text("Main Menu",260);
	else if(SystemSetting.langue == Spanish)
		content = gt_status_bar_left_add_text("Menú Principal",260);
	else if(SystemSetting.langue == Chinese2)
		content = gt_status_bar_left_add_text("主菜單",260);
	else if(SystemSetting.langue == Portuguese)
		content = gt_status_bar_left_add_text("Menu principal",260);

	gt_label_set_auto_scroll_single_line(content,true);

	// gt_status_bar_custom_add_icon("f:img_button_130x47.png");

	if(SystemSetting.langue == Chinese)
 		mute = gt_status_bar_custom_add_text("报警音暂停", 140);
	else if(SystemSetting.langue == English)
 		mute = gt_status_bar_custom_add_text("Audio Pause", 140);
	else if(SystemSetting.langue == Spanish)
 		mute = gt_status_bar_custom_add_text("Pausa de Audio", 140);
	else if(SystemSetting.langue == Chinese2)
 		mute = gt_status_bar_custom_add_text("報警音暫停", 140);
	else if(SystemSetting.langue == Portuguese)
 		mute = gt_status_bar_custom_add_text("Pausa de alarme", 140);

	gt_obj_set_visible(mute ,GT_INVISIBLE);
	gt_obj_set_pos(mute,2,0);
	BlackWarning = gt_status_bar_custom_add_icon("f:img_BlackWarning_135x48.png");
	WhiteWarning = gt_status_bar_custom_add_icon("f:img_WhiteWarning_135x50.png");
	gt_obj_set_pos(BlackWarning,2,0);
	gt_obj_set_pos(WhiteWarning,2,0);
	gt_obj_set_visible(BlackWarning,GT_INVISIBLE);
	gt_obj_set_visible(WhiteWarning,GT_INVISIBLE);
	//gt_obj_set_visible(gt_status_bar_custom_add_icon("f:img_button_130x47.png") ,GT_INVISIBLE);
	gt_obj_add_event_cb(BlackWarning, btn_callback, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	gt_obj_add_event_cb(WhiteWarning, btn_callback, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	if(SystemSetting.langue == Chinese)
		Rightwarning = gt_status_bar_custom_add_text("网电源脱落",150);
	else if(SystemSetting.langue == English)
		Rightwarning = gt_status_bar_custom_add_text("No AC Power",150);
	else if(SystemSetting.langue == Spanish)
		Rightwarning = gt_status_bar_custom_add_text("Sin Fuente de CA",150);
	else if(SystemSetting.langue == Chinese2)
		Rightwarning = gt_status_bar_custom_add_text("網電源脫落",150);
	else if(SystemSetting.langue == Portuguese)
		Rightwarning = gt_status_bar_custom_add_text("Sem alimentação eletrica",150);

	gt_obj_set_pos(Rightwarning,137,0);
	gt_obj_set_visible(Rightwarning,GT_INVISIBLE);
	snprintf(buffer,sizeof(buffer),"%d%%%%",sensorpack.voltagevalue);
	RightVoltagevalue = gt_status_bar_custom_add_text(buffer, 60);
	gt_obj_set_pos(RightVoltagevalue,420,0);

    //电池电量百分比显示
 
	if((80 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 100))
        RightVoltagevalueimg = gt_status_bar_custom_add_icon("f:img_battery_4_55x30.png");
	else if((60 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 80))
        RightVoltagevalueimg = gt_status_bar_custom_add_icon("f:img_battery_3_55x30.png");
	else if((40 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 60))
        RightVoltagevalueimg = gt_status_bar_custom_add_icon("f:img_battery_2_55x30.png");
	else if((20 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 40))
        RightVoltagevalueimg = gt_status_bar_custom_add_icon("f:img_battery_1_55x30.png");
	else if((5 <  sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 20))
        RightVoltagevalueimg = gt_status_bar_custom_add_icon("f:img_battery_0_55x30.png");
	else if((0 <=  sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 5))
        RightVoltagevalueimg = gt_status_bar_custom_add_icon("f:img_battery_00_50x30.png");
	else
		RightVoltagevalueimg = gt_status_bar_custom_add_icon("f:img_battery_5_55x30.png");
	gt_obj_set_pos(RightVoltagevalueimg,365,8);
	Mute = gt_status_bar_custom_add_icon("f:img_AudioPause_30x30.png");
	gt_obj_set_pos(Mute,330,8);
	gt_obj_set_visible(Mute,GT_INVISIBLE);
	rtc_time_get();
	snprintf(buffer,sizeof(buffer),"%02d:%02d",calendar.hour,calendar.min);
	//RightTime = gt_status_bar_right_add_text(buffer, 60);

	RightTime = gt_status_bar_custom_add_text(buffer, 70);
	gt_obj_set_pos(RightTime,270,3);


	gt_status_bar_set_font_size(24);
	gt_status_bar_set_font_family_cn(11);
	gt_status_bar_set_font_family_fl(53);
	// if(SystemSetting.langue == Spanish ||SystemSetting.langue == Portuguese)	
	// 	gt_status_bar_set_font_family_en(30);
	// else
	gt_status_bar_set_font_family_en(41);
	gt_status_bar_set_font_gray(1);
	gt_status_bar_set_font_color(gt_color_hex(0xffffff));
	gt_status_bar_set_font_thick_cn(22);
	gt_status_bar_set_font_thick_en(22);
	
	gt_scr_stack_register_id_list(gt_scr_list,sizeof(gt_scr_list)/sizeof(gt_scr_list[0]),20);
	gt_scr_stack_set_home_scr_id(GT_SCR_ID_HOME,true);
	gt_disp_stack_load_scr(GT_SCR_ID_HOME);

}

gt_obj_st * gt_init_Logo(void)
{
	Logo = gt_obj_create(NULL);
	gt_screen_set_bgcolor(Logo, gt_color_hex(0x000000));
	img1 = NULL;
	clock1 = NULL;
	head = NULL;

	#if fydb
	img1 = gt_img_create(Logo);
	gt_obj_set_pos(img1, 0, 0);
	gt_obj_set_size(img1, 480, 320);
	gt_img_set_src(img1, "f:img_fydb_480x320.png");

	#elif zhongke
	/** img1 */
	img1 = gt_img_create(Logo);
	gt_obj_set_pos(img1, 0, 0);
	gt_obj_set_size(img1, 480, 320);
	gt_img_set_src(img1,  "f:img_zhongke_480x320.png");
	#elif yiye
	/** img1 */
	img1 = gt_img_create(Logo);
	gt_obj_set_pos(img1, 0, 0);
	gt_obj_set_size(img1, 480, 320);
	gt_img_set_src(img1, "f:img_yiye_480x320.png");
	#elif ansha
	img1 = gt_img_create(Logo);
	gt_obj_set_pos(img1, 0, 0);
	gt_obj_set_size(img1, 480, 320);
	gt_img_set_src(img1, "f:img_ansha_480x320.png");
	#elif zhongxing_en
	/** img1 */
	img1 = gt_img_create(Logo);
	gt_obj_set_pos(img1, 0, 0);
	gt_obj_set_size(img1, 480, 320);
	gt_img_set_src(img1, "f:img_zhongxing_ch_480x320.png");
	#endif


	clock1 = gt_clock_create(Logo);
	gt_obj_set_pos(clock1, 201, 150);
	gt_obj_set_size(clock1, 153, 38);
	gt_clock_set_font_color(clock1, gt_color_hex(0xffffff));
	gt_clock_set_font_size(clock1, 24);
	gt_clock_set_font_align(clock1, GT_ALIGN_LEFT);
	gt_clock_set_alert_time(clock1, 0, 0, 0);
	gt_clock_set_mode(clock1, GT_CLOCK_MODE_COUNTDOWN);
	gt_clock_set_time(clock1, 00, 00, 01);
	gt_clock_start(clock1);
	gt_clock_set_alert_cb(clock1, exitlogo, NULL);
	gt_obj_set_visible(clock1,GT_INVISIBLE);

	return Logo;
}

