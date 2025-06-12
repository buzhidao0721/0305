#include "ui.h"


/** ExportHistory */
gt_obj_st * ExportHistory = NULL;
static gt_obj_st * lab1 = NULL;
static gt_obj_st * lab2 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * btn1 = NULL;
static int Export;

static const char title[5][3][50]={
	"导出历史记录",
	"是否导出历史记录",
	"请连接设备,等待导出完成",

	"Export history.",
	"Export history records",
	"Connect the device and wait for export.",

	"Exportar historial.",
	"Exportar registros históricos",
	"Conecte el dispositivo y espere la exportación.",

	"導出歷史記錄",
	"是否導出歷史記錄",
	"請連接設備，等待導出完成",

	"Exportar histórico.",
	"Exportar registros históricos",
	"Conecte o dispositivo e aguarde a exportação."
};

static void btn1_0_cb(gt_event_st * e) {
	Export = 2;
    gt_obj_set_visible(lab1 ,GT_INVISIBLE);
    gt_obj_set_visible(btn1 ,GT_INVISIBLE);
    gt_obj_set_visible(lab2 ,GT_VISIBLE);
	//usb_config_process_history();
//	write_history_to_fatfs(); //д��ʷ��¼���ļ�ϵͳ
//    usb_msc_cdc_config();
}


static void img1_0_cb(gt_event_st * e) {
	if(Export == 1)
		gt_disp_stack_go_back(1);
	else if(Export == 2)
		gt_disp_stack_go_back(2);
}

gt_obj_st * gt_init_ExportHistory(void)
{
	ExportHistory =  gt_obj_create(NULL);
	my_set_obj_title(ExportHistory,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(ExportHistory, gt_color_hex(0x000000));
	Export = 1;

	/** img1 */
	img1 = gt_img_create(ExportHistory);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 80, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	lab1 = NULL;
	lab2 = NULL;
	img1 = NULL;
	btn1 = NULL;

	// /** svg1 */
	// svg1 = gt_img_create(ExportHistory);
	// gt_obj_set_pos(svg1, 291, 270);
	// gt_obj_set_size(svg1, 48, 48);
	// gt_img_set_src(svg1, "f:img_65x65_arrow_circle_down_120_3.png");

	// /** svg2 */
	// svg2 = gt_img_create(ExportHistory);
	// gt_obj_set_pos(svg2, 190, 272);
	// gt_obj_set_size(svg2, 48, 48);
	// gt_img_set_src(svg2, "f:img_65x65_arrow_circle_up_120_4.png");

	/** lab11 */
	lab1 = gt_label_create(ExportHistory);
	gt_obj_set_pos(lab1, 0, 120);
	gt_obj_set_size(lab1, 480, 70);
	gt_label_set_font_color(lab1, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab1, 32);
	gt_label_set_font_family_en(lab1, 43);
	gt_label_set_font_family_cn(lab1, 12);
	gt_label_set_font_family_fl(lab1, 54);
	gt_label_set_font_align(lab1, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab1,title[SystemSetting.langue][1]);



	/** lab11 */
	lab2 = gt_label_create(ExportHistory);
	gt_obj_set_pos(lab2, 0, 120);
	gt_obj_set_size(lab2, 480, 70);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 32);
	gt_label_set_font_family_en(lab2, 43);
	gt_label_set_font_family_cn(lab2, 12);
	gt_label_set_font_family_fl(lab2, 54);
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2,title[SystemSetting.langue][2]);
    gt_obj_set_visible(lab2 ,GT_INVISIBLE);

	/** btn1 */
	btn1 = gt_btn_create(ExportHistory);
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


	return ExportHistory;
}

