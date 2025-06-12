#include "ui.h"

static const char title[5][6][50]={
    "输液器设置",
	"设定品牌名",
	"新增输液器品牌",
	"删除输液器品牌",
	"请先添加输液器品牌",
	"主菜单",

    "Infusion Set",
	"Set IV Set Brand Name",
	"Add IV Set Brand",
	"Delete IV Set Brand",
	"Please add an IV Set brand!",
	"Main Menu",

    "Config. Set Infusión",
	"Ajuste la marca de IV set ",
	"Agregar IV Set Marca",
	"Eliminar IV Set Marca",
	"¡Agregue una marca de IV Set!",
	"Menú Principal",

    "輸液器設定",
	"設定品牌名",
	"新增輸液器品牌",
	"刪除輸液器品牌",
	"請先添加輸液器品牌",
	"主菜單",

    "Config. Conjunto Infusão",
	"Selecionar marca de equipo",
	"Adicionar marca do equipo",
	"Excluir marca do equipo",
	"Por favor, adicione uma marca de equipo!",
	"Menu principal"

};



/** InfusionSet */
gt_obj_st * InfusionSet = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * rect8 = NULL;
static gt_obj_st * lab3 = NULL;

static void back(gt_event_st * e){
	gt_disp_stack_go_back(1);
};
static void ChangeBrandName(gt_event_st * e) {
//	gt_obj_st * target_scr = gt_init_SystemDataSetting();
//	gt_disp_set_backoff_scr(target_scr, gt_init_Maintenance1_3, 500, 0);
	brandchoice2_from = 5;
	gt_disp_stack_load_scr_anim(GT_SCR_ID_88, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);

}

static void AddBrand(gt_event_st * e) {

    int number = getNowInfusionListNum();

	if(number > InfusionTube_MaxNumber)
	{

		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		gt_obj_set_visible(lab3,GT_VISIBLE);
		if(SystemSetting.langue == Chinese)
			gt_label_set_text(lab3,"输液器品牌已满");
		else if(SystemSetting.langue == English)
			gt_label_set_text(lab3,"Infusion pump brand is full");
		else if(SystemSetting.langue == Spanish)
			gt_label_set_text(lab3,"La marca del infusor está llena");
		else if(SystemSetting.langue == Chinese2)
			gt_label_set_text(lab3,"輸液器品牌已滿");
		else if(SystemSetting.langue == Portuguese)
			gt_label_set_text(lab3,"A marca do infusor está cheia");
	}
	else
	{
		strcpy(keyboards.title,title[SystemSetting.langue][2]);
		keyboards.id = 2;
		gt_disp_stack_load_scr_anim(GT_SCR_ID_83, GT_SCR_ANIM_TYPE_NONE, 500, 0, false);
	}
}

