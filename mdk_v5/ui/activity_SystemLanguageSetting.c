#include "ui.h"
#include "infusion.h"


static const char title[5][1][50]={
	"系统语言",


	"Language",


	"Idioma",


	"系統語言",


	"Linguagem",


};

static const char LanguageTitle [5][50]={"中文简体","English","Spanish","中文繁体","Portuguese"};







/** SystemLanguageSetting */
gt_obj_st * SystemLanguageSetting = NULL;
static gt_obj_st * rect1 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * group1 = NULL;
static gt_obj_st * radio3 = NULL;
static gt_obj_st * radio1 = NULL;
static gt_obj_st * radio2 = NULL;
static gt_obj_st * radio4 = NULL;
static gt_obj_st * radio5 = NULL;
extern gt_obj_st * homelab[5];


extern gt_obj_st * content;
extern gt_obj_st * Rightwarning;
extern gt_obj_st * mute;

extern const char aaatitle[5][7][50];

static uint8_t temp;

//back
static void img1_0_cb(gt_event_st * e) {
	gt_disp_stack_go_back(1);
}

//ok
static void btn1_0_cb(gt_event_st * e) {
	char buffer[30];
	SystemSetting.langue = atoi(e->user_data);
	WriteSystemSettingMessageToFlash();

	gt_label_set_text(homelab[0], aaatitle[SystemSetting.langue][5]);
	gt_label_set_text(homelab[2], aaatitle[SystemSetting.langue][1]);
	gt_label_set_text(homelab[3], aaatitle[SystemSetting.langue][2]);
	gt_label_set_text(homelab[4], aaatitle[SystemSetting.langue][3]);
	gt_label_set_text(homelab[1], aaatitle[SystemSetting.langue][4]);

	if(SystemSetting.langue == Chinese)
	{
		gt_status_bar_left_change_text(content,"主菜单");
 		gt_status_bar_custom_change_text(mute, "报警音暂停");
		gt_status_bar_custom_change_text(Rightwarning,"网电源脱落");
		gt_label_set_font_size(homelab[0], 32);
		gt_label_set_font_family_cn(homelab[0], 12);
		gt_label_set_font_family_en(homelab[0], 43);
		gt_label_set_font_family_fl(homelab[0], 54);
		gt_label_set_font_size(homelab[1], 32);
		gt_label_set_font_family_cn(homelab[1], 12);
		gt_label_set_font_family_en(homelab[1], 43);
		gt_label_set_font_family_fl(homelab[1], 54);
		gt_label_set_font_size(homelab[2], 32);
		gt_label_set_font_family_cn(homelab[2], 12);
		gt_label_set_font_family_en(homelab[2], 43);
		gt_label_set_font_family_fl(homelab[2], 54);
		gt_label_set_font_size(homelab[3], 32);
		gt_label_set_font_family_cn(homelab[3], 12);
		gt_label_set_font_family_en(homelab[3], 43);
		gt_label_set_font_family_fl(homelab[3], 54);
		gt_label_set_font_size(homelab[4], 32);
		gt_label_set_font_family_cn(homelab[4], 12);
		gt_label_set_font_family_en(homelab[4], 43);
		gt_label_set_font_family_fl(homelab[4], 54);
	}
	else if(SystemSetting.langue == English)
	{
		gt_status_bar_left_change_text(content,"Main Menu");
 		gt_status_bar_custom_change_text(mute, "Audio Pause");
		gt_status_bar_custom_change_text(Rightwarning,"No AC Power");
		gt_label_set_font_size(homelab[0], 24);
		gt_label_set_font_family_cn(homelab[0], 11);
		gt_label_set_font_family_en(homelab[0], 41);
		gt_label_set_font_family_fl(homelab[0], 53);
		gt_label_set_font_size(homelab[1], 24);
		gt_label_set_font_family_cn(homelab[1], 11);
		gt_label_set_font_family_en(homelab[1], 41);
		gt_label_set_font_family_fl(homelab[1], 53);
		gt_label_set_font_size(homelab[2], 24);
		gt_label_set_font_family_cn(homelab[2], 11);
		gt_label_set_font_family_en(homelab[2], 41);
		gt_label_set_font_family_fl(homelab[2], 53);
		gt_label_set_font_size(homelab[3], 24);
		gt_label_set_font_family_cn(homelab[3], 11);
		gt_label_set_font_family_en(homelab[3], 41);
		gt_label_set_font_family_fl(homelab[3], 53);
		gt_label_set_font_size(homelab[4], 24);
		gt_label_set_font_family_cn(homelab[4], 11);
		gt_label_set_font_family_en(homelab[4], 41);
		gt_label_set_font_family_fl(homelab[4], 53);
	}
	else if(SystemSetting.langue == Spanish)
	{
		gt_status_bar_left_change_text(content,"Menú Principal");
 		gt_status_bar_custom_change_text(mute, "Pausa de Audio");
		gt_status_bar_custom_change_text(Rightwarning,"Sin Fuente de CA");
		gt_label_set_font_size(homelab[0], 24);
		gt_label_set_font_family_cn(homelab[0], 11);
		gt_label_set_font_family_en(homelab[0], 41);
		gt_label_set_font_family_fl(homelab[0], 53);
		gt_label_set_font_size(homelab[1], 24);
		gt_label_set_font_family_cn(homelab[1], 11);
		gt_label_set_font_family_en(homelab[1], 41);
		gt_label_set_font_family_fl(homelab[1], 53);
		gt_label_set_font_size(homelab[2], 24);
		gt_label_set_font_family_cn(homelab[2], 11);
		gt_label_set_font_family_en(homelab[2], 41);
		gt_label_set_font_family_fl(homelab[2], 53);
		gt_label_set_font_size(homelab[3], 24);
		gt_label_set_font_family_cn(homelab[3], 11);
		gt_label_set_font_family_en(homelab[3], 41);
		gt_label_set_font_family_fl(homelab[3], 53);
		gt_label_set_font_size(homelab[4], 24);
		gt_label_set_font_family_cn(homelab[4], 11);
		gt_label_set_font_family_en(homelab[4], 41);
		gt_label_set_font_family_fl(homelab[4], 53);
	}
	else if(SystemSetting.langue == Chinese2)
	{
		gt_status_bar_left_change_text(content,"主菜單");
 		gt_status_bar_custom_change_text(mute, "報警音暫停");
		gt_status_bar_custom_change_text(Rightwarning,"網電源脫落");
		gt_label_set_font_size(homelab[0], 32);
		gt_label_set_font_family_cn(homelab[0], 12);
		gt_label_set_font_family_en(homelab[0], 43);
		gt_label_set_font_family_fl(homelab[0], 54);
		gt_label_set_font_size(homelab[1], 32);
		gt_label_set_font_family_cn(homelab[1], 12);
		gt_label_set_font_family_en(homelab[1], 43);
		gt_label_set_font_family_fl(homelab[1], 54);
		gt_label_set_font_size(homelab[2], 32);
		gt_label_set_font_family_cn(homelab[2], 12);
		gt_label_set_font_family_en(homelab[2], 43);
		gt_label_set_font_family_fl(homelab[2], 54);
		gt_label_set_font_size(homelab[3], 32);
		gt_label_set_font_family_cn(homelab[3], 12);
		gt_label_set_font_family_en(homelab[3], 43);
		gt_label_set_font_family_fl(homelab[3], 54);
		gt_label_set_font_size(homelab[4], 32);
		gt_label_set_font_family_cn(homelab[4], 12);
		gt_label_set_font_family_en(homelab[4], 43);
		gt_label_set_font_family_fl(homelab[4], 54);
	}
	else if(SystemSetting.langue == Portuguese)
	{
		gt_status_bar_left_change_text(content,"Menu principal");
 		gt_status_bar_custom_change_text(mute, "Pausa de alarme");
		gt_status_bar_custom_change_text(Rightwarning,"Sem alimentação eletrica");
		gt_label_set_font_size(homelab[0], 24);
		gt_label_set_font_family_cn(homelab[0], 11);
		gt_label_set_font_family_en(homelab[0], 41);
		gt_label_set_font_family_fl(homelab[0], 53);
		gt_label_set_font_size(homelab[1], 24);
		gt_label_set_font_family_cn(homelab[1], 11);
		gt_label_set_font_family_en(homelab[1], 41);
		gt_label_set_font_family_fl(homelab[1], 53);
		gt_label_set_font_size(homelab[2], 24);
		gt_label_set_font_family_cn(homelab[2], 11);
		gt_label_set_font_family_en(homelab[2], 41);
		gt_label_set_font_family_fl(homelab[2], 53);
		gt_label_set_font_size(homelab[3], 24);
		gt_label_set_font_family_cn(homelab[3], 11);
		gt_label_set_font_family_en(homelab[3], 41);
		gt_label_set_font_family_fl(homelab[3], 53);
		gt_label_set_font_size(homelab[4], 24);
		gt_label_set_font_family_cn(homelab[4], 11);
		gt_label_set_font_family_en(homelab[4], 41);
		gt_label_set_font_family_fl(homelab[4], 53);
	}

	snprintf(buffer,sizeof(buffer),"%s",LanguageTitle[temp]);
	not_first_start_write_history_info(EA_Amend,Ev_langue,buffer);

	gt_disp_stack_go_back(1);
}

