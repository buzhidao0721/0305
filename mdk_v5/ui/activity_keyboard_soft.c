#include "ui.h"
#include "library_drug.h"


extern _Bool enterkey;
extern char tubename[30];
extern char drugname[50];

/** Screen_KeyBoard_Soft */
gt_obj_st * Screen_KeyBoard_Soft = NULL;
static gt_obj_st * lab1 = NULL;
static gt_obj_st * lab3 = NULL;
static gt_obj_st * rect8 = NULL;
static gt_obj_st * input1 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * btn7 = NULL;
static gt_obj_st * btn8 = NULL;
static gt_obj_st * btn9 = NULL;
static gt_obj_st * btn10 = NULL;
static gt_obj_st * btn11 = NULL;
static gt_obj_st * btn12 = NULL;
static gt_obj_st * btn13 = NULL;
static gt_obj_st * btn14 = NULL;
static gt_obj_st * btn15 = NULL;
static gt_obj_st * btn16 = NULL;
static gt_obj_st * btn17 = NULL;
static gt_obj_st * btn18 = NULL;
static gt_obj_st * btn19 = NULL;
static gt_obj_st * btn20 = NULL;
static gt_obj_st * btn21 = NULL;
static gt_obj_st * btn22 = NULL;
static gt_obj_st * btn23 = NULL;
static gt_obj_st * btn24 = NULL;
static gt_obj_st * btn25 = NULL;
static gt_obj_st * btn26 = NULL;
static gt_obj_st * btn27 = NULL;
static gt_obj_st * btn28 = NULL;
static gt_obj_st * btn29 = NULL;
static gt_obj_st * btn30 = NULL;
static gt_obj_st * btn31 = NULL;
static gt_obj_st * btn32 = NULL;
static gt_obj_st * btn33 = NULL;
static gt_obj_st * btn34 = NULL;
static gt_obj_st * btn35 = NULL;
static gt_obj_st * btn36 = NULL;
static gt_obj_st * btn37 = NULL;
static gt_obj_st * btn38 = NULL;
static gt_obj_st * btn39 = NULL;
static gt_obj_st * btn40 = NULL;

extern int BrandSerialNumber;

/* back */
static void Back(gt_event_st * e) {

//	headvisiable(1);
	enterkey = false;
	gt_disp_stack_go_back(1);
	
}



//delete one
static void DeleteOne(gt_event_st * e) {
	gt_input_del_value(input1);
}



