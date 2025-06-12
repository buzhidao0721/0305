#include "ui.h"
#include "library_infusion.h"
/** screen_Maintenance_Normal_Three */
gt_obj_st * System_Upgrade = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab2 = NULL;

static const char title[5][6][50]={
	"系统升级",
	"请连接数据线后按下运行",
	"运行",
	"",
	"",
	"",

	"Maintenance",
	"Set IV Set Brand Name",
	"Add IV Set Brand",
	"",
	"",
	"",

	"Mantenimiento",
	"Ajuste la marca de IV set ",
	"Agregar IV Set Marca",
	"",
	"",
	"",

	"系統維護",
	"設定品牌名",
	"新增輸液器品牌",
	"",
	"",
	"",

	"Manutenção",
	"Selecionar marca de equipo",
	"Adicionar marca do equipo",
	"",
	"",
	""
};

static void btn1_0_cb(gt_event_st * e) {

	//usb_config_process_bootload();

	app_jump_to_bootloader();
}



static void img1_0_cb(gt_event_st * e) {
		gt_disp_stack_go_back(1);
}




gt_obj_st * gt_init_System_Upgrade(void)
{
	System_Upgrade =  gt_obj_create(NULL);
	my_set_obj_title(System_Upgrade,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(System_Upgrade, gt_color_hex(0x000000));
	btn1 = NULL;
	img1 = NULL;
	lab2 = NULL;


	/** img1 */
	img1 = gt_img_create(System_Upgrade);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 80, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);



	/** lab2 */
	lab2 = gt_label_create(System_Upgrade);
	gt_obj_set_pos(lab2, 0, 120);
	gt_obj_set_size(lab2, 480, 70);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 24);
	gt_label_set_font_family_cn(lab2, 11);
	gt_label_set_font_family_en(lab2, 41);
	gt_label_set_font_family_fl(lab2, 53);
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, title[SystemSetting.langue][1]);

	/** btn1 */
	btn1 = gt_btn_create(System_Upgrade);
	gt_obj_set_pos(btn1, 140, 255);
	gt_obj_set_size(btn1, 200, 55);
	gt_btn_set_font_color(btn1, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn1, 24);
	gt_btn_set_font_family_cn(btn1, 11);
	gt_btn_set_font_family_en(btn1, 41);
	gt_btn_set_font_family_fl(btn1, 53);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, title[SystemSetting.langue][0]);
	gt_btn_set_color_border(btn1, gt_color_hex(0x778899));
	gt_btn_set_border_width(btn1, 4);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, btn1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	return System_Upgrade;
}

