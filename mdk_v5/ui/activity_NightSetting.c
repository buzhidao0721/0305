#include "ui.h"


static const char title[5][6][50]={
	"夜间模式",
	"开始时间",
	"结束时间",
	"音量",
	"亮度",
	"开关",


	"Night Mode",
	"Start Time",
	"End Time",
	"Sound",
	"Brightness",
	"Switch",

	"Modo Nocturno",
	"Hora de Inicio",
	"Tiempo de Finalización",
	"Sonido",
	"Brillo",
	"Encender/Apagar",

	"夜間模式",
	"開始時間",
	"結束時間",
	"音量",
	"亮度",
	"開關",

	"Modo noturno",
	"Tempo de inicio",
	"Tempo do fim",
	"Som",
	"Brilho",
	"Trocar"

};







/** NightSetting */
gt_obj_st * NightSetting = NULL;
static gt_obj_st * lab1 = NULL;
static gt_obj_st * rect1 = NULL;
static gt_obj_st * img1 = NULL;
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
static gt_obj_st * rect2 = NULL;
static gt_obj_st * cbox1 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * rect6 = NULL;
static gt_obj_st * rect7 = NULL;
static gt_obj_st * rect8 = NULL;
static gt_obj_st * rect9 = NULL;
static gt_obj_st * rect10 = NULL;
static gt_obj_st * rect11 = NULL;
static gt_obj_st * rect12 = NULL;
static gt_obj_st * btn1 = NULL;

static TIME sg_begintime;
static TIME sg_endtime;

