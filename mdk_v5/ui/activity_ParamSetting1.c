#include "ui.h"
#include "up.h"

extern int BlevelData[15];

/** ParamSetting1 */
gt_obj_st * ParamSetting1 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab6 = NULL;
static gt_obj_st * lab7 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * rect7 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn7 = NULL;
static gt_obj_st * btn8 = NULL;

static const char title[5][6][50]={
	"参数设定",
	"输液器选择",
	"设置",
	"阻塞压力",
	"压力单位",
	"主菜单",

	"Infusion Setting",
	"Select IV Set Brand",
	"Setting",
	"Occlusion Pressure",
	"Unit of Pressure",
	"Main Menu",

	"Configuración de Infusión",
	"Seleccionar IV Set Marca",
	"Config.",
	"Presión de Oclusión",
	"Unidad de Presión",
	"Menú Principal",

	"輸注設定",
	"輸液器選擇",
	"設置",
	"阻塞壓力",
	"壓力單位",
	"主菜單",

	"Configuração de Infusão",
	"Selecionar marca de equipo",
	"Config.",
	"Pressão de Oclusão",
	"Unidade de pressão",
	"Menu principal"
};


static void Back(gt_event_st * e) {
	my_set_obj_title(ParamSetting1,title[SystemSetting.langue][5]);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_HOME, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void BrandChange(gt_event_st * e) {

	gt_disp_stack_load_scr(GT_SCR_ID_87);

}

static void BlockPressure(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_24, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}

static void PressureUnitChange(gt_event_st * e) {

	gt_disp_stack_load_scr_anim(GT_SCR_ID_25, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}


/** 上一页 */
static void UpPage(gt_event_st * e) {

	gt_disp_stack_load_scr(GT_SCR_ID_22);

}

/** 下一页 */
static void DownPage(gt_event_st * e) {

	gt_disp_stack_load_scr(GT_SCR_ID_21);

}


gt_obj_st * gt_init_ParamSetting1(void)
{
	char temp[20];
	ParamSetting1 =  gt_obj_create(NULL);
	my_set_obj_title(ParamSetting1,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(ParamSetting1, gt_color_hex(0x000000));

	lab3 = NULL;
	lab6 = NULL;
	lab7 = NULL;
	img1 = NULL;
	rect3 = NULL;
	rect5 = NULL;
	rect7 = NULL;
	lab8 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn7 = NULL;
	btn8 = NULL;
#if 0
/** btn1 */
	btn1 = gt_btn_create(ParamSetting1);
	gt_obj_set_pos(btn1, 10, 61);
	gt_obj_set_size(btn1, 226, 60);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn1, 32);
		gt_btn_set_font_family_cn(btn1, 12);
		gt_btn_set_font_family_en(btn1, 43);
		gt_btn_set_font_family_fl(btn1, 54);
	}
	else
	{
		gt_btn_set_font_size(btn1, 24);
		gt_btn_set_font_family_cn(btn1, 11);
		gt_btn_set_font_family_en(btn1, 41);
		gt_btn_set_font_family_fl(btn1, 53);
	}
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, title[SystemSetting.langue][1]);
	gt_btn_set_color_background(btn1, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn1, 4);
	gt_btn_set_border_width(btn1,2);
	gt_obj_add_event_cb(btn1, BrandChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


		/** btn2 */
	btn2 = gt_btn_create(ParamSetting1);
	gt_obj_set_pos(btn2, 240, 61);
	gt_obj_set_size(btn2, 226, 60);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn2, 32);
		gt_btn_set_font_family_cn(btn2, 12);
		gt_btn_set_font_family_en(btn2, 43);
		gt_btn_set_font_family_fl(btn2, 54);
	}
	else
	{
		gt_btn_set_font_size(btn2, 24);
		gt_btn_set_font_family_cn(btn2, 11);
		gt_btn_set_font_family_en(btn2, 41);
		gt_btn_set_font_family_fl(btn2, 53);
	}
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, title[SystemSetting.langue][2]);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn2, 4);
	gt_btn_set_border_width(btn2,2);
	gt_obj_add_event_cb(btn2, BrandChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn3 */
	btn3 = gt_btn_create(ParamSetting1);
	gt_obj_set_pos(btn3, 10, 125);
	gt_obj_set_size(btn3, 226, 60);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn3, 32);
		gt_btn_set_font_family_cn(btn3, 12);
		gt_btn_set_font_family_en(btn3, 43);
		gt_btn_set_font_family_fl(btn3, 54);
	}
	else
	{
		gt_btn_set_font_size(btn3, 24);
		gt_btn_set_font_family_cn(btn3, 11);
		gt_btn_set_font_family_en(btn3, 41);
		gt_btn_set_font_family_fl(btn3, 53);
	}
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, title[SystemSetting.langue][4]);
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn3, 4);
	gt_btn_set_border_width(btn3,2);
	gt_obj_add_event_cb(btn3, BlockPressure, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn4 */
	btn4 = gt_btn_create(ParamSetting1);
	gt_obj_set_pos(btn4, 240, 125);
	gt_obj_set_size(btn4, 226, 60);
	gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn4, 32);
		gt_btn_set_font_family_cn(btn4, 12);
		gt_btn_set_font_family_en(btn4, 43);
		gt_btn_set_font_family_fl(btn4, 54);
	}
	else
	{
		gt_btn_set_font_size(btn4, 24);
		gt_btn_set_font_family_cn(btn4, 11);
		gt_btn_set_font_family_en(btn4, 41);
		gt_btn_set_font_family_fl(btn4, 53);
	}
	gt_btn_set_font_align(btn4, GT_ALIGN_LEFT_MID);
	gt_btn_set_text(btn4, title[SystemSetting.langue][7]);
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn4, 4);
	gt_btn_set_border_width(btn4,2);
	gt_obj_add_event_cb(btn4, PressureUnitChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
#endif

	/** rect2 */
	/** 输液器选择 */
	// rect2 = gt_rect_create(ParamSetting1);
	// gt_obj_set_pos(rect2, 10, 61);
	// gt_obj_set_size(rect2, 340, 60);
	// gt_rect_set_radius(rect2, 0);
	// gt_rect_set_bg_color(rect2, gt_color_hex(0x323334));
	// gt_rect_set_color_border(rect2, gt_color_hex(0xffffff));
	// gt_rect_set_border(rect2, 2);
	// gt_rect_set_fill(rect2,1);
	// gt_obj_add_event_cb(rect2, BrandChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn1 */
	btn1 = gt_btn_create(ParamSetting1);
	gt_obj_set_pos(btn1, 10, 61);
	gt_obj_set_size(btn1, 340, 60);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn1, 32);
		gt_btn_set_font_family_cn(btn1, 12);
		gt_btn_set_font_family_en(btn1, 43);
		gt_btn_set_font_family_fl(btn1, 54);
	}
	else
	{
		gt_btn_set_font_size(btn1, 24);
		gt_btn_set_font_family_cn(btn1, 11);
		gt_btn_set_font_family_en(btn1, 41);
		gt_btn_set_font_family_fl(btn1, 53);
	}
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1,title[SystemSetting.langue][1]);
	gt_btn_set_color_background(btn1, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn1, 4);
	gt_btn_set_border_width(btn1,2);
	gt_obj_add_event_cb(btn1, BrandChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(ParamSetting1);
	gt_obj_set_pos(btn2, 10, 125);
	gt_obj_set_size(btn2, 340, 60);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn2, 32);
		gt_btn_set_font_family_cn(btn2, 12);
		gt_btn_set_font_family_en(btn2, 43);
		gt_btn_set_font_family_fl(btn2, 54);
	}
	else
	{
		gt_btn_set_font_size(btn2, 24);
		gt_btn_set_font_family_cn(btn2, 11);
		gt_btn_set_font_family_en(btn2, 41);
		gt_btn_set_font_family_fl(btn2, 53);
	}
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2,title[SystemSetting.langue][3]);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn2, 4);
	gt_btn_set_border_width(btn2,2);
	gt_obj_add_event_cb(btn2, BlockPressure, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn3 */
	btn3 = gt_btn_create(ParamSetting1);
	gt_obj_set_pos(btn3, 10, 189);
	gt_obj_set_size(btn3, 340, 60);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_btn_set_font_size(btn3, 32);
		gt_btn_set_font_family_cn(btn3, 12);
		gt_btn_set_font_family_en(btn3, 43);
		gt_btn_set_font_family_fl(btn3, 54);
	}
	else
	{
		gt_btn_set_font_size(btn3, 24);
		gt_btn_set_font_family_cn(btn3, 11);
		gt_btn_set_font_family_en(btn3, 41);
		gt_btn_set_font_family_fl(btn3, 53);
	}
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3,title[SystemSetting.langue][4]);
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn3, 4);
	gt_btn_set_border_width(btn3,2);
	gt_obj_add_event_cb(btn3, PressureUnitChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect4 */
	/** 阻塞压力切换 */
	// rect4 = gt_rect_create(ParamSetting1);
	// gt_obj_set_pos(rect4, 10, 125);
	// gt_obj_set_size(rect4, 340, 60);
	// gt_rect_set_radius(rect4, 0);
	// gt_rect_set_bg_color(rect4, gt_color_hex(0x323334));
	// gt_rect_set_color_border(rect4, gt_color_hex(0xffffff));
	// gt_rect_set_border(rect4, 2);
	// gt_rect_set_fill(rect4,1);
	// gt_obj_add_event_cb(rect4, BlockPressure, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** rect6 */
	/** 压力单位选择 */
	// rect6 = gt_rect_create(ParamSetting1);
	// gt_obj_set_pos(rect6, 10, 189);
	// gt_obj_set_size(rect6, 340, 60);
	// gt_rect_set_radius(rect6, 0);
	// gt_rect_set_bg_color(rect6, gt_color_hex(0x323334));
	// gt_rect_set_color_border(rect6, gt_color_hex(0xffffff));
	// gt_rect_set_border(rect6, 2);
	// gt_rect_set_fill(rect6,1);
	// gt_obj_add_event_cb(rect6, PressureUnitChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab2 */
	// lab2 = gt_label_create(ParamSetting1);
	// gt_obj_set_pos(lab2, 10, 61);
	// gt_obj_set_size(lab2, 340, 60);
	// gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	// gt_label_set_font_size(lab2, 32);
	// gt_label_set_font_family_cn(lab2, 12);
	// gt_label_set_font_family_en(lab2, 43);
	// gt_label_set_font_family_fl(lab2, 54);
	// gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	// gt_label_set_text(lab2, title[SystemSetting.langue][1]);
	// gt_obj_add_event_cb(lab2, BrandChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab3 */
	lab3 = gt_label_create(ParamSetting1);
	gt_obj_set_pos(lab3, 351, 61);
	gt_obj_set_size(lab3, 119, 60);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 32);
	gt_label_set_font_family_cn(lab3, 12);
	gt_label_set_font_family_en(lab3, 43);
	gt_label_set_font_family_fl(lab3, 54);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab3, title[SystemSetting.langue][2]);
	gt_obj_add_event_cb(lab3, BrandChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab4 */
	// lab4 = gt_label_create(ParamSetting1);
	// gt_obj_set_pos(lab4, 10, 125);
	// gt_obj_set_size(lab4, 340, 60);
	// gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	// gt_label_set_font_size(lab4, 32);
	// gt_label_set_font_family_cn(lab4, 12);
	// gt_label_set_font_family_en(lab4, 43);
	// gt_label_set_font_family_fl(lab4, 54);
	// gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	// gt_label_set_text(lab4, title[SystemSetting.langue][3]);
	// gt_obj_add_event_cb(lab4, BlockPressure, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab5 */
	// lab5 = gt_label_create(ParamSetting1);
	// gt_obj_set_pos(lab5, 10, 189);
	// gt_obj_set_size(lab5, 340, 60);
	// gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
	// gt_label_set_font_size(lab5, 32);
	// gt_label_set_font_family_cn(lab5, 12);
	// gt_label_set_font_family_en(lab5, 43);
	// gt_label_set_font_family_fl(lab5, 54);
	// gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
	// gt_label_set_text(lab5, title[SystemSetting.langue][4]);
	// gt_obj_add_event_cb(lab5, PressureUnitChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab6 */
	lab6 = gt_label_create(ParamSetting1);
	gt_obj_set_pos(lab6, 351, 125);
	gt_obj_set_size(lab6, 119, 60);
	gt_label_set_font_color(lab6, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab6, 24);
	gt_label_set_font_family_en(lab6, 41);
	gt_label_set_font_family_cn(lab6, 11);
	gt_label_set_font_family_fl(lab6, 53);
	gt_label_set_font_align(lab6, GT_ALIGN_CENTER_MID);
	snprintf(temp,sizeof(temp),"%.1f",PressureConversion(BlevelData[ParamSetting.BlockLevel],P_mmHg,ParamSetting.PressUint));

	gt_label_set_text(lab6, temp);


	/** lab7 */
	lab7 = gt_label_create(ParamSetting1);
	gt_obj_set_pos(lab7, 351, 189);
	gt_obj_set_size(lab7, 119, 60);
	gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab7, 24);
	gt_label_set_font_family_en(lab7, 41);
	gt_label_set_font_family_cn(lab7, 11);
	gt_label_set_font_family_fl(lab7, 53);
	gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab7, GetPressUintString(ParamSetting.PressUint));

	/** rect3 */
	/** 输液器设置 */
	rect3 = gt_rect_create(ParamSetting1);
	gt_obj_set_pos(rect3, 351, 61);
	gt_obj_set_size(rect3, 119, 60);
	gt_obj_set_opa(rect3, GT_OPA_20);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0x778899));
	gt_rect_set_fill(rect3, 1);
	gt_obj_add_event_cb(rect3, BrandChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect5 */
	/** 阻塞压力值设置 */
	rect5 = gt_rect_create(ParamSetting1);
	gt_obj_set_pos(rect5, 351, 125);
	gt_obj_set_size(rect5, 119, 60);
	gt_obj_set_opa(rect5, GT_OPA_20);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect5, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect5, gt_color_hex(0x778899));
	gt_rect_set_fill(rect5, 1);
	gt_obj_add_event_cb(rect5, BlockPressure, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** rect7 */
	/** 压力单位 */
	rect7 = gt_rect_create(ParamSetting1);
	gt_obj_set_pos(rect7, 351, 189);
	gt_obj_set_size(rect7, 119, 60);
	gt_obj_set_opa(rect7, GT_OPA_20);
	gt_rect_set_radius(rect7, 0);
	gt_rect_set_bg_color(rect7, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect7, gt_color_hex(0x778899));
	gt_rect_set_fill(rect7, 1);
	gt_obj_add_event_cb(rect7, PressureUnitChange, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** img1 */
	/** 返回 */
	img1 = gt_img_create(ParamSetting1);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 75, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, Back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** btn7 */
	btn7 = gt_btn_create(ParamSetting1);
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
	btn8 = gt_btn_create(ParamSetting1);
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
	gt_obj_add_event_cb(btn8, DownPage, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** lab8 */
	/** 页数标签 */
	lab8 = gt_label_create(ParamSetting1);
	gt_obj_set_pos(lab8, 250, 270);
	gt_obj_set_size(lab8, 76, 34);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 24);
	gt_label_set_font_family_en(lab8, 41);
	gt_label_set_font_family_cn(lab8, 11);
	gt_label_set_font_family_fl(lab8, 53);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab8, "1/3");


	return ParamSetting1;
}

