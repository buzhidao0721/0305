#include "ui.h"
#include "infusion.h"

/** SystemSetting1 */
gt_obj_st * SystemSetting1 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * svg3 = NULL;
static gt_obj_st * svg4 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * lab9 = NULL;
static gt_obj_st * lab10 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * btn7 = NULL;
static gt_obj_st * btn8 = NULL;
static gt_obj_st * slider1 = NULL;
static gt_obj_st * slider2 = NULL;
static double voice =0 ;
static double temp = 0 , temp2 = 0;
static char buffer[30];

extern uint8_t touch_state;
#define system 0
static const char title[5][5][50]={
	"系统设定",
	"音量",
	"亮度",
	"床号",
	"主菜单",

	"System",
	"Sound",
	"Brightness",
	"Bed Number",
	"Main Menu",

	"Sistema",
	"Sonido",
	"Brillo",
	"Número de Cama",
	"Menú Principal",

	"系統設定",
	"音量",
	"亮度",
	"床號",
	"主菜單",

	"Sistema",
	"Som",
	"Brilho",
	"Numero do leito",
	"Menu principal"

};




static void back(gt_event_st * e) {
	my_set_obj_title(ModeSelect,title[SystemSetting.langue][4]);
	WriteSystemSettingMessageToFlash();
	gt_disp_stack_load_scr_anim(GT_SCR_ID_HOME, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void UpPage(gt_event_st * e) {
	gt_disp_stack_load_scr_anim(GT_SCR_ID_31, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void NextPage(gt_event_st * e) {
	gt_disp_stack_load_scr_anim(GT_SCR_ID_31, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}



static void btn1_0_cb(gt_event_st * e) {
	//在这里调节扬声器音量
	//Send key.wav to flash

	if(touch_state == GT_INDEV_STATE_RELEASED)
	{
		voice = gt_slider_get_pos(slider1);
		gt_slider_set_pos(slider1, (int16_t)voice);
		WT588F_Send_Data(0xE0 + (uint32_t)voice*2-1);
		//write to flash
		SystemSetting.Volume = (int16_t)voice;
		snprintf(buffer,sizeof(buffer),"%d",SystemSetting.Volume);
		gt_label_set_text(lab9, buffer);
		delay_ms(8);
		WT588F_Send_Data(0x04); //Play the key.wav
		not_first_start_write_history_info(EA_Set,Ev_SoundSize,buffer);
		WriteSystemSettingMessageToFlash();
	}
}


static void btn3_0_cb(gt_event_st * e) {
	//调节亮度
	if(touch_state == GT_INDEV_STATE_RELEASED)
	{
		temp = gt_slider_get_pos(slider2);
		temp2 = tmr_period_value_get(TMR13); //Get the current period value
		tmr_channel_value_set(TMR13, TMR_SELECT_CHANNEL_1, (uint32_t)(100+50 * temp -1));   //Divide 50% into eight parts
		//write to flash
		SystemSetting.Light = (uint8_t)temp;
		snprintf(buffer,sizeof(buffer),"%d",SystemSetting.Light);
		gt_label_set_text(lab10, buffer);
		WriteSystemSettingMessageToFlash();
		snprintf(buffer,sizeof(buffer),"%d",SystemSetting.Light);
		not_first_start_write_history_info(EA_Set,Ev_Setlightsize,buffer);
	}
}


gt_obj_st * gt_init_SystemSetting1(void)
{
	lab2 = NULL;
	img1 = NULL;
	svg3 = NULL;
	svg4 = NULL;
	lab8 = NULL;
	lab9 = NULL;
	lab10 = NULL;
	lab3 = NULL;
	rect2 = NULL;
	rect4 = NULL;
	btn7 = NULL;
	btn8 = NULL;
	slider1 = NULL;
	slider2 = NULL;
	SystemSetting1 =  gt_obj_create(NULL);
	my_set_obj_title(SystemSetting1,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(SystemSetting1, gt_color_hex(0x000000));


	/** img1 */
	img1 = gt_img_create(SystemSetting1);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 90, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** btn7 */
	btn7 = gt_btn_create(SystemSetting1);
	gt_obj_set_pos(btn7, 140, 255);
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
	gt_obj_add_event_cb(btn7, UpPage, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn8 */
	btn8 = gt_btn_create(SystemSetting1);
	gt_obj_set_pos(btn8, 360, 255);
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
	gt_obj_add_event_cb(btn8, NextPage, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect2 */
	rect2 = gt_rect_create(SystemSetting1);
	gt_obj_set_pos(rect2, 10, 61);
	gt_obj_set_size(rect2, 140, 60);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect2, gt_color_hex(0xffffff));
	gt_rect_set_border(rect2, 2);
	gt_rect_set_fill(rect2,1);


	/** rect4 */
	rect4 = gt_rect_create(SystemSetting1);
	gt_obj_set_pos(rect4, 10, 125);
	gt_obj_set_size(rect4, 140, 60);
	gt_rect_set_radius(rect4, 0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0x323334));
	gt_rect_set_color_border(rect4, gt_color_hex(0xffffff));
	gt_rect_set_border(rect4, 2);
	gt_rect_set_fill(rect4,1);

	/** svg3 */
	svg3 = gt_img_create(SystemSetting1);
	gt_obj_set_pos(svg3, 177, 72);
	gt_obj_set_size(svg3, 35, 35);
	gt_img_set_src(svg3, "f:img_Volume_35x35.png");

	/** svg4 */
	svg4 = gt_img_create(SystemSetting1);
	gt_obj_set_pos(svg4, 177, 136);
	gt_obj_set_size(svg4, 35, 35);
	gt_img_set_src(svg4, "f:img_Light_35x35.png");

	/** slider1 */
	slider1 = gt_slider_create(SystemSetting1);
	gt_obj_set_pos(slider1, 150, 61);
	gt_obj_set_size(slider1, 290, 60);
	gt_slider_set_start_end(slider1, 0, 8);
	gt_slider_set_pos(slider1, (int16_t)SystemSetting.Volume);
	gt_slider_set_color_act(slider1, gt_color_hex(0xffffff));
	gt_slider_set_color_ina(slider1, gt_color_hex(0x323334));
	gt_slider_set_tag_visible(slider1, 0);
	gt_slider_set_dir(slider1, GT_BAR_DIR_HOR_L2R);
	gt_slider_set_thickness(slider1, 40);
	gt_slider_set_tag_size(slider1, 40);
	gt_obj_add_event_cb(slider1, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** slider2 */
	slider2 = gt_slider_create(SystemSetting1);
	gt_obj_set_pos(slider2, 150, 125);
	gt_obj_set_size(slider2, 290, 60);
	gt_slider_set_start_end(slider2, 0, 8);
	gt_slider_set_pos(slider2, (int16_t)SystemSetting.Light);
	gt_slider_set_color_act(slider2, gt_color_hex(0xffffff));
	gt_slider_set_color_ina(slider2, gt_color_hex(0x323334));
	gt_slider_set_tag_visible(slider2, 0);
	gt_slider_set_dir(slider2, GT_BAR_DIR_HOR_L2R);
	gt_slider_set_thickness(slider2, 40);
	gt_slider_set_tag_size(slider2, 40);
	gt_obj_add_event_cb(slider2, btn3_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab9 */
	lab9 = gt_label_create(SystemSetting1);
	gt_obj_set_pos(lab9, 425, 61);
	gt_obj_set_size(lab9, 30, 60);
	gt_label_set_font_color(lab9, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab9, 24);
	gt_label_set_font_family_en(lab9, 41);
	gt_label_set_font_family_cn(lab9, 11);
	gt_label_set_font_family_fl(lab9, 53);
	gt_label_set_font_align(lab9, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",SystemSetting.Volume);
	gt_label_set_text(lab9,buffer);

	/** lab10 */
	lab10 = gt_label_create(SystemSetting1);
	gt_obj_set_pos(lab10, 425, 125);
	gt_obj_set_size(lab10, 30, 60);
	gt_label_set_font_color(lab10, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab10, 24);
	gt_label_set_font_family_en(lab10, 41);
	gt_label_set_font_family_cn(lab10, 11);
	gt_label_set_font_family_fl(lab10, 53);
	gt_label_set_font_align(lab10, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"%d",SystemSetting.Light);
	gt_label_set_text(lab10, buffer);


	/** lab8 */
	lab8 = gt_label_create(SystemSetting1);
	gt_obj_set_pos(lab8, 250, 270);
	gt_obj_set_size(lab8, 76, 34);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 24);
	gt_label_set_font_family_en(lab8, 41);
	gt_label_set_font_family_cn(lab8, 11);
	gt_label_set_font_family_fl(lab8, 53);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab8, "1/2");

	/** lab2 */
	lab2 = gt_label_create(SystemSetting1);
	gt_obj_set_pos(lab2, 10, 61);
	gt_obj_set_size(lab2, 140, 60);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 32);
	gt_label_set_font_family_cn(lab2, 12);
	gt_label_set_font_family_en(lab2, 43);
	gt_label_set_font_family_fl(lab2, 54);
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, title[SystemSetting.langue][1]);

	/** light */
	lab3 = gt_label_create(SystemSetting1);
	gt_obj_set_pos(lab3, 10, 125);
	gt_obj_set_size(lab3, 140, 60);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 32);
	gt_label_set_font_family_cn(lab3, 12);
	gt_label_set_font_family_en(lab3, 43);
	gt_label_set_font_family_fl(lab3, 54);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab3, title[SystemSetting.langue][2]);


	return SystemSetting1;
}