// confirm
static void Confirm(gt_event_st * e) {
	if(my_judge_obj_exists(GT_SCR_ID_46) && keyboards.id == 1) //修改序列号
	{
		if(strlen(gt_input_get_value(input1))==0){
			gt_obj_set_visible(rect8,GT_VISIBLE); 
			gt_obj_set_visible(btn40,GT_VISIBLE); 
			gt_obj_set_visible(lab3,GT_VISIBLE); 
			if(SystemSetting.langue == Chinese)
				gt_label_set_text(lab3,"请输入序列号");
			else if(SystemSetting.langue == English)
				gt_label_set_text(lab3,"Please enter the serial number");
			else if(SystemSetting.langue == Spanish)
				gt_label_set_text(lab3,"Ingrese el número de serie");
			else if(SystemSetting.langue == Chinese2)
				gt_label_set_text(lab3,"請輸入序列號");
			else if(SystemSetting.langue == Portuguese)
				gt_label_set_text(lab3,"Insira o número de série");
			return;
		}
		strcpy(SystemSetting.Version.SerialNumber,gt_input_get_value(input1));
		gt_event_send(Maintenance2,MY_EVENT_UPDATA,"1");
		enterkey = false;
	//	headvisiable(1);
		WriteSystemSettingMessageToFlash();
		gt_disp_stack_load_scr_anim(GT_SCR_ID_46, GT_SCR_ANIM_TYPE_NONE, 0, 0, true);
	}
	else if(my_judge_obj_exists(GT_SCR_ID_66) && keyboards.id == 2) //增加输液器品牌
	{	
		if(strlen(gt_input_get_value(input1))==0){
			gt_obj_set_visible(rect8,GT_VISIBLE); 
			gt_obj_set_visible(btn40,GT_VISIBLE); 
			gt_obj_set_visible(lab3,GT_VISIBLE); 
			if(SystemSetting.langue == Chinese)
				gt_label_set_text(lab3,"请输入输液器品牌");
			else if(SystemSetting.langue == English)
				gt_label_set_text(lab3,"Please enter the infusion set brand");
			else if(SystemSetting.langue == Spanish)
				gt_label_set_text(lab3,"Ingrese la marca del equipo de infusión");
			else if(SystemSetting.langue == Chinese2)
				gt_label_set_text(lab3,"請輸入輸液器品牌");
			else if(SystemSetting.langue == Portuguese)
				gt_label_set_text(lab3,"Insira a marca do equipo de infusão");
			return;
		}
		strcpy(tubename,gt_input_get_value(input1));
		gt_event_send(InfusionSet,MY_EVENT_UPDATA,"2");
		enterkey = false;
	//	headvisiable(1);
		gt_disp_stack_load_scr_anim(GT_SCR_ID_66, GT_SCR_ANIM_TYPE_NONE, 0, 0, true);
	}
	else if(my_judge_obj_exists(GT_SCR_ID_67) && keyboards.id == 3) //增加药物名
	{	
		if(strlen(gt_input_get_value(input1))==0){
			gt_obj_set_visible(rect8,GT_VISIBLE); 
			gt_obj_set_visible(btn40,GT_VISIBLE); 
			gt_obj_set_visible(lab3,GT_VISIBLE); 
			if(SystemSetting.langue == Chinese)
				gt_label_set_text(lab3,"请输入药物名");
			else if(SystemSetting.langue == English)
				gt_label_set_text(lab3,"Please enter the drug name");
			else if(SystemSetting.langue == Spanish)
				gt_label_set_text(lab3,"Ingrese el nombre del medicamento");
			else if(SystemSetting.langue == Chinese2)
				gt_label_set_text(lab3,"請輸入藥物名");
			else if(SystemSetting.langue == Portuguese)
				gt_label_set_text(lab3,"Insira o nome do medicamento");
			return;
		}	
		strcpy(drugname,gt_input_get_value(input1));
		gt_event_send(DrugSet,MY_EVENT_UPDATA,"3");
		enterkey = false;
	//	headvisiable(1);
		gt_disp_stack_load_scr_anim(GT_SCR_ID_67, GT_SCR_ANIM_TYPE_NONE, 0, 0, true);
	}
	else if(my_judge_obj_exists(GT_SCR_ID_88) && keyboards.id == 4) //设定输液器品牌
	{	
		if(strlen(gt_input_get_value(input1))==0){
			gt_obj_set_visible(rect8,GT_VISIBLE); 
			gt_obj_set_visible(btn40,GT_VISIBLE); 
			gt_obj_set_visible(lab3,GT_VISIBLE); 
			if(SystemSetting.langue == Chinese)
				gt_label_set_text(lab3,"请输入输液器品牌");
			else if(SystemSetting.langue == English)
				gt_label_set_text(lab3,"Please enter the infusion set brand");
			else if(SystemSetting.langue == Spanish)
				gt_label_set_text(lab3,"Ingrese la marca del equipo de infusión");
			else if(SystemSetting.langue == Chinese2)
				gt_label_set_text(lab3,"請輸入輸液器品牌");
			else if(SystemSetting.langue == Portuguese)
				gt_label_set_text(lab3,"Insira a marca do equipo de infusão");
			return;
		}	
		strcpy(infusion_data.tubename,gt_input_get_value(input1));
		InfusionNode_t* tempnode = fineInfusionNodeByPosit(BrandSerialNumber);
		//写入内容
		if(SystemSetting.langue == Chinese)
			strcpy(tempnode->message.ch_name,infusion_data.tubename);
		else if(SystemSetting.langue == Chinese2)
			strcpy(tempnode->message.ch2_name,infusion_data.tubename);
		else if(SystemSetting.langue == English)
			strcpy(tempnode->message.en_name,infusion_data.tubename);
		else if(SystemSetting.langue == Spanish)
			strcpy(tempnode->message.es_name,infusion_data.tubename);
		else if(SystemSetting.langue == Portuguese)
			strcpy(tempnode->message.pu_name,infusion_data.tubename);
		enterkey = false;
		headvisiable(1);
		gt_disp_stack_load_scr_anim(GT_SCR_ID_66, GT_SCR_ANIM_TYPE_NONE, 0, 0, true);
	}
	else
	{
		
		enterkey = false;
	//	headvisiable(1);
		gt_disp_stack_go_back(1);
	}

	//memset(EditBuF, 0, sizeof(EditBuF));
}

