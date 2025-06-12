#include "ui.h"
#include "up.h"


#define recttest 1
//输注设定的其他语言都还没改

const char aaatitle[5][7][50]={
            "主菜单",
            "模式选择",		// 中
			"参数设定",
			"系统设定",
			"系统维护",
			"清除累计量",
			"速度模式",

			"Main Menu",		// 英
            "Select Mode",
			"General",
			"System",
			"Maintenance",
			"Total Volume",
			"Rate Mode",

			"Menú Principal",		// 西
            "Seleccione el Modo",
			"General",
			"Sistema",
			"Mantenimiento",
			"Volumen Total",
			"Modo de Velocidad",

			"主菜單",		// 繁
            "模式選擇",
			"參數設定",
			"系統設定",
			"系統維護",
			"清除累計量",
			"速度模式",

			"Menu principal",		// 葡
            "Selecionar modo",
			"Geral",
			"Sistema",
			"Manutenção",
			"Volume Total",
			"Modo taxa"
};

/** MainScreen */
gt_obj_st * MainScreen = NULL;
gt_obj_st * head_bar = NULL;
gt_obj_st * homelab[5] = {NULL, NULL, NULL, NULL, NULL};
static _gt_timer_st * timer_main_onemin = NULL;
static gt_obj_st * Volume = NULL;
static gt_obj_st * Mode = NULL;
static gt_obj_st * System = NULL;
static gt_obj_st * General = NULL;
static gt_obj_st * Maintenance = NULL;
static gt_obj_st * modeselect = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * rect6 = NULL;

//Related statements
void create_headevent(gt_obj_st * obj);
extern gt_obj_st *  head;
extern _Bool enterkey;
extern gt_obj_st * content;
static void AAATimer_OneSecond(gt_event_st * e){


	//检测电池状态
	BattetyStatusAlarm(sensorpack.batterystatus);
	BattetyLowAndDepleteAlarm(sensorpack.batterystatus);

	//检测报警
	ALARM_Message=GetCurrentAlarm(GetNowAlarmLeve1l(&InfusionNow.glevel));	//文字报警信息 已将文字报警信息放入ADDALARM中
	GetNowAlarmMessage(&InfusionNow.alarmmsg);

	if(GetAlarmLevel(ALARM_Message)==0) //若没有报警
	{
		SetAlarmSoundFlag(FALSE);
		alarm_data.Runtime = 0;
	}
	SoundManage(GetAlarmSoundFlag(),InfusionNow.alarmmsg);  //语音播报


	//头部和本部各一个一秒的消息
	gt_event_send(gt_disp_get_scr(),MY_ONE_SECONDS_TIME,NULL);
	gt_event_send_by_id(0,MYHEAD_ONE_SECONDS_TIME,NULL);

	/*night mode*/

	//WT588F_Send_Data(0x04);

	/*静音*/
	if((AlarmSoundTimeCountDown()==0)|| (GetNewSoundAFlag()) )  //在静音超过两分钟或者新报警标志为TRUE
	{
		//system("echo 0 > /sys/class/gpio/gpio140/value");
		SetAlarmSoundFlag(FALSE);
		SetNewSoundAFlag(FALSE);
		alarm_data.Runtime = 0;
	}

	/*电池耗尽关机*/
	if(DEPLETETimeCountDown()==0)
	{
		SetDEPLETEFlag(FALSE);
		//Write_Record_Events(EA_Shutdown,EA_Shutdown,NULL);
		ClearAllAlarm();
		//SendAckPackData(PWNID,ACK_CMD_PWN_CLOSE,0);
	}

}




/** enter modeselect */
static void mode_select(gt_event_st * e) {
	#if VP30
	gt_disp_stack_load_scr_anim(GT_SCR_ID_1, GT_SCR_ANIM_TYPE_NONE, 300, 0, true);
	#else
	gt_disp_stack_load_scr_anim(GT_SCR_ID_6, GT_SCR_ANIM_TYPE_NONE, 300, 0, true);
	#endif
}

/** EnterParamSetting */
static void EnterParam(gt_event_st * e) {
	gt_disp_stack_load_scr_anim(GT_SCR_ID_2, GT_SCR_ANIM_TYPE_NONE, 300, 0, true);
}

