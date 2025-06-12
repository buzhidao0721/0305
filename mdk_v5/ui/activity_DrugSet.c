#include "ui.h"

static const char title[5][4][50]={
    "药物名设置",
	"添加药物名",
	"删除药物名",
	"主菜单",

    "Drug Name",
	"Add Drug Name",
	"Delete Drug Name",
	"Main Menu",

    "Config. Nombre Medicamento",
	"Agregar Medicamento",
	"Eliminar Medicamento",
	"Menú Principal",

    "藥物名設定",
	"添加藥物名",
	"刪除藥物名",
	"主菜單",

    "Config. Nome Medicamento",
	"Add Nome do Medicamento",
	"Excluir nome do medicamento",
	"Menu principal"

};



/** DrugSet */
gt_obj_st * DrugSet = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * lab1 = NULL;
static gt_obj_st * rect1 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;

static void back(gt_event_st * e){
	gt_disp_stack_go_back(1);
};

static void AddDrug(gt_event_st * e) {
	char buffer[50];
	int number = getNowDrugListNum();
	if(number > DrugTube_MaxNumber)
	{

		gt_obj_set_visible(rect1,GT_VISIBLE);
		gt_obj_set_visible(btn3,GT_VISIBLE);
		gt_obj_set_visible(lab1,GT_VISIBLE);
		if(SystemSetting.langue == Chinese)
			gt_label_set_text(lab1,"药物库已满");
		else if(SystemSetting.langue == English)
			gt_label_set_text(lab1,"Drug library is full");
		else if(SystemSetting.langue == Spanish)
			gt_label_set_text(lab1,"La biblioteca de medicamentos está llena");
		else if(SystemSetting.langue == Chinese2)
			gt_label_set_text(lab1,"藥物庫已滿");
		else if(SystemSetting.langue == Portuguese)
			gt_label_set_text(lab1,"A biblioteca de medicamentos está cheia");
	}
	else
	{
		strcpy(keyboards.title,title[SystemSetting.langue][1]);
		keyboards.id = 3;
		gt_disp_stack_load_scr_anim(GT_SCR_ID_83, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
	}
}

static void DeleteDrug(gt_event_st * e) {
	char buffer[50];
	int number = getNowDrugListNum();
	if(number <= 35)
	{

		gt_obj_set_visible(rect1,GT_VISIBLE);
		gt_obj_set_visible(btn3,GT_VISIBLE);
		gt_obj_set_visible(lab1,GT_VISIBLE);
		if(SystemSetting.langue == Chinese)
			gt_label_set_text(lab1,"请先添加药物名称");
		else if(SystemSetting.langue == English)
			gt_label_set_text(lab1,"Please add a drug name first");
		else if(SystemSetting.langue == Spanish)
			gt_label_set_text(lab1,"Por favor, primero añada un nombre de medicamento");
		else if(SystemSetting.langue == Chinese2)
			gt_label_set_text(lab1,"請先添加藥物名稱");
		else if(SystemSetting.langue == Portuguese)
			gt_label_set_text(lab1,"Por favor, adicione um nome de medicamento primeiro");
	}
	else
		gt_disp_stack_load_scr_anim(GT_SCR_ID_48, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}


static void OK(gt_event_st * e) {


	gt_obj_set_visible(rect1,GT_INVISIBLE);
	gt_obj_set_visible(btn3,GT_INVISIBLE);
	gt_obj_set_visible(lab1,GT_INVISIBLE);

}

static void EventUpdata(gt_event_st * e)
{
	if(atoi(e->param) == 3)  //增加药品名
	{
		//printf("arrive here1!\n");
		DrugNode_t* node=(DrugNode_t *)malloc(sizeof(DrugNode_t));
		DrugNodeMessage message;

		//printf("%s\n",drugname);
		strcpy(message.ch_name,drugname);
		strcpy(message.en_name,drugname);
		strcpy(message.es_name,drugname);
		strcpy(message.pu_name,drugname);
		strcpy(message.ch2_name,drugname);

		node->message = message;
		node->nextnode = NULL;
		AddDrugNode(node,false);
		not_first_start_write_history_info(EA_Add,Ev_ConfirmDrug,drugname);
	}
}

gt_obj_st * gt_init_DrugSet(void)
{
	DrugSet =  gt_obj_create(NULL);
	my_set_obj_title(DrugSet,title[SystemSetting.langue][0]);
	gt_obj_add_event_cb(DrugSet,EventUpdata,MY_EVENT_UPDATA,NULL);
	gt_screen_set_bgcolor(DrugSet, gt_color_hex(0x000000));
	img1 = NULL;
	lab1 = NULL;
	rect1 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;


	char buffer[50];

	/** img1 */
	img1 = gt_img_create(DrugSet);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	btn1 = gt_btn_create(DrugSet);
	gt_obj_set_pos(btn1, 10, 61);
	gt_obj_set_size(btn1, 460, 60);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn1, 32);
	gt_btn_set_font_family_cn(btn1, 12);
	gt_btn_set_font_family_en(btn1, 43);
	gt_btn_set_font_family_fl(btn1, 54);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, title[SystemSetting.langue][1]);
	gt_btn_set_color_background(btn1, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn1, 4);
	gt_btn_set_border_width(btn1,2);
	gt_obj_add_event_cb(btn1, AddDrug, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(DrugSet);
	gt_obj_set_pos(btn2, 10, 125);
	gt_obj_set_size(btn2, 460, 60);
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
	gt_obj_add_event_cb(btn2, DeleteDrug, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

		/*对话框外框*/
	/** rect1 */
	rect1 = gt_rect_create(DrugSet);
	gt_obj_set_pos(rect1, 130, 110);
	gt_obj_set_size(rect1, 220, 130);
	gt_rect_set_radius(rect1, 0);
	gt_rect_set_bg_color(rect1, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect1, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect1, 1);
	gt_rect_set_border(rect1, 0);
	my_rect_set_feedback(rect1,false);
	gt_obj_set_visible(rect1,GT_INVISIBLE);

	/*对话框文本*/
	/** lab13 */
	lab1 = gt_label_create(DrugSet);
	gt_obj_set_pos(lab1, 130, 110);
	gt_obj_set_size(lab1, 200, 120);
	gt_label_set_font_color(lab1, gt_color_hex(0x000000));
	gt_label_set_font_size(lab1, 24);
	gt_label_set_font_family_en(lab1, 41);
	gt_label_set_font_family_cn(lab1, 11);
	gt_label_set_font_family_fl(lab1, 53);
	gt_label_set_font_align(lab1, GT_ALIGN_CENTER_MID);
	gt_obj_set_visible(lab1,GT_INVISIBLE);

	/*对话框确认按键*/
	/** btn3 */
	btn3 = gt_btn_create(DrugSet);
	gt_obj_set_pos(btn3, 260, 195);
	gt_obj_set_size(btn3, 80, 45);
	gt_btn_set_font_color(btn3, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn3, 24);
	gt_btn_set_font_family_cn(btn3, 11);
	gt_btn_set_font_family_en(btn3, 41);
	gt_btn_set_font_family_fl(btn3, 53);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, "OK");
	gt_btn_set_color_background(btn3, gt_color_hex(0x0080ff));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	// gt_btn_set_color_border(btn3, gt_color_hex(0x228B22));
	// gt_btn_set_border_width(btn3, 4);
	gt_btn_set_radius(btn3, 4);
	gt_obj_add_event_cb(btn3, OK, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	gt_obj_set_visible(btn3,GT_INVISIBLE);


	return DrugSet;
}

