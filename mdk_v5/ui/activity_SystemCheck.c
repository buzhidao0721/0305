#include "ui.h"


/** SystemCheck */
gt_obj_st * SystemCheck = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;


static const char title[5][5][65]={
	"系统自检",
	"确定进行系统自检吗？",
	"确认",
	"返回",
	"系统自检完成",

    "System Check",
	"Confirm System Check?",
	"Confirm",
	"Return",
	"System self-check complete",

    "Chequeo del Sistema",
	"¿Confirmar Chequeo del Sistema?",
	"Confirmar",
	"Retorno",
	"Autocomprobación del sistema completada",

    "系統自檢",
	"確認進行系統自檢嗎？",
	"確認",
	"返回",
	"系統自檢完成",

    "Verificação do Sistema",
	"Confirmar Verificação do Sistema?",
	"Confirmar",
	"Retornar",
	"Autoteste do sistema concluído"

};


static void btn1_0_cb(gt_event_st * e) {
	delay_sec(2);
	gt_obj_set_visible(btn1,GT_INVISIBLE);
	gt_obj_set_visible(btn2,GT_INVISIBLE);
	gt_obj_set_visible(btn3,GT_VISIBLE);
	gt_label_set_text(lab2, title[SystemSetting.langue][4]);
}





static void btn2_0_cb(gt_event_st * e) {

	gt_disp_stack_go_back(1);
}

gt_obj_st * gt_init_SystemCheck(void)
{
	SystemCheck =  gt_obj_create(NULL);
	my_set_obj_title(SystemCheck,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(SystemCheck, gt_color_hex(0x000000));
	lab2 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	 

	/** lab2 */
	lab2 = gt_label_create(SystemCheck);
	gt_obj_set_pos(lab2, 0, 137);
	gt_obj_set_size(lab2, 480, 120);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 32);
	gt_label_set_font_family_cn(lab2, 12);
	gt_label_set_font_family_en(lab2, 43);
	gt_label_set_font_family_fl(lab2, 54);
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, title[SystemSetting.langue][1]);


	/** btn1 */
	btn1 = gt_btn_create(SystemCheck);
	gt_obj_set_pos(btn1, 307, 255);
	gt_obj_set_size(btn1, 120, 50);
	gt_btn_set_font_color(btn1, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn1, 24);
	gt_btn_set_font_family_cn(btn1, 11);
	gt_btn_set_font_family_en(btn1, 41);
	gt_btn_set_font_family_fl(btn1, 53);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1,title[SystemSetting.langue][2]);
	gt_btn_set_color_background(btn1, gt_color_hex(0x00ff40));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1, gt_color_hex(0x228B22));
	gt_btn_set_border_width(btn1, 4);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(SystemCheck);
	gt_obj_set_pos(btn2, 55, 255);
	gt_obj_set_size(btn2, 120, 50);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 24);
	gt_btn_set_font_family_cn(btn2, 11);
	gt_btn_set_font_family_en(btn2, 41);
	gt_btn_set_font_family_fl(btn2, 53);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2,title[SystemSetting.langue][3]);
	gt_btn_set_color_background(btn2, gt_color_hex(0xc0c0c0));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn2, 4);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, btn2_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn3 */
	btn3 = gt_btn_create(SystemCheck);
	gt_obj_set_pos(btn3, 185, 255);
	gt_obj_set_size(btn3, 110, 50);
	gt_btn_set_font_color(btn3, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn3, 24);
	gt_btn_set_font_family_cn(btn3, 11);
	gt_btn_set_font_family_en(btn3, 41);
	gt_btn_set_font_family_fl(btn3, 53);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3,title[SystemSetting.langue][3]);
	gt_btn_set_color_background(btn3, gt_color_hex(0xc0c0c0));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn3, 4);
	gt_btn_set_radius(btn3, 4);
	gt_obj_add_event_cb(btn3, btn2_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	gt_obj_set_visible(btn3,GT_INVISIBLE);



	return SystemCheck;
}

