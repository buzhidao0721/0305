#include "ui.h"
#include "infusion.h"

/** Version */
gt_obj_st * Version = NULL;
static gt_obj_st * rect1 = NULL;
static gt_obj_st * rect2 = NULL;
static gt_obj_st * rect3 = NULL;
static gt_obj_st * rect4 = NULL;
static gt_obj_st * rect5 = NULL;
static gt_obj_st * rect6 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * lab4 = NULL;
static gt_obj_st * lab5 = NULL;
static gt_obj_st * lab6 = NULL;
static gt_obj_st * lab8 = NULL;

static char buffer[30];

static const char title[5][5][50]={
	"版本信息",
	"系统软件版本：",
	"驱动软件版本：",
	"序列号：",
	"物料号：",

	"Version",
	"System SW:",
	"Driver SW:",
	"S/N:",
	"Item Number:",

	"Versión",
	"Sistema de SW:",
	"Versión de SW:",
	"S/N:",
	"Número de Artículo:",

	"版本資訊",
	"系統軟體版本:",
	"驅動軟體版本:",
	"序列號:",
	"物料號:",

	"Versão",
	"Sistema SW:",
	"Drive SW:",
	"S/N:",
	"Número do Item:"

};



static void img1_0_cb(gt_event_st * e) {
	gt_disp_stack_go_back(1);
}

