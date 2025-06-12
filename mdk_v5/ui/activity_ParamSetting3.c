#include "ui.h"
#include "infusion.h"

/** ParamSetting3 */
gt_obj_st * ParamSetting3 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * rect6 = NULL;
static gt_obj_st * rect7 = NULL;
static gt_obj_st * rect8 = NULL;
static gt_obj_st * rect9 = NULL;
static gt_obj_st * rect10 = NULL;
static gt_obj_st * cbox1 = NULL;
static gt_obj_st * cbox2 = NULL;
static gt_obj_st * cbox3 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab4 = NULL;
static gt_obj_st * lab5 = NULL;
static gt_obj_st * lab6 = NULL;
static gt_obj_st * lab7 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;


static char buffer[30];

static const char title[5][5][50]={
	"参数设定",
	"自动锁时间",
	"无操作时间",
	"接近完成时间",
	"主菜单",


	"Infusion Setting",
	"Autolock Time",
	"Reminder Time",
	"Time Near End",
	"Main Menu",

	"Configuración de Infusión",
	"Tiempo de Autolock",
	"Tiempo de Recordatorio",
	"Tiempo casi terminado",
	"Menú Principal",

	"輸注設定",
	"自動鎖時間",
	"無操作時間",
	"接近完成時間",
	"主菜單",

	"Configuração de Infusão",
	"Tempo de bloqueio automático",
	"Tempo de lembrete",
	"Tempo próximo do fim",
	"Menu principal"

};


static void back(gt_event_st * e) {
	my_set_obj_title(ModeSelect,title[SystemSetting.langue][4]);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_HOME, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void UpPage(gt_event_st * e) {
	gt_disp_stack_load_scr(GT_SCR_ID_21);
}

static void DownPage(gt_event_st * e) {
	gt_disp_stack_load_scr(GT_SCR_ID_2);
}

static void AutoLockTime(gt_event_st * e) {
	keyboardi.data = &ParamSetting.LockTime;
	strcpy(keyboardi.title,title[SystemSetting.langue][1]);
	keyboardi.id=3;
	limit.Prelowerlimit=1;
	limit.Pretoplimit=5;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

}
static void NoOperateTime(gt_event_st * e) {
	keyboardi.data = &ParamSetting.NoOperationTime;
	strcpy(keyboardi.title,title[SystemSetting.langue][2]);
	keyboardi.id=4;
	limit.Prelowerlimit=1;
	limit.Pretoplimit=5;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);

}
static void NearFinishTime(gt_event_st * e) {
	keyboardi.data = &ParamSetting.NearDoneTime;
	strcpy(keyboardi.title,title[SystemSetting.langue][3]);
	keyboardi.id=5;
	limit.Prelowerlimit=1;
	limit.Pretoplimit=30;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}


static void AutoLockTime_state(gt_event_st * e){

	if(ParamSetting.LockState == true){
		ParamSetting.LockState = false;
		snprintf(buffer,sizeof(buffer),"关");
		WriteParamSettingMessageToFlash();
		not_first_start_write_history_info(EA_Set,Ev_SetNearDoneTime,buffer);
	}
	else{
		ParamSetting.LockState = true;
		snprintf(buffer,sizeof(buffer),"开");
		WriteParamSettingMessageToFlash();
		not_first_start_write_history_info(EA_Set,Ev_SetNearDoneTime,buffer);
	}
}

static void NoOperateTime_state(gt_event_st * e){

	if(ParamSetting.NoOperationState == true){
		ParamSetting.NoOperationState = false;
		snprintf(buffer,sizeof(buffer),"关");
		WriteParamSettingMessageToFlash();
		not_first_start_write_history_info(EA_Set,Ev_SetNearDoneTime,buffer);
	}
	else{
		ParamSetting.NoOperationState = true;
		snprintf(buffer,sizeof(buffer),"开");
		WriteParamSettingMessageToFlash();
		not_first_start_write_history_info(EA_Set,Ev_SetNearDoneTime,buffer);
	}
}

static void NearFinishTime_state(gt_event_st * e){

	if(ParamSetting.NearDoneState == true){
		ParamSetting.NearDoneState = false;
		snprintf(buffer,sizeof(buffer),"关");
		WriteParamSettingMessageToFlash();
		not_first_start_write_history_info(EA_Set,Ev_SetNearDoneTime,buffer);
	}
	else{
		ParamSetting.NearDoneState = true;
		snprintf(buffer,sizeof(buffer),"开");
		WriteParamSettingMessageToFlash();
		not_first_start_write_history_info(EA_Set,Ev_SetNearDoneTime,buffer);
	}
}