static void back(gt_event_st * e) {
	//系统设定page2
	gt_disp_stack_load_scr_anim(GT_SCR_ID_31, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void Start_Time(gt_event_st * e) {

	strcpy(keyboardt.title,"开始时间");
	keyboardt.time = &sg_begintime;

	gt_disp_stack_load_scr_anim(GT_SCR_ID_82, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}


static void End_Time(gt_event_st * e) {

	strcpy(keyboardt.title,"结束时间");
	keyboardt.time = &sg_endtime;

	gt_disp_stack_load_scr_anim(GT_SCR_ID_82, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


static void Confirm(gt_event_st * e) {
	SystemSetting.NightMode.begintime = sg_begintime;
	SystemSetting.NightMode.overtime = sg_endtime;

	double temp = 1 , temp2 = 0;
	WT588F_Send_Data(0xE0 + (uint32_t)temp*2-1);

	temp2 = tmr_period_value_get(TMR13);
	tmr_channel_value_set(TMR13, TMR_SELECT_CHANNEL_1, (uint32_t)(100+50 * temp -1));

	WriteSystemSettingMessageToFlash();
	//系统设定page2
	gt_disp_stack_load_scr_anim(GT_SCR_ID_31, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


static void openflag(gt_event_st * e) {

	if(SystemSetting.NightMode.nightmodeflag == true)
		SystemSetting.NightMode.nightmodeflag = false;
	else
		SystemSetting.NightMode.nightmodeflag = true;

}

gt_obj_st * gt_init_NightSetting(void)
{
	char buffer[50];
	NightSetting =  gt_obj_create(NULL);
	my_set_obj_title(NightSetting,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(NightSetting, gt_color_hex(0x000000));


	/** img1 */
	img1 = gt_img_create(NightSetting);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 80, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect3 */
	rect3 = gt_rect_create(NightSetting);
	gt_obj_set_pos(rect3, 10, 109);
	gt_obj_set_size(rect3, 200, 44);
	gt_rect_set_bg_color(rect3, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect3, gt_color_hex(0xffffff));
	gt_rect_set_border(rect3, 2);
	gt_rect_set_fill(rect3,1);
	gt_rect_set_radius(rect3,4);
	gt_obj_add_event_cb(rect3, Start_Time, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect4 */
	rect4 = gt_rect_create(NightSetting);
	gt_obj_set_pos(rect4, 211, 109);
	gt_obj_set_size(rect4, 130, 44);
	gt_obj_set_opa(rect4, GT_OPA_20);
	gt_rect_set_radius(rect4, 0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect4, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect4, 1);
	gt_rect_set_border(rect4, 0);
	gt_obj_add_event_cb(rect4, Start_Time, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect5 */
	rect5 = gt_rect_create(NightSetting);
	gt_obj_set_pos(rect5, 342, 109);
	gt_obj_set_size(rect5, 128, 44);
	gt_rect_set_bg_color(rect5, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect5, gt_color_hex(0xffffff));
	gt_rect_set_border(rect5, 2);
	gt_rect_set_fill(rect5,1);
	gt_rect_set_radius(rect5,4);
	gt_obj_add_event_cb(rect5, Start_Time, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect6 */
	rect6 = gt_rect_create(NightSetting);
	gt_obj_set_pos(rect6, 10, 157);
	gt_obj_set_size(rect6, 200, 44);
	gt_rect_set_bg_color(rect6, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect6, gt_color_hex(0xffffff));
	gt_rect_set_border(rect6, 2);
	gt_rect_set_fill(rect6,1);
	gt_rect_set_radius(rect6,4);
	gt_obj_add_event_cb(rect6, End_Time, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect7 */
	rect7 = gt_rect_create(NightSetting);
	gt_obj_set_pos(rect7, 211, 157);
	gt_obj_set_size(rect7, 130, 44);
	gt_obj_set_opa(rect7, GT_OPA_20);
	gt_rect_set_radius(rect7, 0);
	gt_rect_set_bg_color(rect7, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect7, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect7, 1);
	gt_obj_add_event_cb(rect7, End_Time, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect8 */
	rect8 = gt_rect_create(NightSetting);
	gt_obj_set_pos(rect8, 342, 157);
	gt_obj_set_size(rect8, 128, 44);
	gt_rect_set_bg_color(rect8, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect8, gt_color_hex(0xffffff));
	gt_rect_set_border(rect8, 2);
	gt_rect_set_fill(rect8,1);
	gt_rect_set_radius(rect8,4);
	gt_obj_add_event_cb(rect8, End_Time, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect9 */
	rect9 = gt_rect_create(NightSetting);
	gt_obj_set_pos(rect9, 10, 205);
	gt_obj_set_size(rect9, 128, 44);
	gt_rect_set_bg_color(rect9, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect9, gt_color_hex(0xffffff));
	gt_rect_set_border(rect9, 2);
	gt_rect_set_fill(rect9,1);
	gt_rect_set_radius(rect9,4);


	/** rect10 */
	rect10 = gt_rect_create(NightSetting);
	gt_obj_set_pos(rect10, 139, 205);
	gt_obj_set_size(rect10, 100, 44);
	gt_obj_set_opa(rect10, GT_OPA_20);
	gt_rect_set_radius(rect10, 0);
	gt_rect_set_bg_color(rect10, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect10, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect10, 1);
	gt_rect_set_border(rect10, 0);


	/** rect11 */
	rect11 = gt_rect_create(NightSetting);
	gt_obj_set_pos(rect11, 241, 205);
	gt_obj_set_size(rect11, 128, 44);
	gt_rect_set_bg_color(rect11, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect11, gt_color_hex(0xffffff));
	gt_rect_set_border(rect11, 2);
	gt_rect_set_fill(rect11,1);
	gt_rect_set_radius(rect11,4);


	/** rect12 */
	rect12 = gt_rect_create(NightSetting);
	gt_obj_set_pos(rect12, 370, 205);
	gt_obj_set_size(rect12, 100, 44);
	gt_obj_set_opa(rect12, GT_OPA_20);
	gt_rect_set_radius(rect12, 0);
	gt_rect_set_bg_color(rect12, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect12, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect12, 1);
	gt_rect_set_border(rect12, 0);


	/** lab2 */
	lab2 = gt_label_create(NightSetting);
	gt_obj_set_pos(lab2, 10, 109);
	gt_obj_set_size(lab2, 200, 44);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(lab2, 32);
		gt_label_set_font_family_cn(lab2, 12);
		gt_label_set_font_family_en(lab2, 43);
		gt_label_set_font_family_fl(lab2, 54);
	}
	else
	{

		gt_label_set_font_size(lab2, 24);
		gt_label_set_font_family_cn(lab2, 11);
		gt_label_set_font_family_en(lab2, 41);
		gt_label_set_font_family_fl(lab2, 53);
	}
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, title[SystemSetting.langue][1]);
	gt_obj_add_event_cb(lab2, Start_Time, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab3 */
	lab3 = gt_label_create(NightSetting);
	gt_obj_set_pos(lab3, 211, 109);
	gt_obj_set_size(lab3, 130, 44);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 32);
	gt_label_set_font_family_cn(lab3, 12);
	gt_label_set_font_family_en(lab3, 43);
	gt_label_set_font_family_fl(lab3, 54);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",sg_begintime.hour,sg_begintime.min,sg_begintime.sec);
	gt_label_set_text(lab3, buffer);


	/** lab4 */
	lab4 = gt_label_create(NightSetting);
	gt_obj_set_pos(lab4, 342, 109);
	gt_obj_set_size(lab4, 128, 44);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 32);
	gt_label_set_font_family_cn(lab4, 12);
	gt_label_set_font_family_en(lab4, 43);
	gt_label_set_font_family_fl(lab4, 54);
	gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab4, "h:m:s");


	/** lab5 */
	lab5 = gt_label_create(NightSetting);
	gt_obj_set_pos(lab5, 10, 157);
	gt_obj_set_size(lab5, 200, 44);
	gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(lab5, 32);
		gt_label_set_font_family_cn(lab5, 12);
		gt_label_set_font_family_en(lab5, 43);
		gt_label_set_font_family_fl(lab5, 54);
	}
	else
	{

		gt_label_set_font_size(lab5, 16);
		gt_label_set_font_family_cn(lab5, 9);
		gt_label_set_font_family_en(lab5, 39);
		gt_label_set_font_family_fl(lab5, 50);
	}
	gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab5,title[SystemSetting.langue][2]);
	gt_obj_add_event_cb(lab5, End_Time, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab6 */
	lab6 = gt_label_create(NightSetting);
	gt_obj_set_pos(lab6, 211, 157);
	gt_obj_set_size(lab6, 130, 44);
	gt_label_set_font_color(lab6, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab6, 32);
	gt_label_set_font_family_cn(lab6, 12);
	gt_label_set_font_family_en(lab6, 43);
	gt_label_set_font_family_fl(lab6, 54);
	gt_label_set_font_align(lab6, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",sg_endtime.hour,sg_endtime.min,sg_endtime.sec);
	gt_label_set_text(lab6, buffer);


	/** lab7 */
	lab7 = gt_label_create(NightSetting);
	gt_obj_set_pos(lab7, 342, 157);
	gt_obj_set_size(lab7, 128, 44);
	gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(lab7, 32);
		gt_label_set_font_family_cn(lab7, 12);
		gt_label_set_font_family_en(lab7, 43);
		gt_label_set_font_family_fl(lab7, 54);
	}
	else
	{

		gt_label_set_font_size(lab7, 24);
		gt_label_set_font_family_cn(lab7, 11);
		gt_label_set_font_family_en(lab7, 41);
		gt_label_set_font_family_fl(lab7, 53);
	}
	gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab7, "h:m:s");


	/** lab8 */
	lab8 = gt_label_create(NightSetting);
	gt_obj_set_pos(lab8, 10, 205);
	gt_obj_set_size(lab8, 128, 44);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(lab8, 32);
		gt_label_set_font_family_cn(lab8, 12);
		gt_label_set_font_family_en(lab8, 43);
		gt_label_set_font_family_fl(lab8, 54);
	}
	else
	{

		gt_label_set_font_size(lab8, 24);
		gt_label_set_font_family_cn(lab8, 11);
		gt_label_set_font_family_en(lab8, 41);
		gt_label_set_font_family_fl(lab8, 53);
	}
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab8, title[SystemSetting.langue][3]);


	/** lab9 */
	lab9 = gt_label_create(NightSetting);
	gt_obj_set_pos(lab9, 139, 205);
	gt_obj_set_size(lab9, 100, 44);
	gt_label_set_font_color(lab9, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(lab9, 32);
		gt_label_set_font_family_cn(lab9, 12);
		gt_label_set_font_family_en(lab9, 43);
		gt_label_set_font_family_fl(lab9, 54);
	}
	else
	{

		gt_label_set_font_size(lab9, 24);
		gt_label_set_font_family_cn(lab9, 11);
		gt_label_set_font_family_en(lab9, 41);
		gt_label_set_font_family_fl(lab9, 53);
	}
	gt_label_set_font_align(lab9, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab9,"1");


	/** lab10 */
	lab10 = gt_label_create(NightSetting);
	gt_obj_set_pos(lab10, 241, 205);
	gt_obj_set_size(lab10, 128, 44);
	gt_label_set_font_color(lab10, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(lab10, 32);
		gt_label_set_font_family_cn(lab10, 12);
		gt_label_set_font_family_en(lab10, 43);
		gt_label_set_font_family_fl(lab10, 54);
	}
	else
	{

		gt_label_set_font_size(lab10, 24);
		gt_label_set_font_family_cn(lab10, 11);
		gt_label_set_font_family_en(lab10, 41);
		gt_label_set_font_family_fl(lab10, 53);
	}

	gt_label_set_font_align(lab10, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab10, title[SystemSetting.langue][4]);


	/** lab11 */
	lab11 = gt_label_create(NightSetting);
	gt_obj_set_pos(lab11, 370, 205);
	gt_obj_set_size(lab11, 100, 44);
	gt_label_set_font_color(lab11, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(lab11, 32);
		gt_label_set_font_family_cn(lab11, 12);
		gt_label_set_font_family_en(lab11, 43);
		gt_label_set_font_family_fl(lab11, 54);
	}
	else
	{

		gt_label_set_font_size(lab11, 24);
		gt_label_set_font_family_cn(lab11, 11);
		gt_label_set_font_family_en(lab11, 41);
		gt_label_set_font_family_fl(lab11, 53);
	}
	gt_label_set_font_align(lab11, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab11, "1");


	/** rect2 */
	rect2 = gt_rect_create(NightSetting);
	gt_obj_set_pos(rect2, 10, 61);
	gt_obj_set_size(rect2, 460, 44);
	gt_rect_set_bg_color(rect2, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect2, gt_color_hex(0xffffff));
	gt_rect_set_border(rect2, 2);
	gt_rect_set_fill(rect2,1);
	gt_rect_set_radius(rect2,4);


	/** cbox1 */
	cbox1 = gt_checkbox_create(NightSetting);
	gt_obj_set_pos(cbox1, 45, 61);
	gt_obj_set_size(cbox1, 435, 44);
	gt_checkbox_set_font_color(cbox1, gt_color_hex(0xffffff));
	gt_checkbox_set_font_size(cbox1, 32);
	gt_checkbox_set_font_family_cn(cbox1, 12);
	gt_checkbox_set_font_family_en(cbox1, 43);
	gt_checkbox_set_text(cbox1, title[SystemSetting.langue][5]);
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
	gt_checkbox_set_font_point_offset(cbox1, 60, 0);
	gt_obj_add_event_cb(cbox1, openflag, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	if(SystemSetting.NightMode.nightmodeflag == true)
		gt_obj_set_state(cbox1, 1);
	else
		gt_obj_set_state(cbox1, 0);


	/** btn1 */
	btn1 = gt_btn_create(NightSetting);
	gt_obj_set_pos(btn1, 370, 270);
	gt_obj_set_size(btn1, 110, 50);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	gt_btn_set_color_border(btn1, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn1, 4);
	gt_btn_set_font_size(btn1, 32);
	gt_btn_set_font_family_en(btn1, 43);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, "OK");
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	return NightSetting;
}