gt_obj_st * gt_init_Version(void)
{
	Version =  gt_obj_create(NULL);
	my_set_obj_title(Version,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(Version, gt_color_hex(0x000000));
	rect1 = NULL;
	rect2 = NULL;
	rect3 = NULL;
	rect4 = NULL;
	rect5 = NULL;
	rect6 = NULL;
	img1 = NULL;
	lab2 = NULL;
	lab3 = NULL;
	lab4 = NULL;
	lab5 = NULL;
	lab6 = NULL;
	lab8 = NULL;

	/** img1 */
	img1 = gt_img_create(Version);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** rect1 */
	rect1 = gt_rect_create(Version);
	gt_obj_set_pos(rect1, 10, 61);
	gt_obj_set_size(rect1, 220, 44);
	gt_obj_set_opa(rect1, GT_OPA_20);
	gt_rect_set_radius(rect1, 0);
	gt_rect_set_bg_color(rect1, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect1, gt_color_hex(0xA9A9A9));
	gt_rect_set_fill(rect1, 1);

	/** rect2 */
	rect2 = gt_rect_create(Version);
	gt_obj_set_pos(rect2, 231, 61);
	gt_obj_set_size(rect2, 229, 44);
	gt_obj_set_opa(rect2, GT_OPA_20);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect2, gt_color_hex(0xA9A9A9));
	gt_rect_set_fill(rect2, 1);

	/** rect3 */
	rect3 = gt_rect_create(Version);
	gt_obj_set_pos(rect3, 10, 109);
	gt_obj_set_size(rect3, 220, 44);
	gt_obj_set_opa(rect3, GT_OPA_20);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0xA9A9A9));
	gt_rect_set_fill(rect3, 1);

	/** rect4 */
	rect4 = gt_rect_create(Version);
	gt_obj_set_pos(rect4, 231, 109);
	gt_obj_set_size(rect4, 229, 44);
	gt_obj_set_opa(rect4, GT_OPA_20);
	gt_rect_set_radius(rect4, 0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect4, gt_color_hex(0xA9A9A9));
	gt_rect_set_fill(rect4, 1);

	/** rect5 */
	rect5 = gt_rect_create(Version);
	gt_obj_set_pos(rect5, 10, 157);
	gt_obj_set_size(rect5, 220, 44);
	gt_obj_set_opa(rect5, GT_OPA_20);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect2, gt_color_hex(0xA9A9A9));
	gt_rect_set_fill(rect2, 1);

	/** rect6 */
	rect6 = gt_rect_create(Version);
	gt_obj_set_pos(rect6, 231, 157);
	gt_obj_set_size(rect6, 229, 44);
	gt_obj_set_opa(rect6, GT_OPA_20);
	gt_rect_set_radius(rect6, 0);
	gt_rect_set_bg_color(rect6, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect6, gt_color_hex(0xA9A9A9));
	gt_rect_set_fill(rect6, 1);


	/** lab2 */
	lab2 = gt_label_create(Version);
	gt_obj_set_pos(lab2, 10, 61);
	gt_obj_set_size(lab2, 220, 44);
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
	gt_label_set_font_align(lab2, GT_ALIGN_LEFT);
	gt_label_set_text(lab2, title[SystemSetting.langue][1]);


	/** lab3 */
	lab3 = gt_label_create(Version);
	gt_obj_set_pos(lab3, 10, 109);
	gt_obj_set_size(lab3, 220, 44);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(lab3, 32);
		gt_label_set_font_family_cn(lab3, 12);
		gt_label_set_font_family_en(lab3, 43);
		gt_label_set_font_family_fl(lab3, 54);
	}
	else
	{

		gt_label_set_font_size(lab3, 24);
		gt_label_set_font_family_cn(lab3, 11);
		gt_label_set_font_family_en(lab3, 41);
		gt_label_set_font_family_fl(lab3, 53);
	}
	gt_label_set_font_align(lab3, GT_ALIGN_LEFT);
	gt_label_set_text(lab3,title[SystemSetting.langue][3]);


	/** lab4 */
	lab4 = gt_label_create(Version);
	gt_obj_set_pos(lab4, 10, 157);
	gt_obj_set_size(lab4, 220, 44);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	if(SystemSetting.langue == Chinese || SystemSetting.langue == Chinese2)
	{
		gt_label_set_font_size(lab4, 32);
		gt_label_set_font_family_cn(lab4, 12);
		gt_label_set_font_family_en(lab4, 43);
		gt_label_set_font_family_fl(lab4, 54);
	}
	else
	{

		gt_label_set_font_size(lab4, 16);
		gt_label_set_font_family_cn(lab4, 9);
		gt_label_set_font_family_en(lab4, 39);
		gt_label_set_font_family_fl(lab4, 50);
	}
	gt_label_set_font_align(lab4, GT_ALIGN_LEFT);
	gt_label_set_text(lab4, title[SystemSetting.langue][4]);


	/** lab5 */
	lab5 = gt_label_create(Version);
	gt_obj_set_pos(lab5, 230, 61);
	gt_obj_set_size(lab5, 230, 44);
	gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab5, 24);
	gt_label_set_font_family_cn(lab5, 11);
	gt_label_set_font_family_en(lab5, 41);
	gt_label_set_font_family_fl(lab5, 53);
	gt_label_set_font_align(lab5, GT_ALIGN_LEFT);
	gt_label_set_text(lab5, SystemSetting.Version.software);


	/** lab6 */
	lab6 = gt_label_create(Version);
	gt_obj_set_pos(lab6, 230, 109);
	gt_obj_set_size(lab6, 230, 44);
	gt_label_set_font_color(lab6, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab6, 24);
	gt_label_set_font_family_cn(lab6, 11);
	gt_label_set_font_family_en(lab6, 41);
	gt_label_set_font_family_fl(lab6, 53);
	gt_label_set_font_align(lab6, GT_ALIGN_LEFT);
	snprintf(buffer,sizeof(buffer),"%s",SystemSetting.Version.SerialNumber);
	gt_label_set_text(lab6, buffer);


	/** lab8 */
	lab8 = gt_label_create(Version);
	gt_obj_set_pos(lab8, 230, 157);
	gt_obj_set_size(lab8, 230, 44);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 24);
	gt_label_set_font_family_cn(lab8, 11);
	gt_label_set_font_family_en(lab8, 41);
	gt_label_set_font_family_fl(lab8, 53);
	gt_label_set_font_align(lab8, GT_ALIGN_LEFT_MID);
	snprintf(buffer,sizeof(buffer),"%s",SystemSetting.Version.MaterialNumber);
	gt_label_set_text(lab8, buffer);


	return Version;
}

