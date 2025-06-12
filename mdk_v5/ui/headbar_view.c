#include "headbar_view.h"
#include "up.h"
#include "ui.h"
#include "battery_manage.h"

static const char title[5][2][50]={
    "报警音暂停",
    "报警关闭",

    "Audio Pause",
    "Alarm Off",

    "Pausa de Audio",
    "Apagado de Audio",
    
    "報警音暫停",
    "報警關閉",
    
    "Pausa de alarme",
    "Alarme desligado"

};

/* 差 报警音暂停的图标*/








_Bool enterkey = false; 
gt_obj_st * headlabel  =  NULL;
gt_obj_st * headrect  =  NULL;
gt_obj_st * headclock  =  NULL;
static gt_obj_st * head = NULL;
extern gt_obj_st * RightVoltagevalue;
extern gt_obj_st * RightTime;
extern gt_obj_st * Rightwarning;
extern gt_obj_st * RightVoltagevalueimg;
extern gt_obj_st * content;
extern gt_obj_st * Mute;
extern gt_obj_st * mute;
extern gt_obj_st * BlackWarning;					//普通报警背景
extern gt_obj_st * WhiteWarning;						//高级报警背景

extern _Bool LoadingCompleted;
int AlarmPause = 0;                                 //消警倒计时//min
char buffer[50];
int history = 0;
int warning = 0;
static int MTclock=0; 
static uint32_t maxDownPressure = 0;
static uint32_t minDownPressure = 0xFFFF;
static uint32_t DownPressureTime = 0;

#define PRESSURE_DELTA_THRESHOLD  100   // 阈值设为50
#define PRESSURE_MONITOR_TIME     10  

void pressure_monitor_reset(void)
{
    maxDownPressure = 0;
    minDownPressure = 0xFFFF;
    DownPressureTime = 0;
}