static void EventUpdata(gt_event_st * e)
{


	if(atoi(e->param) == 3)  //修改完自动锁时间出来的
	{
		snprintf(buffer,sizeof(buffer),"%d",ParamSetting.LockTime);
		gt_label_set_text(lab3, buffer);
		not_first_start_write_history_info(EA_Set,Ev_SetLockTime,buffer);
		WriteParamSettingMessageToFlash();
	}
	if(atoi(e->param) == 4)  //修改完无操作时间出来的
	{
		snprintf(buffer,sizeof(buffer),"%d",ParamSetting.NoOperationTime);
		gt_label_set_text(lab4, buffer);
		not_first_start_write_history_info(EA_Set,Ev_SetNoOperationTime,buffer);
		WriteParamSettingMessageToFlash();
	}
	if(atoi(e->param) == 5)  //修改完接近完成时间出来的
	{

		snprintf(buffer,sizeof(buffer),"%d",ParamSetting.NearDoneTime);
		gt_label_set_text(lab5, buffer);
		not_first_start_write_history_info(EA_Set,Ev_SetNearDoneTime,buffer);
		WriteParamSettingMessageToFlash();
	}
}


gt_obj_st * gt_init_ParamSetting3(void)
{

	ParamSetting3 =  gt_obj_create(NULL);
	my_set_obj_title(ParamSetting3,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(ParamSetting3, gt_color_hex(0x000000));
	gt_obj_add_event_cb(ParamSetting3,EventUpdata,MY_EVENT_UPDATA,NULL);

	img1 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	rect5 = NULL;
	rect6 = NULL;
	rect7 = NULL;
	rect8 = NULL;
	rect9 = NULL;
	rect10 = NULL;
	cbox1 = NULL;
	cbox2 = NULL;
	cbox3 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	lab5 = NULL;
	lab6 = NULL;
	lab7 = NULL;
	lab8 = NULL;
	btn1 = NULL;
	btn2 = NULL;

	/** img1 */
	img1 = gt_img_create(ParamSetting3);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 75, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn1 */
	btn1 = gt_btn_create(ParamSetting3);
	gt_obj_set_pos(btn1, 140, 255);
	gt_obj_set_size(btn1, 65, 65);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn1, 32);
	gt_btn_set_font_family_cn(btn1, 12);
	gt_btn_set_font_family_en(btn1, 43);
	gt_btn_set_font_family_fl(btn1, 54);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, "↑");
	gt_btn_set_color_background(btn1, gt_color_hex(0x000000));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn1, 45);
	gt_btn_set_border_width(btn1,4);
	gt_obj_add_event_cb(btn1, UpPage, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn2 */
	btn2 = gt_btn_create(ParamSetting3);
	gt_obj_set_pos(btn2, 360, 255);
	gt_obj_set_size(btn2, 65, 65);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 32);
	gt_btn_set_font_family_cn(btn2, 12);
	gt_btn_set_font_family_en(btn2, 43);
	gt_btn_set_font_family_fl(btn2, 54);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, "↓");
	gt_btn_set_color_background(btn2, gt_color_hex(0x000000));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn2, 45);
	gt_btn_set_border_width(btn2,4);
	gt_obj_add_event_cb(btn2, DownPage, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect8 */
	rect8 = gt_rect_create(ParamSetting3);
	gt_obj_set_pos(rect8, 401, 125);
	gt_obj_set_size(rect8, 69, 60);
	gt_rect_set_radius(rect8, 0);
	gt_rect_set_bg_color(rect8, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect8, gt_color_hex(0xffffff));
	gt_rect_set_border(rect8, 2);
	gt_rect_set_fill(rect8,1);

	/** rect9 */
	rect9 = gt_rect_create(ParamSetting3);
	gt_obj_set_pos(rect9, 401, 189);
	gt_obj_set_size(rect9, 69, 60);
	gt_rect_set_radius(rect9, 0);
	gt_rect_set_bg_color(rect9, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect9, gt_color_hex(0xffffff));
	gt_rect_set_border(rect9, 2);
	gt_rect_set_fill(rect9,1);


	/** rect10 */
	rect10 = gt_rect_create(ParamSetting3);
	gt_obj_set_pos(rect10, 401, 61);
	gt_obj_set_size(rect10, 69, 60);
	gt_rect_set_radius(rect10, 0);
	gt_rect_set_bg_color(rect10, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect10, gt_color_hex(0xffffff));
	gt_rect_set_border(rect10, 2);
	gt_rect_set_fill(rect10,1);


	/** rect2 */
	rect2 = gt_rect_create(ParamSetting3);
	gt_obj_set_pos(rect2, 10, 61);
	gt_obj_set_size(rect2, 310, 60);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect2, gt_color_hex(0xffffff));
	gt_rect_set_border(rect2, 2);
	gt_rect_set_fill(rect2,1);

	/** rect3 */
	rect3 = gt_rect_create(ParamSetting3);
	gt_obj_set_pos(rect3, 10, 125);
	gt_obj_set_size(rect3, 310, 60);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect3, gt_color_hex(0xffffff));
	gt_rect_set_border(rect3, 2);
	gt_rect_set_fill(rect3,1);

	/** rect4 */
	rect4 = gt_rect_create(ParamSetting3);
	gt_obj_set_pos(rect4, 10, 189);
	gt_obj_set_size(rect4, 310, 60);
	gt_rect_set_radius(rect4, 0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect4, gt_color_hex(0xffffff));
	gt_rect_set_border(rect4, 2);
	gt_rect_set_fill(rect4,1);


	/** lab2 */
	lab2 = gt_label_create(ParamSetting3);
	gt_label_set_font_size(lab2, 24);
	gt_obj_set_pos(lab2, 250, 270);
	gt_obj_set_size(lab2, 76, 34);
	gt_label_set_font_family_en(lab2, 41);
	gt_label_set_font_family_cn(lab2, 11);
	gt_label_set_font_family_fl(lab2, 53);
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, "3/3");

	/** lab3 */
	lab3 = gt_label_create(ParamSetting3);
	gt_obj_set_pos(lab3, 321, 61);
	gt_obj_set_size(lab3, 79, 60);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 24);
	gt_label_set_font_family_en(lab3, 41);
	gt_label_set_font_family_cn(lab3, 11);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_family_fl(lab3, 53);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",ParamSetting.LockTime);
	gt_label_set_text(lab3, buffer);


	/** lab4 */
	lab4 = gt_label_create(ParamSetting3);
	gt_obj_set_pos(lab4, 321, 125);
	gt_obj_set_size(lab4, 79, 60);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 24);
	gt_label_set_font_family_en(lab4, 41);
	gt_label_set_font_family_cn(lab4, 11);
	gt_label_set_font_family_fl(lab4, 53);
	gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",ParamSetting.NoOperationTime);
	gt_label_set_text(lab4, buffer);


	/** lab5 */
	lab5 = gt_label_create(ParamSetting3);
	gt_obj_set_pos(lab5, 321, 189);
	gt_obj_set_size(lab5, 79, 60);
	gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab5, 24);
	gt_label_set_font_family_en(lab5, 41);
	gt_label_set_font_family_cn(lab5, 11);
	gt_label_set_font_family_fl(lab5, 53);
	gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",ParamSetting.NearDoneTime);
	gt_label_set_text(lab5, buffer);

		/** rect5 */
	rect5 = gt_rect_create(ParamSetting3);
	gt_obj_set_pos(rect5, 321, 61);
	gt_obj_set_size(rect5, 79, 60);
	gt_obj_set_opa(rect5, GT_OPA_20);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect5, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect5, gt_color_hex(0xA9A9A9));
	gt_rect_set_fill(rect5, 1);
	gt_obj_add_event_cb(rect5,AutoLockTime,GT_EVENT_TYPE_INPUT_RELEASED,NULL);

	/** rect6 */
	rect6 = gt_rect_create(ParamSetting3);
	gt_obj_set_pos(rect6, 321, 125);
	gt_obj_set_size(rect6, 79, 60);
	gt_obj_set_opa(rect6, GT_OPA_20);
	gt_rect_set_radius(rect6, 0);
	gt_rect_set_bg_color(rect6, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect6, gt_color_hex(0xA9A9A9));
	gt_rect_set_fill(rect6, 1);
	gt_obj_add_event_cb(rect6,NoOperateTime,GT_EVENT_TYPE_INPUT_RELEASED,NULL);


	/** rect7 */
	rect7 = gt_rect_create(ParamSetting3);
	gt_obj_set_pos(rect7, 321, 189);
	gt_obj_set_size(rect7, 79, 60);
	gt_obj_set_opa(rect7, GT_OPA_20);
	gt_rect_set_radius(rect7, 0);
	gt_rect_set_bg_color(rect7, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect7, gt_color_hex(0xA9A9A9));
	gt_rect_set_fill(rect7, 1);
	gt_obj_add_event_cb(rect7,NearFinishTime,GT_EVENT_TYPE_INPUT_RELEASED,NULL);


	/** lab6 */
	lab6 = gt_label_create(ParamSetting3);
	gt_obj_set_pos(lab6, 401, 61);
	gt_obj_set_size(lab6, 69, 60);
	gt_label_set_font_color(lab6, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab6, 24);
	gt_label_set_font_family_en(lab6, 41);
	gt_label_set_font_family_cn(lab6, 11);
	gt_label_set_font_family_fl(lab6, 53);
	gt_label_set_font_align(lab6, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab6, "min");


	/** lab7 */
	lab7 = gt_label_create(ParamSetting3);
	gt_obj_set_pos(lab7, 401, 125);
	gt_obj_set_size(lab7, 69, 60);
	gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab7, 24);
	gt_label_set_font_family_en(lab7, 41);
	gt_label_set_font_family_cn(lab7, 11);
	gt_label_set_font_family_fl(lab7, 53);
	gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab7, "min");


	/** lab8 */
	lab8 = gt_label_create(ParamSetting3);
	gt_obj_set_pos(lab8, 401, 189);
	gt_obj_set_size(lab8, 69, 60);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 24);
	gt_label_set_font_family_en(lab8, 41);
	gt_label_set_font_family_cn(lab8, 11);
	gt_label_set_font_family_fl(lab8, 53);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab8, "min");




	/** cbox1 */
	cbox1 = gt_checkbox_create(ParamSetting3);
	gt_obj_set_pos(cbox1, 15, 69);
	gt_obj_set_size(cbox1, 310, 60);
	gt_checkbox_set_font_color(cbox1, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_checkbox_set_font_size(cbox1, 32);
		gt_checkbox_set_font_family_cn(cbox1, 12);
		gt_checkbox_set_font_family_en(cbox1, 43);
		gt_checkbox_set_font_family_fl(cbox1, 54);
	}
	else
	{
		gt_checkbox_set_font_size(cbox1, 24);
		gt_checkbox_set_font_family_cn(cbox1, 11);
		gt_checkbox_set_font_family_en(cbox1, 41);
		gt_checkbox_set_font_family_fl(cbox1, 53);
	}
	gt_checkbox_set_text(cbox1, title[SystemSetting.langue][1]);
	if(ParamSetting.LockState == true)
		gt_obj_set_state(cbox1, 1);
	else
	{
		gt_obj_set_state(cbox1, 0);
	}
	gt_checkbox_set_font_point_offset(cbox1, 10, 0);
	gt_obj_add_event_cb(cbox1,AutoLockTime_state,GT_EVENT_TYPE_INPUT_RELEASED,NULL);

	/** cbox2 */
	cbox2 = gt_checkbox_create(ParamSetting3);
	gt_obj_set_pos(cbox2, 15, 133);
	gt_obj_set_size(cbox2, 310, 60);
	gt_checkbox_set_font_color(cbox2, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_checkbox_set_font_size(cbox2, 32);
		gt_checkbox_set_font_family_cn(cbox2, 12);
		gt_checkbox_set_font_family_en(cbox2, 43);
		gt_checkbox_set_font_family_fl(cbox2, 54);
	}
	else
	{
		gt_checkbox_set_font_size(cbox2, 16);
		gt_checkbox_set_font_family_cn(cbox2, 9);
		gt_checkbox_set_font_family_en(cbox2, 39);
		gt_checkbox_set_font_family_fl(cbox2, 50);
	}
	gt_checkbox_set_text(cbox2,title[SystemSetting.langue][2]);
	if(ParamSetting.NoOperationState == true)
		gt_obj_set_state(cbox2, 1);
	else
		gt_obj_set_state(cbox2, 0);
	gt_checkbox_set_font_point_offset(cbox2, 10, 0);
	gt_obj_add_event_cb(cbox2,NoOperateTime_state,GT_EVENT_TYPE_INPUT_RELEASED,NULL);

	/** cbox3 */
	cbox3 = gt_checkbox_create(ParamSetting3);
	gt_obj_set_pos(cbox3, 15, 197);
	gt_obj_set_size(cbox3, 310, 60);
	gt_checkbox_set_font_color(cbox3, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_checkbox_set_font_size(cbox3, 32);
		gt_checkbox_set_font_family_cn(cbox3, 12);
		gt_checkbox_set_font_family_en(cbox3, 43);
		gt_checkbox_set_font_family_fl(cbox3, 54);
	}
	else
	{
		gt_checkbox_set_font_size(cbox3, 24);
		gt_checkbox_set_font_family_cn(cbox3, 11);
		gt_checkbox_set_font_family_en(cbox3, 41);
		gt_checkbox_set_font_family_fl(cbox3, 53);
	}
	gt_checkbox_set_text(cbox3, title[SystemSetting.langue][3]);
	if(ParamSetting.NearDoneState == true)
		gt_obj_set_state(cbox3, 1);
	else
		gt_obj_set_state(cbox3, 0);
	gt_checkbox_set_font_point_offset(cbox3, 10, 0);
	gt_obj_add_event_cb(cbox3,NearFinishTime_state,GT_EVENT_TYPE_INPUT_RELEASED,NULL);

	return ParamSetting3;
}