static void DelBrand(gt_event_st * e) {
	char buffer[50];

    int number=getNowInfusionListNum();
	if(number <= 2)
	{

		gt_obj_set_visible(rect8,GT_VISIBLE);
		gt_obj_set_visible(btn6,GT_VISIBLE);
		gt_obj_set_visible(lab3,GT_VISIBLE);
		if(SystemSetting.langue == Chinese)
			gt_label_set_text(lab3,"请先添加输液器品牌");
		else if(SystemSetting.langue == English)
			gt_label_set_text(lab3,"Please add an infusion pump brand first");
		else if(SystemSetting.langue == Spanish)
			gt_label_set_text(lab3,"Por favor, primero añada una marca de infusor");
		else if(SystemSetting.langue == Chinese2)
			gt_label_set_text(lab3,"請先添加輸液器品牌");
		else if(SystemSetting.langue == Portuguese)
			gt_label_set_text(lab3,"Por favor, adicione uma marca de infusor primeiro");
	}
	else
		gt_disp_stack_load_scr_anim(GT_SCR_ID_49, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void OK(gt_event_st * e) {


	gt_obj_set_visible(rect8,GT_INVISIBLE);
	gt_obj_set_visible(btn6,GT_INVISIBLE);
	gt_obj_set_visible(lab3,GT_INVISIBLE);

}

static void update(gt_event_st * e){
	if(atoi(e->param) == 2)  //增加输液器品牌
	{
		//printf("arrive here1!\n");
		InfusionNode_t* node=(InfusionNode_t *)malloc(sizeof(InfusionNode_t));
		InfusionNodeMessage message;

		//printf("%s\n",tubename);
		strcpy(message.ch_name,tubename);
		strcpy(message.en_name,tubename);
		strcpy(message.es_name,tubename);
		strcpy(message.pu_name,tubename);
		strcpy(message.ch2_name,tubename);

		message.Calibdata1 = 7.48;
		message.Calibdata2 = 7.21;
		message.AD0 = 18530;
		message.AD40 = 18826;
		message.AD70 = 19166;
		message.AD120 = 19592;
		message.P40 = 40;
		message.P70 = 70;
		message.P120 = 120;

		node->message = message;
		node->nextnode = NULL;
		AddInfusionNode(node,false);
		not_first_start_write_history_info(EA_Add,Ev_Tube,tubename);
	}
}

gt_obj_st * gt_init_InfusionSet(void)
{
	InfusionSet =  gt_obj_create(NULL);
	my_set_obj_title(InfusionSet,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(InfusionSet, gt_color_hex(0x000000));
	gt_obj_add_event_cb(InfusionSet, update, MY_EVENT_UPDATA, NULL);
	img1 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn6 = NULL;
	rect8 = NULL;
	lab3 = NULL;


	char buffer[50];

	/** img1 */
	img1 = gt_img_create(InfusionSet);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 60, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	btn1 = gt_btn_create(InfusionSet);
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
	gt_obj_add_event_cb(btn1, ChangeBrandName, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(InfusionSet);
	gt_obj_set_pos(btn2, 10, 125);
	gt_obj_set_size(btn2, 460, 60);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 32);
	gt_btn_set_font_family_cn(btn2, 12);
	gt_btn_set_font_family_en(btn2, 43);
	gt_btn_set_font_family_fl(btn2, 54);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, title[SystemSetting.langue][2]);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn2, 4);
	gt_btn_set_border_width(btn2,2);
	gt_obj_add_event_cb(btn2, AddBrand, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn3 */
	btn3 = gt_btn_create(InfusionSet);
	gt_obj_set_pos(btn3, 10, 189);
	gt_obj_set_size(btn3, 460, 60);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn3, 32);
	gt_btn_set_font_family_cn(btn3, 12);
	gt_btn_set_font_family_en(btn3, 43);
	gt_btn_set_font_family_fl(btn3, 54);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, title[SystemSetting.langue][3]);
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn3, 4);
	gt_btn_set_border_width(btn3,2);
	gt_obj_add_event_cb(btn3, DelBrand, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/*对话框外框*/
	/** rect8 */
	rect8 = gt_rect_create(InfusionSet);
	gt_obj_set_pos(rect8, 130, 110);
	gt_obj_set_size(rect8, 220, 130);
	gt_rect_set_radius(rect8, 0);
	gt_rect_set_bg_color(rect8, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect8, gt_color_hex(0xc0c0c0));
	gt_rect_set_fill(rect8, 1);
	gt_rect_set_border(rect8, 0);
	my_rect_set_feedback(rect8,false);
	gt_obj_set_visible(rect8,GT_INVISIBLE);

	/*对话框文本*/
	/** lab3 */
	lab3 = gt_label_create(InfusionSet);
	gt_obj_set_pos(lab3, 130, 110);
	gt_obj_set_size(lab3, 200, 120);
	gt_label_set_font_color(lab3, gt_color_hex(0x000000));
	gt_label_set_font_size(lab3, 24);
	gt_label_set_font_family_en(lab3, 41);
	gt_label_set_font_family_cn(lab3, 11);
	gt_label_set_font_family_fl(lab3, 53);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	gt_obj_set_visible(lab3,GT_INVISIBLE);

	/*对话框确认按键*/
	/** btn6 */
	btn6 = gt_btn_create(InfusionSet);
	gt_obj_set_pos(btn6, 260, 195);
	gt_obj_set_size(btn6, 80, 45);
	gt_btn_set_font_color(btn6, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn6, 24);
	gt_btn_set_font_family_cn(btn6, 11);
	gt_btn_set_font_family_en(btn6, 41);
	gt_btn_set_font_family_fl(btn6, 53);
	gt_btn_set_font_align(btn6, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn6, "OK");
	gt_btn_set_color_background(btn6, gt_color_hex(0x0080ff));
	gt_btn_set_color_pressed(btn6, gt_color_hex(0x00a8ff));
	// gt_btn_set_color_border(btn6, gt_color_hex(0x228B22));
	// gt_btn_set_border_width(btn6, 4);
	gt_btn_set_radius(btn6, 4);
	gt_obj_add_event_cb(btn6, OK, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	gt_obj_set_visible(btn6,GT_INVISIBLE);

	return InfusionSet;
}