static void OK(gt_event_st * e) {

	
	gt_obj_set_visible(rect8,GT_INVISIBLE); 
	gt_obj_set_visible(btn40,GT_INVISIBLE); 
	gt_obj_set_visible(lab3,GT_INVISIBLE); 

}


static void Input(gt_event_st * e) {

	gt_input_append_value(input1, e->user_data);

}



gt_obj_st * gt_init_Screen_KeyBoard_Soft(void)
{
	Screen_KeyBoard_Soft = gt_obj_create(NULL);
	gt_screen_set_bgcolor(Screen_KeyBoard_Soft, gt_color_hex(0x000000));
    char temp[50];
	enterkey = false;
	//headvisiable(0);
	lab1 = NULL;
	lab3 = NULL;
	rect8 = NULL;
	input1 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	btn7 = NULL;
	btn8 = NULL;
	btn9 = NULL;
	btn10 = NULL;
	btn11 = NULL;
	btn12 = NULL;
	btn13 = NULL;
	btn14 = NULL;
	btn15 = NULL;
	btn16 = NULL;
	btn17 = NULL;
	btn18 = NULL;
	btn19 = NULL;
	btn20 = NULL;
	btn21 = NULL;
	btn22 = NULL;
	btn23 = NULL;
	btn24 = NULL;
	btn25 = NULL;
	btn26 = NULL;
	btn27 = NULL;
	btn28 = NULL;
	btn29 = NULL;
	btn30 = NULL;
	btn31 = NULL;
	btn32 = NULL;
	btn33 = NULL;
	btn34 = NULL;
	btn35 = NULL;
	btn36 = NULL;
	btn37 = NULL;
	btn38 = NULL;
	btn39 = NULL;
	btn40 = NULL;

    /** lab1 */
	lab1 = gt_label_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(lab1, 0, 50);
	gt_obj_set_size(lab1, 200, 50);
	gt_label_set_font_color(lab1, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab1, 24);
	gt_label_set_font_family_cn(lab1, 11);
	gt_label_set_font_family_en(lab1, 41);
	gt_label_set_font_family_fl(lab1, 53);
	gt_label_set_font_align(lab1, GT_ALIGN_LEFT_MID);
    snprintf(temp,sizeof(temp),"%s",keyboards.title);
	gt_label_set_text(lab1,temp);


	/** btn1 */
	btn1 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn1, 192, 155);
	gt_obj_set_size(btn1, 48, 55);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn1, 24);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, "T");
	gt_btn_set_font_family_en(btn1, 41);
	gt_btn_set_color_background(btn1, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn1, 2);
	gt_btn_set_radius(btn1, 4);
 	gt_obj_add_event_cb(btn1, Input, GT_EVENT_TYPE_INPUT_RELEASED, "T");

	/** btn2 */
	btn2 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn2, 0, 155);
	gt_obj_set_size(btn2, 48, 55);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 24);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2, "Q");
	gt_btn_set_font_family_en(btn2, 41);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn2, 2);
	gt_btn_set_radius(btn2, 4);
    gt_obj_add_event_cb(btn2, Input, GT_EVENT_TYPE_INPUT_RELEASED, "Q");

	/** btn3 */
	btn3 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn3, 48, 155);
	gt_obj_set_size(btn3, 48, 55);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn3, 24);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, "W");
	gt_btn_set_font_family_en(btn3, 41);
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn3, 2);
	gt_btn_set_radius(btn3, 4);
    gt_obj_add_event_cb(btn3, Input, GT_EVENT_TYPE_INPUT_RELEASED, "W");

	/** btn4 */
	btn4 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn4, 336, 155);
	gt_obj_set_size(btn4, 48, 55);
	gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn4, 24);
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4, "I");
	gt_btn_set_font_family_en(btn4, 41);
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn4, 2);
	gt_btn_set_radius(btn4, 4);
    gt_obj_add_event_cb(btn4, Input, GT_EVENT_TYPE_INPUT_RELEASED, "I");

	/** btn5 */
	btn5 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn5, 288, 155);
	gt_obj_set_size(btn5, 48, 55);
	gt_btn_set_font_color(btn5, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn5, 24);
	gt_btn_set_font_align(btn5, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn5, "U");
	gt_btn_set_font_family_en(btn5, 41);
	gt_btn_set_color_background(btn5, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn5, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn5,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn5, 2);
	gt_btn_set_radius(btn5, 4);
    gt_obj_add_event_cb(btn5, Input, GT_EVENT_TYPE_INPUT_RELEASED, "U");

	/** btn6 */
	btn6 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn6, 96, 155);
	gt_obj_set_size(btn6, 48, 55);
	gt_btn_set_font_color(btn6, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn6, 24);
	gt_btn_set_font_align(btn6, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn6, "E");
	gt_btn_set_font_family_en(btn6, 41);
	gt_btn_set_color_background(btn6, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn6, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn6,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn6, 2);
	gt_btn_set_radius(btn6, 4);
    gt_obj_add_event_cb(btn6, Input, GT_EVENT_TYPE_INPUT_RELEASED, "E");

	/** btn7 */
	btn7 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn7, 144, 155);
	gt_obj_set_size(btn7, 48, 55);
	gt_btn_set_font_color(btn7, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn7, 24);
	gt_btn_set_font_align(btn7, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn7, "R");
	gt_btn_set_font_family_en(btn7, 41);
	gt_btn_set_color_background(btn7, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn7, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn7,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn7, 2);
	gt_btn_set_radius(btn7, 4);
    gt_obj_add_event_cb(btn7, Input, GT_EVENT_TYPE_INPUT_RELEASED, "R");

	/** btn8 */
	btn8 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn8, 240, 155);
	gt_obj_set_size(btn8, 48, 55);
	gt_btn_set_font_color(btn8, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn8, 24);
	gt_btn_set_font_align(btn8, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn8, "Y");
	gt_btn_set_font_family_en(btn8, 41);
	gt_btn_set_color_background(btn8, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn8, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn8,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn8, 2);
	gt_btn_set_radius(btn8, 4);
    gt_obj_add_event_cb(btn8, Input, GT_EVENT_TYPE_INPUT_RELEASED, "Y");

	/** btn9 */
	btn9 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn9, 432, 155);
	gt_obj_set_size(btn9, 48, 55);
	gt_btn_set_font_color(btn9, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn9, 24);
	gt_btn_set_font_align(btn9, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn9, "P");
	gt_btn_set_font_family_en(btn9, 41);
	gt_btn_set_color_background(btn9, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn9, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn9,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn9, 2);
	gt_btn_set_radius(btn9, 4);
    gt_obj_add_event_cb(btn9, Input, GT_EVENT_TYPE_INPUT_RELEASED, "P");

	/** btn10 */
	btn10 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn10, 384, 155);
	gt_obj_set_size(btn10, 48, 55);
	gt_btn_set_font_color(btn10, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn10, 24);
	gt_btn_set_font_align(btn10, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn10, "O");
	gt_btn_set_font_family_en(btn10, 41);
	gt_btn_set_color_background(btn10, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn10, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn10,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn10, 2);
	gt_btn_set_radius(btn10, 4);
    gt_obj_add_event_cb(btn10, Input, GT_EVENT_TYPE_INPUT_RELEASED, "O");

	/** input1 */
	input1 = gt_input_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(input1, 200, 50);
	gt_obj_set_size(input1, 180, 50);
	gt_input_set_font_color(input1, gt_color_hex(0x000000));
	gt_input_set_font_size(input1, 24);
	gt_input_set_font_family_cn(input1, 11);
	gt_input_set_font_family_en(input1, 41);
	gt_input_set_font_family_fl(input1, 53);
	gt_input_set_font_align(input1, GT_ALIGN_LEFT_MID);
	gt_input_set_placeholder(input1, "0");
	gt_input_set_bg_color(input1, gt_color_hex(0xffffff));
	gt_input_set_value(input1,"");

	/** btn11 */
	btn11 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn11, 0, 100);
	gt_obj_set_size(btn11, 48, 55);
	gt_btn_set_font_color(btn11, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn11, 24);
	gt_btn_set_font_align(btn11, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn11, "0");
	gt_btn_set_font_family_en(btn11, 41);
	gt_btn_set_color_background(btn11, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn11, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn11,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn11, 2);
	gt_btn_set_radius(btn11, 4);
	gt_obj_add_event_cb(btn11, Input, GT_EVENT_TYPE_INPUT_RELEASED, "0");


	/** btn12 */
	btn12 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn12, 288, 100);
	gt_obj_set_size(btn12, 48, 55);
	gt_btn_set_font_color(btn12, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn12, 24);
	gt_btn_set_font_align(btn12, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn12, "6");
	gt_btn_set_font_family_en(btn12, 41);
	gt_btn_set_color_background(btn12, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn12, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn12,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn12, 2);
	gt_btn_set_radius(btn12, 4);
    gt_obj_add_event_cb(btn12, Input, GT_EVENT_TYPE_INPUT_RELEASED, "6");

	/** btn13 */
	btn13 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn13, 144, 100);
	gt_obj_set_size(btn13, 48, 55);
	gt_btn_set_font_color(btn13, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn13, 24);
	gt_btn_set_font_align(btn13, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn13, "3");
	gt_btn_set_font_family_en(btn13, 41);
	gt_btn_set_color_background(btn13, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn13, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn13,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn13, 2);
	gt_btn_set_radius(btn13, 4);
    gt_obj_add_event_cb(btn13, Input, GT_EVENT_TYPE_INPUT_RELEASED, "3");

	/** btn14 */
	btn14 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn14, 240, 100);
	gt_obj_set_size(btn14, 48, 55);
	gt_btn_set_font_color(btn14, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn14, 24);
	gt_btn_set_font_align(btn14, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn14, "5");
	gt_btn_set_font_family_en(btn14, 41);
	gt_btn_set_color_background(btn14, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn14, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn14,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn14, 2);
	gt_btn_set_radius(btn14, 4);
    gt_obj_add_event_cb(btn14, Input, GT_EVENT_TYPE_INPUT_RELEASED, "5");

	/** btn15 */
	btn15 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn15, 336, 100);
	gt_obj_set_size(btn15, 48, 55);
	gt_btn_set_font_color(btn15, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn15, 24);
	gt_btn_set_font_align(btn15, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn15, "7");
	gt_btn_set_font_family_en(btn15, 41);
	gt_btn_set_color_background(btn15, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn15, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn15,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn15, 2);
	gt_btn_set_radius(btn15, 4);
    gt_obj_add_event_cb(btn15, Input, GT_EVENT_TYPE_INPUT_RELEASED, "7");

	/** btn16 */
	btn16 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn16, 432, 100);
	gt_obj_set_size(btn16, 48, 55);
	gt_btn_set_font_color(btn16, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn16, 24);
	gt_btn_set_font_align(btn16, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn16, "9");
	gt_btn_set_font_family_en(btn16, 41);
	gt_btn_set_color_background(btn16, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn16, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn16,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn16, 2);
	gt_btn_set_radius(btn16, 4);
    gt_obj_add_event_cb(btn16, Input, GT_EVENT_TYPE_INPUT_RELEASED, "9");

	/** btn17 */
	btn17 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn17, 96, 100);
	gt_obj_set_size(btn17, 48, 55);
	gt_btn_set_font_color(btn17, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn17, 24);
	gt_btn_set_font_align(btn17, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn17, "2");
	gt_btn_set_font_family_en(btn17, 41);
	gt_btn_set_color_background(btn17, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn17, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn17,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn17, 2);
	gt_btn_set_radius(btn17, 4);
    gt_obj_add_event_cb(btn17, Input, GT_EVENT_TYPE_INPUT_RELEASED, "2");

	/** btn18 */
	btn18 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn18, 48, 100);
	gt_obj_set_size(btn18, 48, 55);
	gt_btn_set_font_color(btn18, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn18, 24);
	gt_btn_set_font_align(btn18, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn18, "1");
	gt_btn_set_font_family_en(btn18, 41);
	gt_btn_set_color_background(btn18, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn18, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn18,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn18, 2);
	gt_btn_set_radius(btn18, 4);
    gt_obj_add_event_cb(btn18, Input, GT_EVENT_TYPE_INPUT_RELEASED, "1");

	/** btn19 */
	btn19 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn19, 192, 100);
	gt_obj_set_size(btn19, 48, 55);
	gt_btn_set_font_color(btn19, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn19, 24);
	gt_btn_set_font_align(btn19, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn19, "4");
	gt_btn_set_font_family_en(btn19, 41);
	gt_btn_set_color_background(btn19, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn19, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn19,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn19, 2);
	gt_btn_set_radius(btn19, 4);
    gt_obj_add_event_cb(btn19, Input, GT_EVENT_TYPE_INPUT_RELEASED, "4");

	/** btn20 */
	btn20 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn20, 384, 100);
	gt_obj_set_size(btn20, 48, 55);
	gt_btn_set_font_color(btn20, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn20, 24);
	gt_btn_set_font_align(btn20, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn20, "8");
	gt_btn_set_font_family_en(btn20, 41);
	gt_btn_set_color_background(btn20, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn20, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn20,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn20, 2);
	gt_btn_set_radius(btn20, 4);
    gt_obj_add_event_cb(btn20, Input, GT_EVENT_TYPE_INPUT_RELEASED, "8");

	/** btn21 */
	btn21 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn21, 81, 210);
	gt_obj_set_size(btn21, 48, 55);
	gt_btn_set_font_color(btn21, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn21, 24);
	gt_btn_set_font_align(btn21, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn21, "S");
	gt_btn_set_font_family_en(btn21, 41);
	gt_btn_set_color_background(btn21, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn21, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn21,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn21, 2);
	gt_btn_set_radius(btn21, 4);
    gt_obj_add_event_cb(btn21, Input, GT_EVENT_TYPE_INPUT_RELEASED, "S");

	/** btn22 */
	btn22 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn22, 33, 210);
	gt_obj_set_size(btn22, 48, 55);
	gt_btn_set_font_color(btn22, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn22, 24);
	gt_btn_set_font_align(btn22, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn22, "A");
	gt_btn_set_font_family_en(btn22, 41);
	gt_btn_set_color_background(btn22, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn22, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn22,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn22, 2);
	gt_btn_set_radius(btn22, 4);
    gt_obj_add_event_cb(btn22, Input, GT_EVENT_TYPE_INPUT_RELEASED, "A");

	/** btn23 */
	btn23 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn23, 129, 210);
	gt_obj_set_size(btn23, 48, 55);
	gt_btn_set_font_color(btn23, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn23, 24);
	gt_btn_set_font_align(btn23, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn23, "D");
	gt_btn_set_font_family_en(btn23, 41);
	gt_btn_set_color_background(btn23, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn23, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn23,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn23, 2);
	gt_btn_set_radius(btn23, 4);
    gt_obj_add_event_cb(btn23, Input, GT_EVENT_TYPE_INPUT_RELEASED, "D");

	/** btn24 */
	btn24 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn24, 177, 210);
	gt_obj_set_size(btn24, 48, 55);
	gt_btn_set_font_color(btn24, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn24, 24);
	gt_btn_set_font_align(btn24, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn24, "F");
	gt_btn_set_font_family_en(btn24, 41);
	gt_btn_set_color_background(btn24, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn24, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn24,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn24, 2);
	gt_btn_set_radius(btn24, 4);
    gt_obj_add_event_cb(btn24, Input, GT_EVENT_TYPE_INPUT_RELEASED, "F");

	/** btn25 */
	btn25 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn25, 225, 210);
	gt_obj_set_size(btn25, 48, 55);
	gt_btn_set_font_color(btn25, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn25, 24);
	gt_btn_set_font_align(btn25, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn25, "G");
	gt_btn_set_font_family_en(btn25, 41);
	gt_btn_set_color_background(btn25, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn25, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn25,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn25, 2);
	gt_btn_set_radius(btn25, 4);
    gt_obj_add_event_cb(btn25, Input, GT_EVENT_TYPE_INPUT_RELEASED, "G");

	/** btn26 */
	btn26 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn26, 369, 210);
	gt_obj_set_size(btn26, 48, 55);
	gt_btn_set_font_color(btn26, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn26, 24);
	gt_btn_set_font_family_en(btn26, 41);
	gt_btn_set_font_align(btn26, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn26, "K");
	gt_btn_set_color_background(btn26, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn26, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn26,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn26, 2);
	gt_btn_set_radius(btn26, 4);
    gt_obj_add_event_cb(btn26, Input, GT_EVENT_TYPE_INPUT_RELEASED, "K");

	/** btn27 */
	btn27 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn27, 321, 210);
	gt_obj_set_size(btn27, 48, 55);
	gt_btn_set_font_color(btn27, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn27, 24);
	gt_btn_set_font_family_en(btn27, 41);
	gt_btn_set_font_align(btn27, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn27, "J");
	gt_btn_set_color_background(btn27, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn27, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn27,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn27, 2);
	gt_btn_set_radius(btn27, 4);
    gt_obj_add_event_cb(btn27, Input, GT_EVENT_TYPE_INPUT_RELEASED, "J");

	/** btn28 */
	btn28 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn28, 273, 210);
	gt_obj_set_size(btn28, 48, 55);
	gt_btn_set_font_color(btn28, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn28, 24);
	gt_btn_set_font_family_en(btn28, 41);
	gt_btn_set_font_align(btn28, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn28, "H");
	gt_btn_set_color_background(btn28, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn28, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn28,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn28, 2);
	gt_btn_set_radius(btn28, 4);
    gt_obj_add_event_cb(btn28, Input, GT_EVENT_TYPE_INPUT_RELEASED, "H");

	/** btn29 */
	btn29 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn29, 417, 210);
	gt_obj_set_size(btn29, 48, 55);
	gt_btn_set_font_color(btn29, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn29, 24);
	gt_btn_set_font_family_en(btn29, 41);
	gt_btn_set_font_align(btn29, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn29, "L");
	gt_btn_set_color_background(btn29, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn29, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn29,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn29, 2);
	gt_btn_set_radius(btn29, 4);
    gt_obj_add_event_cb(btn29, Input, GT_EVENT_TYPE_INPUT_RELEASED, "L");

	/** btn30 */
	btn30 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn30, 72, 265);
	gt_obj_set_size(btn30, 48, 55);
	gt_btn_set_font_color(btn30, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn30, 24);
	gt_btn_set_font_family_en(btn30, 41);
	gt_btn_set_font_align(btn30, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn30, "Z");
	gt_btn_set_color_background(btn30, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn30, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn30,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn30, 2);
	gt_btn_set_radius(btn30, 4);
    gt_obj_add_event_cb(btn30, Input, GT_EVENT_TYPE_INPUT_RELEASED, "Z");

	/** btn31 */
	btn31 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn31, 120, 265);
	gt_obj_set_size(btn31, 48, 55);
	gt_btn_set_font_color(btn31, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn31, 24);
	gt_btn_set_font_family_en(btn31, 41);
	gt_btn_set_font_align(btn31, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn31, "X");
	gt_btn_set_color_background(btn31, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn31, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn31,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn31, 2);
	gt_btn_set_radius(btn31, 4);
    gt_obj_add_event_cb(btn31, Input, GT_EVENT_TYPE_INPUT_RELEASED, "X");

	/** btn32 */
	btn32 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn32, 216, 265);
	gt_obj_set_size(btn32, 48, 55);
	gt_btn_set_font_color(btn32, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn32, 24);
	gt_btn_set_font_family_en(btn32, 41);
	gt_btn_set_font_align(btn32, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn32, "V");
	gt_btn_set_color_background(btn32, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn32, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn32,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn32, 2);
	gt_btn_set_radius(btn32, 4);
    gt_obj_add_event_cb(btn32, Input, GT_EVENT_TYPE_INPUT_RELEASED, "V");

	/** btn33 */
	btn33 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn33, 264, 265);
	gt_obj_set_size(btn33, 48, 55);
	gt_btn_set_font_color(btn33, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn33, 24);
	gt_btn_set_font_family_en(btn33, 41);
	gt_btn_set_font_align(btn33, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn33, "B");
	gt_btn_set_color_background(btn33, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn33, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn33,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn33, 2);
	gt_btn_set_radius(btn33, 4);
    gt_obj_add_event_cb(btn33, Input, GT_EVENT_TYPE_INPUT_RELEASED, "B");

	/** btn34 */
	btn34 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn34, 360, 265);
	gt_obj_set_size(btn34, 48, 55);
	gt_btn_set_font_color(btn34, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn34, 24);
	gt_btn_set_font_family_en(btn34, 41);
	gt_btn_set_font_align(btn34, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn34, "M");
	gt_btn_set_color_background(btn34, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn34, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn34,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn34, 2);
	gt_btn_set_radius(btn34, 4);
    gt_obj_add_event_cb(btn34, Input, GT_EVENT_TYPE_INPUT_RELEASED, "M");

	/** btn35 */
	btn35 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn35, 168, 265);
	gt_obj_set_size(btn35, 48, 55);
	gt_btn_set_font_color(btn35, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn35, 24);
	gt_btn_set_font_family_en(btn35, 41);
	gt_btn_set_font_align(btn35, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn35, "C");
	gt_btn_set_color_background(btn35, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn35, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn35,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn35, 2);
	gt_btn_set_radius(btn35, 4);
    gt_obj_add_event_cb(btn35, Input, GT_EVENT_TYPE_INPUT_RELEASED, "C");

	/** btn36 */
	btn36 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn36, 312, 265);
	gt_obj_set_size(btn36, 48, 55);
	gt_btn_set_font_color(btn36, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn36, 24);
	gt_btn_set_font_family_en(btn36, 41);
	gt_btn_set_font_align(btn36, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn36, "N");
	gt_btn_set_color_background(btn36, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn36, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn36,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn36, 2);
	gt_btn_set_radius(btn36, 4);
    gt_obj_add_event_cb(btn36, Input, GT_EVENT_TYPE_INPUT_RELEASED, "N");

	/** btn37 */
	btn37 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn37, 370, 50);
	gt_obj_set_size(btn37, 110, 50);
	gt_btn_set_font_color(btn37, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn37, 24);
	gt_btn_set_font_family_en(btn37, 41);
	gt_btn_set_font_align(btn37, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn37, "OK");
	gt_btn_set_color_background(btn37, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn37, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn37,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn37, 2);
	gt_btn_set_radius(btn37, 4);
    gt_obj_add_event_cb(btn37, Confirm, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn38 */
	btn38 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn38, 0, 265);
	gt_obj_set_size(btn38, 72, 55);
	gt_btn_set_font_color(btn38, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn38, 24);
	gt_btn_set_font_family_en(btn38, 41);
	gt_btn_set_font_align(btn38, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn38, "Back");
	gt_btn_set_color_background(btn38, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn38, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn38,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn38, 2);
	gt_btn_set_radius(btn38, 4);
   gt_obj_add_event_cb(btn38, Back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn39 */
	btn39 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn39, 408, 265);
	gt_obj_set_size(btn39, 72, 55);
	gt_btn_set_font_color(btn39, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn39, 24);
	gt_btn_set_font_family_en(btn39, 41);
	gt_btn_set_font_align(btn39, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn39, "<--");
	gt_btn_set_color_background(btn39, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn39, gt_color_hex(0x808080));
	gt_btn_set_color_border(btn39,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn39, 2);
	gt_btn_set_radius(btn39, 4);
    gt_obj_add_event_cb(btn39, DeleteOne, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	
	/*对话框外框*/
	/** rect8 */
	rect8 = gt_rect_create(Screen_KeyBoard_Soft);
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
	lab3 = gt_label_create(Screen_KeyBoard_Soft);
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
	/** btn40 */
	btn40 = gt_btn_create(Screen_KeyBoard_Soft);
	gt_obj_set_pos(btn40, 260, 195);
	gt_obj_set_size(btn40, 80, 45);
	gt_btn_set_font_color(btn40, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn40, 24);
	gt_btn_set_font_family_cn(btn40, 11);
	gt_btn_set_font_family_en(btn40, 41);
	gt_btn_set_font_family_fl(btn40, 53);
	gt_btn_set_font_align(btn40, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn40, "OK");
	gt_btn_set_color_background(btn40, gt_color_hex(0x0080ff));
	gt_btn_set_color_pressed(btn40, gt_color_hex(0x00a8ff));
	// gt_btn_set_color_border(btn6, gt_color_hex(0x228B22));
	// gt_btn_set_border_width(btn6, 4);
	gt_btn_set_radius(btn40, 4);
	gt_obj_add_event_cb(btn40, OK, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	gt_obj_set_visible(btn40,GT_INVISIBLE);


	return Screen_KeyBoard_Soft;
}

