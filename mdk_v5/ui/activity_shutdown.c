#include "ui.h"


extern __IO uint8_t   DeviceFlag;

static const char title[5][3][50]={
	"关机",
	"待机",
	"主菜单",

	"Shutdown",
	"Standby",
	"Main Menu",

	"Apagar",
	"En Espera",
	"Menú Principal",

	"關機",
	"待機",
	"主菜單",

	"Desligar",
	"Espera",
	"Menu principal"


};

/** shutdown */
gt_obj_st * shutdown = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * img2 = NULL;
static gt_obj_st * img3 = NULL;
static gt_obj_st * lab1 = NULL;
static gt_obj_st * lab2 = NULL;

/** 返回 */
static void back(gt_event_st * e) {

	my_set_obj_title(ModeSelect,title[SystemSetting.langue][2]);
	gt_disp_stack_go_back(1);
}


static void Confirm(gt_event_st * e){

   	#if 0
	gt_obj_st * temp = gt_disp_get_layer_top();
	printf("parent1 = %p\n",temp->parent);
	printf("type = %d\n",temp->class->type);
	_gt_obj_class_destroy_children(temp);
	printf("parent2 = %p\n",temp->parent);
	printf("type2 = %d\n",temp->class->type);

	// delay_sec(5);
	// not_first_start_write_history_info(EA_Shutdown,EA_Shutdown,NULL);
	// vtaskmanage(1);
	#endif
	// gt_obj_set_visible(img1,GT_INVISIBLE);
	// gt_obj_set_visible(img2,GT_INVISIBLE);
	// gt_obj_set_visible(img3,GT_INVISIBLE);
	// gt_obj_set_visible(img4,GT_VISIBLE);

	not_first_start_write_history_info(EA_Shutdown,EA_Shutdown,NULL);

	// vtaskmanage(1);

	gt_disp_stack_load_scr_anim(GT_SCR_ID_65, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}




static void StandbyBegin(gt_event_st * e){

	not_first_start_write_history_info(EA_Await,EA_Await,NULL);
	gt_disp_stack_load_scr_anim(GT_SCR_ID_84, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
}

gt_obj_st * gt_init_shutdown(void)
{
	shutdown =  gt_obj_create(NULL);
	my_set_obj_title(shutdown,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(shutdown, gt_color_hex(0x000000));
	img1 = NULL;
	img2 = NULL;
	img3 = NULL;
	lab1 = NULL;
	lab2 = NULL;

	/** img1 */
	/** ReturnIcon */
	img1 = gt_img_create(shutdown);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	img2 = gt_img_create(shutdown);
	gt_obj_set_pos(img2, 270, 100);
	gt_obj_set_size(img2, 120, 110);
	gt_img_set_src(img2, "f:img_guanji_120x110.png");
	gt_obj_add_event_cb(img2, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	img3 = gt_img_create(shutdown);
	gt_obj_set_pos(img3, 60, 100);
	gt_obj_set_size(img3, 120, 110);
	gt_img_set_src(img3, "f:img_daiji_120x110.png");
	gt_obj_add_event_cb(img3, StandbyBegin, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab1 */
	lab1 = gt_label_create(shutdown);
	gt_obj_set_pos(lab1, 270, 220);
	gt_obj_set_size(lab1, 150, 50);
	gt_label_set_font_color(lab1, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab1, 32);
	gt_label_set_font_family_cn(lab1, 12);
	gt_label_set_font_family_en(lab1, 43);
	gt_label_set_font_family_fl(lab1, 54);
	gt_label_set_font_align(lab1, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab1, title[SystemSetting.langue][0]);

	/** lab2 */
	lab2 = gt_label_create(shutdown);
	gt_obj_set_pos(lab2, 60, 220);
	gt_obj_set_size(lab2, 150, 90);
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

	return shutdown;
}

































