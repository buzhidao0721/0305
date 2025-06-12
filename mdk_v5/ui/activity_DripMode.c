#include "ui.h"






/** DripMode */
gt_obj_st * UiDripMode = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab1 = NULL;
static gt_obj_st * rect1 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;

extern DripMode_Run DripMode_run;

static const char title[5][7][50]={
	"滴数设置",
	"滴系数",
	"滴/mL",
	"开",
	"关",
	"运行",
	"排气",

	"Drip Mode",
	"Drip",
	"drip/min",
	"On",
	"Off",
	"Start",
	"Purge",

	"Patrón de titulación",
	"Gotas",
	"Goteo/min",
	"Encender",
	"Apagar",
	"Inicio",
	"Purga",

	"滴定模式",
	"滴數",
	"滴/min",
	"開",
	"關",
	"運行",
	"排氣",

	"Selecionar modo",
	"Gotas",
	"Gotas/min",
	"Ligar",
	"Desligar",
	"Inicio",
	"Purga"

};


static void img1_0_cb(gt_event_st * e) {


	gt_disp_stack_load_scr_anim(GT_SCR_ID_1, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}




static void ChangeDrips(gt_event_st * e) {
	strcpy(keyboardi.title,title[SystemSetting.langue][1]);
	keyboardi.data = &DripMode.drips;
	keyboardi.id=2;
	limit.Pretoplimit = 60;
	limit.Prelowerlimit = 10;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_80, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

static void EventUpdata(gt_event_st * e)
{
	char buffer[50];

	if(atoi(e->param) == 2)  //修改完滴系数出来的
	{
		snprintf(buffer,sizeof(buffer),"%d",DripMode.drips);
		gt_btn_set_text(btn2, buffer);
		not_first_start_write_history_info(EA_Set,Ev_Drip,buffer);
	}
	WriteDripModeMessageToFlash();
}

static void DripSwitch(gt_event_st * e) {

	if(DripMode.Switch)
	{
		DripMode.Switch = FALSE;
		gt_btn_set_text(btn1, title[SystemSetting.langue][4]);
		gt_btn_set_color_background(btn1, gt_color_hex(0xc0c0c0));
	}
	else
	{
		DripMode.Switch = TRUE;
		gt_btn_set_text(btn1, title[SystemSetting.langue][3]);
		gt_btn_set_color_background(btn1, gt_color_hex(0x00FF00));
	}
	WriteDripModeMessageToFlash();
}



gt_obj_st * gt_init_DripMode(void)
{
	char buffer[50];
	img1 = NULL;
	lab1 = NULL;
	rect1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	rect3 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	UiDripMode =  gt_obj_create(NULL);
	my_set_obj_title(UiDripMode,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(UiDripMode, gt_color_hex(0x000000));
	gt_obj_add_event_cb(UiDripMode,EventUpdata,MY_EVENT_UPDATA,NULL);

	/** img1 */
	img1 = gt_img_create(UiDripMode);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab1 */
	lab1 = gt_label_create(UiDripMode);
	gt_obj_set_pos(lab1, 30, 120);
	gt_obj_set_size(lab1, 150, 80);
	gt_label_set_font_color(lab1, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab1, 32);
	gt_label_set_font_family_cn(lab1, 12);
	gt_label_set_font_family_en(lab1, 43);
	gt_label_set_font_family_fl(lab1, 54);
	gt_label_set_font_align(lab1, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab1, title[SystemSetting.langue][1]);



	/** lab3 */
	lab3 = gt_label_create(UiDripMode);
	gt_obj_set_pos(lab3, 250, 120);
	gt_obj_set_size(lab3, 120, 80);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 32);
	gt_label_set_font_family_cn(lab3, 12);
	gt_label_set_font_family_en(lab3, 43);
	gt_label_set_font_family_fl(lab3, 54);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab3, title[SystemSetting.langue][2]);



	/** btn1 */
	btn1 = gt_btn_create(UiDripMode);
	gt_obj_set_pos(btn1, 370, 120);
	gt_obj_set_size(btn1, 80, 80);
	gt_btn_set_font_color(btn1, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn1, 32);
	gt_btn_set_font_family_cn(btn1, 12);
	gt_btn_set_font_family_en(btn1, 43);
	gt_btn_set_font_family_fl(btn1, 54);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	if(DripMode.Switch){
		gt_btn_set_text(btn1, title[SystemSetting.langue][3]);
		gt_btn_set_color_background(btn1, gt_color_hex(0x00FF00));
	}
	else{
		gt_btn_set_text(btn1, title[SystemSetting.langue][4]);
		gt_btn_set_color_background(btn1, gt_color_hex(0xc0c0c0));
	}
	gt_btn_set_color_border(btn1, gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn1,2);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, DripSwitch, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



    /** rect1 */
	rect1 = gt_rect_create(UiDripMode);
	gt_obj_set_pos(rect1, 30, 120);
	gt_obj_set_size(rect1, 150, 80);
	gt_obj_set_opa(rect1, GT_OPA_20);
	gt_rect_set_radius(rect1, 0);
	gt_rect_set_bg_color(rect1, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect1, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect1, 1);
	gt_rect_set_border(rect1, 0);
	gt_obj_add_event_cb(rect1, NULL, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect3 */
	rect3 = gt_rect_create(UiDripMode);
	gt_obj_set_pos(rect3, 250, 120);
	gt_obj_set_size(rect3, 120, 80);
	gt_obj_set_opa(rect3, GT_OPA_20);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0xffffff));
	gt_rect_set_fill(rect3, 1);
	gt_obj_add_event_cb(rect3, NULL, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** btn2 */
	btn2 = gt_btn_create(UiDripMode);
	gt_obj_set_pos(btn2, 181, 120);
	gt_obj_set_size(btn2, 68, 80);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 32);
	gt_btn_set_font_family_cn(btn2, 12);
	gt_btn_set_font_family_en(btn2, 43);
	gt_btn_set_font_family_fl(btn2, 54);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",DripMode.drips);
	gt_btn_set_text(btn2, buffer);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_border(btn2, gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn2,2);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, ChangeDrips, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	return UiDripMode;
}