static void Select_English(gt_event_st * e){
	temp = 1;
}

static void Select_Chinese(gt_event_st * e){

	temp = 0;
}

static void Select_Spanish(gt_event_st * e){

	temp = 2;
}

static void Select_Chinese2(gt_event_st * e){

	temp = 3;
}

static void Select_Portuguese(gt_event_st * e){

	temp = 4;
}



gt_obj_st * gt_init_SystemLanguageSetting(void)
{
	SystemLanguageSetting =  gt_obj_create(NULL);
	my_set_obj_title(SystemLanguageSetting,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(SystemLanguageSetting, gt_color_hex(0x000000));
	rect1 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	rect5 = NULL;
	img1 = NULL;
	btn1 = NULL;
	group1 = NULL;
	radio3 = NULL;
	radio1 = NULL;
	radio2 = NULL;
	radio4 = NULL;
	radio5 = NULL;


	/** img1 */
	img1 = gt_img_create(SystemLanguageSetting);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

#if 0
	/** btn1 */
	btn1 = gt_btn_create(SystemLanguageSetting);
	gt_obj_set_pos(btn1, 370, 270);
	gt_obj_set_size(btn1, 110, 50);
	gt_btn_set_font_color(btn1, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn1, 32);
	gt_btn_set_font_family_en(btn1, 43);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, "OK");
	gt_btn_set_color_background(btn1, gt_color_hex(0x00ff40));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn1, 4);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** group1 */
	group1 = gt_group_create(SystemLanguageSetting);
	gt_obj_set_pos(group1, 311, 164);
	gt_obj_set_size(group1, 2, 2);
	gt_obj_set_opa(group1, GT_OPA_0);


		/** rect1 */
	rect1 = gt_rect_create(group1);
	gt_obj_set_pos(rect1, 10, 61);
	gt_obj_set_size(rect1, 226, 60);
	gt_rect_set_bg_color(rect1, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect1, gt_color_hex(0xffffff));
	gt_rect_set_border(rect1, 2);
	gt_rect_set_fill(rect1,1);
	gt_rect_set_radius(rect1,4);
	gt_obj_add_event_cb(rect1, Select_Chinese, GT_EVENT_TYPE_INPUT_RELEASED, "1");


	/** rect2 */
	rect2 = gt_rect_create(group1);
	gt_obj_set_pos(rect2, 240, 61);
	gt_obj_set_size(rect2, 226, 60);
	gt_rect_set_bg_color(rect2, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect2, gt_color_hex(0xffffff));
	gt_rect_set_border(rect2, 2);
	gt_rect_set_fill(rect2,1);
	gt_rect_set_radius(rect2,4);
	gt_obj_add_event_cb(rect2, Select_English, GT_EVENT_TYPE_INPUT_RELEASED, "2");


	/** rect3 */
	rect3 = gt_rect_create(group1);
	gt_obj_set_pos(rect3, 10, 125);
	gt_obj_set_size(rect3, 226, 60);
	gt_rect_set_bg_color(rect3, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect3, gt_color_hex(0xffffff));
	gt_rect_set_border(rect3, 2);
	gt_rect_set_fill(rect3,1);
	gt_rect_set_radius(rect3,4);
	gt_obj_add_event_cb(rect3, Select_Spanish, GT_EVENT_TYPE_INPUT_RELEASED, "3");


	/** rect4 */
	rect4 = gt_rect_create(group1);
	gt_obj_set_pos(rect4, 240, 125);
	gt_obj_set_size(rect4, 226, 60);
	gt_rect_set_bg_color(rect4, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect4, gt_color_hex(0xffffff));
	gt_rect_set_border(rect4, 2);
	gt_rect_set_fill(rect4,1);
	gt_rect_set_radius(rect4,4);
	gt_obj_add_event_cb(rect4, Select_Chinese2, GT_EVENT_TYPE_INPUT_RELEASED, "4");

	/** rect5 */
	rect5 = gt_rect_create(group1);
	gt_obj_set_pos(rect5, 10, 189);
	gt_obj_set_size(rect5, 226, 60);
	gt_rect_set_bg_color(rect5, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect5, gt_color_hex(0xffffff));
	gt_rect_set_border(rect5, 2);
	gt_rect_set_fill(rect5,1);
	gt_rect_set_radius(rect5,4);
	gt_obj_add_event_cb(rect5, Select_Portuguese, GT_EVENT_TYPE_INPUT_RELEASED, "5");



	/** radio3 */
	radio3 = gt_radio_create(group1);
	gt_obj_set_pos(radio3, 15, 125);
	gt_obj_set_size(radio3, 221, 60);
	gt_radio_set_font_color(radio3, gt_color_hex(0xffffff));
	gt_radio_set_font_size(radio3, 32);
	gt_radio_set_font_family_cn(radio3, 12);
	gt_radio_set_font_family_en(radio3, 43);
	gt_radio_set_font_family_fl(radio3, 54);
	gt_radio_set_text(radio3, LanguageTitle[2]);
	gt_radio_set_font_point_offset(radio3, 10, 0);
	gt_obj_add_event_cb(radio3, Select_Spanish, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** radio1 */
	radio1 = gt_radio_create(group1);
	gt_obj_set_pos(radio1, 15, 61);
	gt_obj_set_size(radio1, 221, 60);
	gt_radio_set_font_color(radio1, gt_color_hex(0xffffff));
	gt_radio_set_font_size(radio1, 32);
	gt_radio_set_font_family_cn(radio1, 12);
	gt_radio_set_font_family_en(radio1, 43);
	gt_radio_set_font_family_fl(radio1, 54);
	gt_radio_set_text(radio1,LanguageTitle[0]);
	gt_radio_set_selected(radio1);
	gt_radio_set_font_point_offset(radio1, 10, 0);
	gt_obj_add_event_cb(radio1, Select_Chinese, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** radio2 */
	radio2 = gt_radio_create(group1);
	gt_obj_set_pos(radio2, 245, 61);
	gt_obj_set_size(radio2, 221, 60);
	gt_radio_set_font_color(radio2, gt_color_hex(0xffffff));
	gt_radio_set_font_size(radio2, 32);
	gt_radio_set_font_family_cn(radio2, 12);
	gt_radio_set_font_family_en(radio2, 43);
	gt_radio_set_font_family_fl(radio2, 54);
	gt_radio_set_text(radio2,LanguageTitle[1]);
	gt_radio_set_font_point_offset(radio2, 10, 0);
	gt_obj_add_event_cb(radio2, Select_English, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** radio4 */
	radio4 = gt_radio_create(group1);
	gt_obj_set_pos(radio4, 245, 125);
	gt_obj_set_size(radio4, 221, 60);
	gt_radio_set_font_color(radio4, gt_color_hex(0xffffff));
	gt_radio_set_font_size(radio4, 32);
	gt_radio_set_font_family_cn(radio4, 12);
	gt_radio_set_font_family_en(radio4, 43);
	gt_radio_set_font_family_fl(radio4, 54);
	gt_radio_set_text(radio4, LanguageTitle[3]);
	gt_radio_set_font_point_offset(radio4, 10, 0);
	gt_obj_add_event_cb(radio4, Select_Chinese2, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** radio5 */
	radio5 = gt_radio_create(group1);
	gt_obj_set_pos(radio5, 15, 189);
	gt_obj_set_size(radio5, 221, 60);
	gt_radio_set_font_color(radio5, gt_color_hex(0xffffff));
	gt_radio_set_font_size(radio5, 24);
	gt_radio_set_font_family_cn(radio5, 11);
	gt_radio_set_font_family_en(radio5, 41);
	gt_radio_set_font_family_fl(radio5, 53);
	gt_radio_set_text(radio5, LanguageTitle[4]);
	gt_radio_set_font_point_offset(radio5, 10, 0);
	gt_obj_add_event_cb(radio5, Select_Portuguese, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	if(SystemSetting.langue == 0)
		gt_radio_set_selected(radio1);
	else if(SystemSetting.langue == 1)
		gt_radio_set_selected(radio2);
	else if(SystemSetting.langue == 2)
		gt_radio_set_selected(radio3);
	else if(SystemSetting.langue == 3)
		gt_radio_set_selected(radio4);
	else if(SystemSetting.langue == 4)
		gt_radio_set_selected(radio5);
#else
	/** btn2 */
	btn2 = gt_btn_create(SystemLanguageSetting);
	gt_obj_set_pos(btn2, 10, 61);
	gt_obj_set_size(btn2, 226, 60);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 32);
	gt_btn_set_font_family_cn(btn2, 12);
	gt_btn_set_font_family_en(btn2, 43);
	gt_btn_set_font_family_fl(btn2, 54);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2,  LanguageTitle[0]);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn2, 4);
	gt_btn_set_border_width(btn2,2);
	gt_obj_add_event_cb(btn2, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "0");



	/** btn3 */
	btn3 = gt_btn_create(SystemLanguageSetting);
	gt_obj_set_pos(btn3, 240, 61);
	gt_obj_set_size(btn3, 226, 60);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn3, 32);
	gt_btn_set_font_family_cn(btn3, 12);
	gt_btn_set_font_family_en(btn3, 43);
	gt_btn_set_font_family_fl(btn3, 54);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3,  LanguageTitle[1]);
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn3, 4);
	gt_btn_set_border_width(btn3,2);
	gt_obj_add_event_cb(btn3, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "1");



	/** btn4 */
	btn4 = gt_btn_create(SystemLanguageSetting);
	gt_obj_set_pos(btn4, 10, 125);
	gt_obj_set_size(btn4, 226, 60);
	gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn4, 32);
	gt_btn_set_font_family_cn(btn4, 12);
	gt_btn_set_font_family_en(btn4, 43);
	gt_btn_set_font_family_fl(btn4, 54);
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4,  LanguageTitle[2]);
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn4, 4);
	gt_btn_set_border_width(btn4,2);
	gt_obj_add_event_cb(btn4, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "2");



	/** btn5 */
	btn5 = gt_btn_create(SystemLanguageSetting);
	gt_obj_set_pos(btn5, 240, 125);
	gt_obj_set_size(btn5, 226, 60);
	gt_btn_set_font_color(btn5, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn5, 32);
	gt_btn_set_font_family_cn(btn5, 12);
	gt_btn_set_font_family_en(btn5, 43);
	gt_btn_set_font_family_fl(btn5, 54);
	gt_btn_set_font_align(btn5, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn5,  LanguageTitle[3]);
	gt_btn_set_color_background(btn5, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn5, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn5,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn5, 4);
	gt_btn_set_border_width(btn5,2);
	gt_obj_add_event_cb(btn5, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "3");

	/** btn6 */
	btn6 = gt_btn_create(SystemLanguageSetting);
	gt_obj_set_pos(btn6, 10, 189);
	gt_obj_set_size(btn6, 226, 60);
	gt_btn_set_font_color(btn6, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn6, 32);
	gt_btn_set_font_family_cn(btn6, 12);
	gt_btn_set_font_family_en(btn6, 43);
	gt_btn_set_font_family_fl(btn6, 54);
	gt_btn_set_font_align(btn6, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn6,  LanguageTitle[4]);
	gt_btn_set_color_background(btn6, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn6, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn6,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn6, 4);
	gt_btn_set_border_width(btn6,2);
	gt_obj_add_event_cb(btn6, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, "4");
#endif

	return SystemLanguageSetting;
}