static void OneSecond(gt_event_st * e){ 
	char buff[50];
    static int clock; //每1min发一个消息

    gt_status_bar_custom_change_text(RightTime,buffer);
	LoadingCompleted = TRUE;
    if(enterkey == false) //若不在键盘界面          前面再加一个标志判断是否消除警告来判断是否需要刷新
    {
        //每一分钟发次消息
  
        if(++clock > 60)
        {
            clock=0;
            //时间
            if(AlarmPause != 0)
                AlarmPause--;
            //电池电量百分比显示
            snprintf(buffer,sizeof(buffer),"%d%%%%",sensorpack.voltagevalue);
            gt_status_bar_custom_change_text(RightVoltagevalue,buffer);
            rtc_time_get();
            snprintf(buffer,sizeof(buffer),"%02d:%02d",calendar.hour,calendar.min);
            gt_event_send(head,MYHEAD_ONE_MIN_TIME, NULL);
        }
        /*检测是否开启自动关机*/
		if(ParamSetting.AutoOff == true)
		{
			if(OffTimeCountDown(ParamSetting.AutoOff,ParamSetting.AutoOffTime) == 0)
			{
				if(MotorControl.status == MOTOR_STOP)
					vtaskmanage(1);
			}
		}
        /********************************判断电池状态******************************************/
        static int lastbatflag; //记录上次电池的状态
        if(lastbatflag != sensorpack.batterystatus) //当这次状态和上次不一样时
        {
            if(ALARM_Message>0)
            {
                switch(sensorpack.batterystatus)
                {
                    case 1:
                        //充满
                        //让电池框变成绿色
                        gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_4_55x30.png");
                        break;
                    case 2:
                        //充电中
                        //让电池框变成绿色加图标
                        gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_5_55x30.png");
                        break;
                    case 3:
                        //脱落
                        //让电池框变成红色
                        gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_00_50x30.png");
                        break;
                    case 4:
                        //放电中
                        //让电池框变成白色
                        if((80 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 100))
                            gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_4_55x30.png");
                        else if((60 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 80))
                            gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_3_55x30.png");
                        else if((40 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 60))
                            gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_Warningbattery_2_55x30.png");
                        else if((20 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 40))
                            gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_1_55x30.png");
                        else if((5 <=  sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 20))
                            gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_0_55x30.png");
                        break;
                } 
            }
            else
            {
                switch(sensorpack.batterystatus)
                {
                    case 1:
                        //充满
                        //让电池框变成绿色
                        gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_5_55x30.png");
                        break;
                    case 2:
                        //充电中
                        //让电池框变成绿色加图标
                        gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_5_55x30.png");
                        break;
                    case 3:
                        //脱落
                        //让电池框变成红色
                        gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_00_50x30.png");
                        break;
                    case 4:
                        //放电中
                        //让电池框变成白色
                        if(warning == 2)
                        {
                           if((80 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 100))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_4_55x30.png");
                            else if((60 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 80))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_3_55x30.png");
                            else if((40 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 60))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_Warningbattery_2_55x30.png");
                            else if((20 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 40))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_1_55x30.png");
                            else if((5 <=  sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 20))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_0_55x30.png");
                            break;
                        }
                        else
                        {

                            if((80 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 100))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_4_55x30.png");
                            else if((60 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 80))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_3_55x30.png");
                            else if((40 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 60))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_2_55x30.png");
                            else if((20 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 40))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_1_55x30.png");
                            else if((5 <=  sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 20))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_0_55x30.png");
                            break;

                        }

                } 
            }
        } 
        
        /********************************判断是否显示出消除报警按钮******************************************/
        if(AlarmPause==0)
        {
            if(GetAlarmLevel(ALARM_Message) != N0_ALARM )
            {   

                gt_obj_set_visible(headlabel ,GT_INVISIBLE);  	
                gt_obj_set_visible(Rightwarning,GT_VISIBLE);
                gt_obj_set_visible(mute,GT_VISIBLE);
                //gt_obj_set_visible(gt_status_bar_custom_add_icon("f:img_button_130x47.png") ,GT_VISIBLE); 
	            gt_obj_set_visible(content,GT_INVISIBLE);
                if(JudgedYesNoAlarm(ALARM_NET_POWER_OFF) && (InfusionNow.glevel == L_ALARM) && !JudgedYesNoAlarm(ALARM_NEAR_DONE) && !JudgedYesNoAlarm(ALARM_NO_BATTETY) && !JudgedYesNoAlarm(ALARM_BATTERY_LOW))
                {
                    #if VET_USE
                        gt_label_set_text(headbtn , title[SystemSetting.langue][1]);
                        gt_obj_set_visible(gt_status_bar_custom_add_text("报警音暂停", 130) ,GT_VISIBLE);
                    #else
                        gt_obj_set_visible(mute,GT_VISIBLE);
                    #endif
                }
                else
                {
                    gt_obj_set_visible(mute,GT_VISIBLE);  
                }
            }
            else
            {
                gt_obj_set_visible(mute,GT_INVISIBLE);
               // gt_obj_set_visible(gt_status_bar_custom_add_icon("f:img_button_130x47.png") ,GT_INVISIBLE);
                gt_obj_set_visible(Mute,GT_INVISIBLE);
	            gt_obj_set_visible(content,GT_VISIBLE);
                
            }

            /*******************************绘制背景画面****************************************************/

            switch(GetAlarmLevel(ALARM_Message))
            { 
                //判断当前报警状态
                
                case H_ALARM:		 //红底	
                    
                    gt_obj_set_visible(BlackWarning,GT_INVISIBLE);
                    gt_obj_set_visible(WhiteWarning,GT_VISIBLE);
                    gt_status_bar_set_bg_color(gt_color_hex(0xDC143C));
	                gt_status_bar_set_font_color(gt_color_hex(0xffffff));

                    warning = 3;
                    if((80 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 100))
                        gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_4_55x30.png");
                    else if((60 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 80))
                        gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_3_55x30.png");
                    else if((40 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 60))
                        gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_2_55x30.png");
                    else if((20 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 40))
                        gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_1_55x30.png");
                    else if((5 <=  sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 20))
                        gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_0_55x30.png");

                    gt_obj_set_visible(Mute,GT_INVISIBLE);

                    break;	   
                case M_ALARM:		 //黄底
                case L_ALARM:

                    warning = 2;
                    gt_obj_set_visible(WhiteWarning,GT_INVISIBLE);
                    gt_obj_set_visible(BlackWarning,GT_VISIBLE);
                    gt_obj_set_visible(Rightwarning,GT_VISIBLE);
                    if(sensorpack.batterystatus == 2)
                    {
                        gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_5_55x30.png");

                    }
                    else
                    {
                        if(AlarmPause == 0)
                        {
                            if((80 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 100))            // 電池圖標顯示
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_4_55x30.png");
                            else if((60 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 80))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_3_55x30.png");
                            else if((40 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 60))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_Warningbattery_2_55x30.png");
                            else if((20 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 40))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_1_55x30.png");
                            else if((5 <=  sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 20))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_WarningBattery_0_55x30.png");
                        }
                        else 
                        {
                            if((80 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 100))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_4_55x30.png");
                            else if((60 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 80))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_3_55x30.png");
                            else if((40 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 60))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_2_55x30.png");
                            else if((20 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 40))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_1_55x30.png");
                            else if((5 <=  sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 20))
                                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_0_55x30.png");
                        }
                    }
                    
	                gt_status_bar_set_font_color(gt_color_hex(0x000000));
                    gt_status_bar_set_bg_color(gt_color_hex(0xFFFF00));
                    gt_obj_set_visible(Mute,GT_INVISIBLE);
                    
                    break;
                case T_ALARM:
                case N0_ALARM:
                    warning = 1;
                    gt_obj_set_visible(WhiteWarning,GT_INVISIBLE);
                    gt_obj_set_visible(BlackWarning,GT_INVISIBLE);
	                gt_status_bar_set_font_color(gt_color_hex(0xffffff));

                    gt_status_bar_set_bg_color(gt_color_hex(0x000000));
                    gt_obj_set_visible(Mute,GT_INVISIBLE);

                    break;  
                default:
                    warning = 1;
                    gt_obj_set_visible(WhiteWarning,GT_INVISIBLE);
                    gt_obj_set_visible(BlackWarning,GT_INVISIBLE);

                    gt_status_bar_set_bg_color(gt_color_hex(0x000000));
                    gt_status_bar_set_font_color(gt_color_hex(0xffffff));
                    gt_obj_set_visible(Mute,GT_INVISIBLE);
                    break; 
            }
        

            /********************************绘制报警信息******************************************/
            if(ALARM_Message>0) //有报警信息                       draw_text
            {
                snprintf(buff,sizeof(buff),"%s",alarmMessage[ALARM_Message].AlarmChar[SystemSetting.langue]);
                gt_status_bar_custom_change_text(Rightwarning,buff);	
            // gt_status_bar_center_set_text(buff);
                gt_obj_set_visible(Rightwarning ,GT_VISIBLE);
            }
            else
            {
                gt_obj_set_visible(Rightwarning ,GT_INVISIBLE);
            }
        }
        else{
            if((80 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 100))
                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_4_55x30.png");
            else if((60 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 80))
                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_3_55x30.png");
            else if((40 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 60))
                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_2_55x30.png");
            else if((20 < sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 40))
                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_1_55x30.png");
            else if((5 <=  sensorpack.voltagevalue)&&(sensorpack.voltagevalue <= 20))
                gt_status_bar_custom_change_icon(RightVoltagevalueimg,"f:img_battery_0_55x30.png");
            gt_status_bar_set_bg_color(gt_color_hex(0x000000));
            gt_status_bar_set_font_color(gt_color_hex(0xffffff));
            gt_obj_set_visible(Mute,GT_INVISIBLE);  
            gt_obj_set_visible(mute,GT_INVISIBLE);
        //    gt_obj_set_visible(gt_status_bar_custom_add_icon("f:img_button_130x47.png") ,GT_INVISIBLE);
            gt_obj_set_visible(Rightwarning ,GT_INVISIBLE);
            gt_obj_set_visible(content,GT_VISIBLE);

        }
    }
    #if MOTORdebug
    if( MotorControl.status != MOTOR_STOP && IsRunScreen())
	{
		if (sensorpack.DownPressure > maxDownPressure)
			maxDownPressure = sensorpack.DownPressure;
		if (sensorpack.DownPressure < minDownPressure)
			minDownPressure = sensorpack.DownPressure;
	
		DownPressureTime++;
		if(DownPressureTime >= PRESSURE_MONITOR_TIME)
		{
			uint16_t delta = maxDownPressure - minDownPressure;
			if (delta < PRESSURE_DELTA_THRESHOLD)
			{
				AddAlarm(ALARM_SYSTEM_FAILURE);
			}
			else{
				ClearAlarm(ALARM_SYSTEM_FAILURE);
			}
			
			pressure_monitor_reset();
		}
	}
    // gt_btn_set_text(headbtn , title[SystemSetting.langue][0]);//更新语言
    #endif
}

void create_headevent(gt_obj_st * obj)
{
    head =  gt_obj_create(obj);
    gt_obj_register_id(head,0);
    gt_obj_add_event_cb(head, OneSecond, MYHEAD_ONE_SECONDS_TIME, NULL);

}