/** EnterSystemSetting */
static void rect4_0_cb(gt_event_st * e) {
	gt_disp_stack_load_scr_anim(GT_SCR_ID_3, GT_SCR_ANIM_TYPE_NONE, 300, 0, true);
}

/** maintenance */
static void rect5_0_cb(gt_event_st * e) {
	//要修改成进入键盘页面
	gt_disp_stack_load_scr_anim(GT_SCR_ID_4, GT_SCR_ANIM_TYPE_NONE, 300, 0, true);
}

/** ClearVolume */
static void rect6_0_cb(gt_event_st * e) {
	gt_disp_stack_load_scr_anim(GT_SCR_ID_5, GT_SCR_ANIM_TYPE_NONE, 300, 0, true);
}


static void EventUpdata(gt_event_st * e){

	//关机
	if(atoi(e->param) == 999)
	{
		//printf("enter main eventupdata\n");
		if(judgeIsRunScreen() || enterkey == true) //运行和键盘界面不能关机
		{
			return ;
		}
		//保存当前的窗口，进入关机界面
		if(gt_disp_get_scr() != shutdown)
		{
			gt_disp_stack_load_scr_anim(GT_SCR_ID_100, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
		}
		else
		{
			gt_disp_stack_go_back(1);
		}
	}

	else if(atoi(e->param) == 888)
	{
		vtaskmanage(1);
//		DeviceFlag = DEVICE_STOP;
//		vtaskmanage(1);
//		gpio_bits_reset(GPIOC,GPIO_PINS_13);
	}

}

gt_obj_st * gt_init_MainScreen(void)
{

	MainScreen =  gt_obj_create(NULL);
	my_set_obj_title(MainScreen,aaatitle[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(MainScreen, gt_color_hex(0x000000));
	gt_obj_add_event_cb(MainScreen,EventUpdata,MY_EVENT_UPDATA,NULL);

	head_bar = gt_obj_create(MainScreen);


	//gt_disp_st * temp1 = gt_disp_get_default();
	#if 0
	gt_obj_st *temp_obj = gt_obj_create(gt_disp_get_layer_top());
	gt_btn_create(temp_obj);
	#endif
	//create_head(temp1->layer_top,aaatitle[SystemSetting.langue][0]);

	//初始化无操作报警
	InfusionNow.ReminderFlag = 1;
	create_headevent(MainScreen);

	/** Volume */
	Volume = gt_img_create(MainScreen);
	gt_obj_set_pos(Volume, 301, 190);
	gt_obj_set_size(Volume, 60, 60);
	gt_img_set_src(Volume, "f:img_006_60x60.png");

	/** select Mode */
	Mode = gt_img_create(MainScreen);
	gt_obj_set_pos(Mode, 77, 65);
	gt_obj_set_size(Mode, 60, 60);
	gt_img_set_src(Mode, "f:img_001_60x60.png");

	/** SystemSetting */
	System = gt_img_create(MainScreen);
	gt_obj_set_pos(System, 362, 65);
	gt_obj_set_size(System, 58, 60);
	gt_img_set_src(System, "f:img_004_60x60.png");

	/** GeneralSetting */
	General = gt_img_create(MainScreen);
	gt_obj_set_pos(General, 218, 65);
	gt_obj_set_size(General, 60, 60);
	gt_img_set_src(General, "f:img_003_60x60.png");
	gt_obj_add_event_cb(General, EnterParam, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** Maintenance */
	Maintenance = gt_img_create(MainScreen);
	gt_obj_set_pos(Maintenance, 130, 190);
	gt_obj_set_size(Maintenance, 60, 60);
	gt_img_set_src(Maintenance, "f:img_005_60x60.png");


	/** lab1 */
	/*清除累积量*/
	homelab[0] = gt_label_create(MainScreen);
	gt_obj_set_pos(homelab[0], 239, 250);
	gt_obj_set_size(homelab[0], 185, 70);
	gt_label_set_font_color(homelab[0], gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(homelab[0], 32);
		gt_label_set_font_family_cn(homelab[0], 12);
		gt_label_set_font_family_en(homelab[0], 43);
		gt_label_set_font_family_fl(homelab[0], 54);
	}
	else
	{
		gt_label_set_font_size(homelab[0], 24);
		gt_label_set_font_family_cn(homelab[0], 11);
		gt_label_set_font_family_en(homelab[0], 41);
		gt_label_set_font_family_fl(homelab[0], 53);
	}
	gt_label_set_font_align(homelab[0], GT_ALIGN_CENTER_MID);
	gt_label_set_text(homelab[0], aaatitle[SystemSetting.langue][5]);
	gt_obj_add_event_cb(homelab[0], rect6_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

#if VP30
	/** lab3 */
	/** 模式选择-lab */
	homelab[2] = gt_label_create(MainScreen);
	gt_obj_set_pos(homelab[2], 31, 127);
	gt_obj_set_size(homelab[2], 150, 70);
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(homelab[2], 32);
		gt_label_set_font_family_cn(homelab[2], 12);
		gt_label_set_font_family_en(homelab[2], 43);
		gt_label_set_font_family_fl(homelab[2], 54);
	}
	else
	{
		gt_label_set_font_size(homelab[2], 24);
		gt_label_set_font_family_cn(homelab[2], 11);
		gt_label_set_font_family_en(homelab[2], 41);
		gt_label_set_font_family_fl(homelab[2], 53);
	}
	gt_label_set_font_color(homelab[2], gt_color_hex(0xffffff));
	gt_label_set_font_align(homelab[2], GT_ALIGN_CENTER_MID);
	gt_label_set_text(homelab[2], aaatitle[SystemSetting.langue][1]);
	gt_obj_add_event_cb(homelab[2], mode_select, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

#else
	/** lab3 */
	/** 速度模式-lab */
	homelab[2] = gt_label_create(MainScreen);
	gt_obj_set_pos(homelab[2], 31, 127);
	gt_obj_set_size(homelab[2], 150, 70);
	gt_label_set_font_family_cn(homelab[2], 12);
	gt_label_set_font_family_en(homelab[2], 42);
	gt_label_set_font_family_fl(homelab[2], 54);
	gt_label_set_font_color(homelab[2], gt_color_hex(0xffffff));
	gt_label_set_font_size(homelab[2], 32);
	gt_label_set_font_align(homelab[2], GT_ALIGN_CENTER_MID);
	gt_label_set_text(homelab[2], aaatitle[SystemSetting.langue][6]);
	gt_obj_add_event_cb(homelab[2], mode_select, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

#endif
	/** lab4 */
	/** 参数设定-lab */
	homelab[3] = gt_label_create(MainScreen);
	gt_obj_set_pos(homelab[3], 181, 127);
	gt_obj_set_size(homelab[3], 138, 70);
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(homelab[3], 32);
		gt_label_set_font_family_cn(homelab[3], 12);
		gt_label_set_font_family_en(homelab[3], 43);
		gt_label_set_font_family_fl(homelab[3], 54);
	}
	else
	{
		gt_label_set_font_size(homelab[3], 24);
		gt_label_set_font_family_cn(homelab[3], 11);
		gt_label_set_font_family_en(homelab[3], 41);
		gt_label_set_font_family_fl(homelab[3], 53);
	}
	gt_label_set_font_color(homelab[3], gt_color_hex(0xffffff));
	gt_label_set_font_align(homelab[3], GT_ALIGN_CENTER_MID);
	gt_label_set_text(homelab[3], aaatitle[SystemSetting.langue][2]);
	gt_obj_add_event_cb(homelab[3], EnterParam, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab5 */
	/** 系统设定-lab */
	homelab[4] = gt_label_create(MainScreen);
	gt_obj_set_pos(homelab[4], 320, 127);
	gt_obj_set_size(homelab[4], 142, 70);
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(homelab[4], 32);
		gt_label_set_font_family_cn(homelab[4], 12);
		gt_label_set_font_family_en(homelab[4], 43);
		gt_label_set_font_family_fl(homelab[4], 54);
	}
	else
	{
		gt_label_set_font_size(homelab[4], 24);
		gt_label_set_font_family_cn(homelab[4], 11);
		gt_label_set_font_family_en(homelab[4], 41);
		gt_label_set_font_family_fl(homelab[4], 53);
	}
	gt_label_set_font_color(homelab[4], gt_color_hex(0xffffff));
	gt_label_set_font_align(homelab[4], GT_ALIGN_CENTER_MID);
	gt_label_set_text(homelab[4], aaatitle[SystemSetting.langue][3]);
	gt_obj_add_event_cb(homelab[4], rect4_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab7 */
	/** 系统维护-lab */
	homelab[1] = gt_label_create(MainScreen);
	gt_obj_set_pos(homelab[1], 65, 250);
	gt_obj_set_size(homelab[1], 172, 70);
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(homelab[1], 32);
		gt_label_set_font_family_cn(homelab[1], 12);
		gt_label_set_font_family_en(homelab[1], 43);
		gt_label_set_font_family_fl(homelab[1], 54);
	}
	else
	{
		gt_label_set_font_size(homelab[1], 24);
		gt_label_set_font_family_cn(homelab[1], 11);
		gt_label_set_font_family_en(homelab[1], 41);
		gt_label_set_font_family_fl(homelab[1], 53);
	}
	gt_label_set_font_color(homelab[1], gt_color_hex(0xffffff));
	gt_label_set_font_align(homelab[1], GT_ALIGN_CENTER_MID);
	gt_label_set_text(homelab[1], aaatitle[SystemSetting.langue][4]);
	gt_obj_add_event_cb(homelab[1], rect5_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** modeselect */
	modeselect = gt_rect_create(MainScreen);
	gt_obj_set_pos(modeselect, 56, 70);
	gt_obj_set_size(modeselect, 100, 94);
	gt_obj_set_opa(modeselect, GT_OPA_0);
	gt_rect_set_radius(modeselect, 0);
	gt_rect_set_bg_color(modeselect, gt_color_hex(0xffffff));
	gt_rect_set_color_border(modeselect, gt_color_hex(0xffffff));
	gt_rect_set_fill(modeselect, 0);
	gt_rect_set_border(modeselect, 0);
	gt_obj_add_event_cb(modeselect, mode_select, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** param */
	rect3 = gt_rect_create(MainScreen);
	gt_obj_set_pos(rect3, 203, 82);
	gt_obj_set_size(rect3, 93, 79);
	gt_obj_set_opa(rect3, GT_OPA_0);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect3, 0);
	gt_rect_set_border(rect3, 0);
	gt_obj_add_event_cb(rect3, EnterParam, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** systemsetting */
	rect4 = gt_rect_create(MainScreen);
	gt_obj_set_pos(rect4, 345, 78);
	gt_obj_set_size(rect4, 91, 86);
	gt_obj_set_opa(rect4, GT_OPA_0);
	gt_rect_set_radius(rect4, 0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect4, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect4, 1);
	gt_rect_set_border(rect4, 0);
	gt_obj_add_event_cb(rect4, rect4_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect5 */
	rect5 = gt_rect_create(MainScreen);
	gt_obj_set_pos(rect5, 112, 190);
	gt_obj_set_size(rect5, 93, 96);
	gt_obj_set_opa(rect5, GT_OPA_0);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect5, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect5, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect5, 1);
	gt_rect_set_border(rect5, 0);
	gt_obj_add_event_cb(rect5, rect5_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect6 */
	rect6 = gt_rect_create(MainScreen);
	gt_obj_set_pos(rect6, 269, 191);
	gt_obj_set_size(rect6, 122, 100);
	gt_obj_set_opa(rect6, GT_OPA_0);
	gt_rect_set_radius(rect6, 0);
	gt_rect_set_bg_color(rect6, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect6, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect6, 1);
	gt_rect_set_border(rect6, 0);
	gt_obj_add_event_cb(rect6, rect6_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/**********************Other Message**********************************/


	/**********************************************************************/
	timer_main_onemin   =  _gt_timer_create(AAATimer_OneSecond,1000,NULL);


	return MainScreen;
}

