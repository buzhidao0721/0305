#include "ui.h"
#include "library_infusion.h"

/** DeleteBrand */
gt_obj_st * DeleteBrand = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * rect8 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * lab12 = NULL;
static gt_obj_st * lab13 = NULL;
static gt_obj_st * dialog2 = NULL;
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


static void showpage(unsigned int Surplus)  //用来帮助显示最后一页
{
	switch(Surplus)
	{
		case 1:
			gt_obj_set_visible(btn2,GT_INVISIBLE);
			//gt_obj_set_visible(rect3,GT_INVISIBLE);
		case 2:
			gt_obj_set_visible(btn3,GT_INVISIBLE);
			//gt_obj_set_visible(rect4,GT_INVISIBLE);
		case 3:
			gt_obj_set_visible(btn4,GT_INVISIBLE);
			//gt_obj_set_visible(rect5,GT_INVISIBLE);
		case 4:
			gt_obj_set_visible(btn5,GT_INVISIBLE);
			//gt_obj_set_visible(rect6,GT_INVISIBLE);
		case 5:
			gt_obj_set_visible(btn6,GT_INVISIBLE);
			//gt_obj_set_visible(rect7,GT_INVISIBLE);
			break;
		case 0:
			gt_obj_set_visible(btn1,GT_VISIBLE);
			gt_obj_set_visible(btn2,GT_VISIBLE);
			gt_obj_set_visible(btn3,GT_VISIBLE);
			gt_obj_set_visible(btn4,GT_VISIBLE);
			gt_obj_set_visible(btn5,GT_VISIBLE);
			gt_obj_set_visible(btn6,GT_VISIBLE);
			// gt_obj_set_visible(rect2,GT_VISIBLE);
			// gt_obj_set_visible(rect3,GT_VISIBLE);
			// gt_obj_set_visible(rect4,GT_VISIBLE);
			// gt_obj_set_visible(rect5,GT_VISIBLE);
			// gt_obj_set_visible(rect6,GT_VISIBLE);
			// gt_obj_set_visible(rect7,GT_VISIBLE);
			break;
	}
}

static const char title[5][4][50]={
	"删除输液器品牌",
    "是否删除此输液器品牌",
	"返回",
	"确认",

	"Delete IV Set Brand",
    "Delete IV Set Brand or not?",
	"Return",
	"Confirm",

	"Eliminar IV Set Marca",
    "Eliminar IV Set marca o no?",
	"Retorno",
	"Confirmar",

	"刪除輸液器品牌",
    "是否刪除此輸液器品牌",
	"返回",
	"確認",

	"Excluir marca do equipo",
    "Excluir marcaequipo ou não?",
	"Retornar",
	"Confirmar"

};

static int sg_maxpage;
static int sg_nowpage;
static int sg_surplus;

uint8_t Brandtemp;


static void img1_0_cb(gt_event_st * e) {

	gt_disp_stack_go_back(1);
}
static void Up(gt_event_st* e){
	char buffer[30];
	if(sg_nowpage>1)
	{
		sg_nowpage--;
		showpage(0);
	}
	else if(sg_nowpage==1)
	{
		showpage(sg_surplus);
		 sg_nowpage=sg_maxpage;
	}
	else if(sg_nowpage==sg_maxpage)
	{
		 sg_nowpage--;
		showpage(0);
	}
	snprintf(buffer,sizeof(buffer),"%d/%d",sg_nowpage,sg_maxpage);
	gt_label_set_text(lab8, buffer);
	fineInfusionNode_six_ById(sg_nowpage*6-4);
	//更新内容
	gt_btn_set_text(btn1, tubename1);
	gt_btn_set_text(btn2, tubename2);
	gt_btn_set_text(btn3, tubename3);
	gt_btn_set_text(btn4, tubename4);
	gt_btn_set_text(btn5, tubename5);
	gt_btn_set_text(btn6, tubename6);
}
void Brandaffirm(gt_event_st * e) {
    char buffer[50];
	/*
		要再乘上页数 来具体表明是哪个输液器品牌
	*/
	Brandtemp= atoi(e->user_data);
	InfusionNode_t* tempnode = fineInfusionNodeByPosit(Brandtemp+6*(sg_nowpage-1)+2);
    //删除内容
	if(SystemSetting.langue==Chinese)
        removeInfusionNodeByName(tempnode->message.ch_name,false);
    else if(SystemSetting.langue==English)
        removeInfusionNodeByName(tempnode->message.en_name,false);
    else if(SystemSetting.langue==Spanish)
        removeInfusionNodeByName(tempnode->message.es_name,false);
    else if(SystemSetting.langue==Chinese2)
        removeInfusionNodeByName(tempnode->message.ch2_name,false);
    else if(SystemSetting.langue==Portuguese)
        removeInfusionNodeByName(tempnode->message.pu_name,false);


    int number=getNowInfusionListNum();
	number=number-2;
    if(number%6==0)   //确定sg_和surplus
	{
		if(number==0)
			sg_maxpage=1;
		else
	    	sg_maxpage=number/6;
	}
	else
		sg_maxpage=number/6+1;

	sg_surplus=number%6;
	if(sg_surplus == 0)
		Up(NULL);
	else
	{
		snprintf(buffer,sizeof(buffer),"%d/%d",sg_nowpage,sg_maxpage);
		gt_label_set_text(lab8, buffer);

		if(sg_nowpage > 1 && sg_nowpage != sg_maxpage)
		{
			showpage(0);
		}
		else if(sg_nowpage == sg_maxpage)
		{
			showpage(sg_surplus);
		}
		else if(sg_nowpage == 1 && sg_nowpage != sg_maxpage)
		{
			showpage(0);
		}

		//usb_print("sg_nowpage = %d\r\n",sg_nowpage);
		//usb_print("sg_maxpage = %d\r\n",sg_maxpage);

		fineInfusionNode_six_ById(sg_nowpage*6-4);
		//更新内容
		gt_btn_set_text(btn1, tubename1);
		gt_btn_set_text(btn2, tubename2);
		gt_btn_set_text(btn3, tubename3);
		gt_btn_set_text(btn4, tubename4);
		gt_btn_set_text(btn5, tubename5);
		gt_btn_set_text(btn6, tubename6);
		gt_obj_set_visible(rect8,GT_INVISIBLE);
		gt_obj_set_visible(lab13,GT_INVISIBLE);
		gt_obj_set_visible(btn11,GT_INVISIBLE);
		gt_obj_set_visible(btn12,GT_INVISIBLE);
	}
	gt_event_send(dialog2,GT_EVENT_TYPE_NOTIFY_CLOSE,"1");
	if(number <1)
		img1_0_cb(NULL);
}


static void back(gt_event_st * e) {
	gt_event_send(dialog2,GT_EVENT_TYPE_NOTIFY_CLOSE,"1");
}

static void Down(gt_event_st* e){
	char buff[30];
	if(sg_nowpage<sg_maxpage-1)  //这个用来控制最后一页显示
	{
		sg_nowpage++;
		showpage(0);
	}
	else if(sg_nowpage==sg_maxpage-1)
	{
		showpage(sg_surplus);
		sg_nowpage++;
	}
	else if(sg_nowpage==sg_maxpage&&sg_nowpage!=1)
	{
		sg_nowpage=1;
		showpage(0);
	}
	else if(sg_nowpage==sg_maxpage&&sg_nowpage==1)
	{
		sg_nowpage=1;
		showpage(sg_surplus);
	}
	snprintf(buff,sizeof(buff),"%d/%d",sg_nowpage,sg_maxpage);
	gt_label_set_text(lab8, buff);
	fineInfusionNode_six_ById(sg_nowpage*6-4);
	//更新内容
	gt_btn_set_text(btn1, tubename1);
	gt_btn_set_text(btn2, tubename2);
	gt_btn_set_text(btn3, tubename3);
	gt_btn_set_text(btn4, tubename4);
	gt_btn_set_text(btn5, tubename5);
	gt_btn_set_text(btn6, tubename6);
}



#if 1

gt_obj_st * _dialog2_init(gt_event_st * e) {


	/** dialog3 */
	dialog2 = gt_dialog_create(false);
	gt_obj_set_pos(dialog2, 120, 90);
	gt_obj_set_size(dialog2, 240, 130);
	gt_dialog_set_bgcolor(dialog2, gt_color_hex(0xffffff));
	gt_dialog_set_border_color(dialog2, gt_color_hex(0xc7c7c7));
	gt_dialog_set_border_width(dialog2, 3);
	gt_dialog_set_border_radius(dialog2, 0);
	//gt_dialog_set_outside_auto_hide(dialog2,true);


	/** btn7 */
	btn7 = gt_btn_create(dialog2);
	gt_obj_set_pos(btn7, 135, 165);
	gt_obj_set_size(btn7, 90, 50);
	gt_btn_set_font_color(btn7, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn7, 24);
	gt_btn_set_font_family_cn(btn7, 11);
	gt_btn_set_font_family_en(btn7, 41);
	gt_btn_set_font_family_fl(btn7, 53);
	gt_btn_set_font_align(btn7, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn7, title[SystemSetting.langue][2]);
	gt_btn_set_color_background(btn7, gt_color_hex(0x0097e6));
	gt_btn_set_color_pressed(btn7, gt_color_hex(0xc0c0c0));
	gt_btn_set_radius(btn7, 4);
	gt_obj_add_event_cb(btn7, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn8 */
	btn8 = gt_btn_create(dialog2);
	gt_obj_set_pos(btn8, 255, 165);
	gt_obj_set_size(btn8, 90, 50);
	gt_btn_set_font_color(btn8, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn8, 24);
	gt_btn_set_font_family_cn(btn8, 11);
	gt_btn_set_font_family_en(btn8, 41);
	gt_btn_set_font_family_fl(btn8, 53);
	gt_btn_set_font_align(btn8, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn8, title[SystemSetting.langue][3]);
	gt_btn_set_color_background(btn8, gt_color_hex(0x0097e6));
	gt_btn_set_color_pressed(btn8, gt_color_hex(0xc0c0c0));
	gt_btn_set_radius(btn8, 4);
	gt_obj_add_event_cb(btn8, Brandaffirm, GT_EVENT_TYPE_INPUT_RELEASED, e->user_data);


	/** lab12 */
	lab12 = gt_label_create(dialog2);
	gt_obj_set_pos(lab12, 120, 115);
	gt_obj_set_size(lab12, 240, 50);
	gt_label_set_font_color(lab12, gt_color_hex(0x000000));
	gt_label_set_font_size(lab12, 24);
	gt_label_set_font_family_cn(lab12, 11);
	gt_label_set_font_family_en(lab12, 41);
	gt_label_set_font_family_fl(lab12, 53);
	gt_label_set_font_align(lab12, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab12, title[SystemSetting.langue][1]);



	gt_dialog_show(dialog2);

	return dialog2;
}

#else

void OK(gt_event_st * e) {

	gt_obj_set_visible(rect8,GT_VISIBLE);
	gt_obj_set_visible(lab13,GT_VISIBLE);
	gt_obj_set_visible(btn11,GT_VISIBLE);
	gt_obj_set_visible(btn12,GT_VISIBLE);
	gt_obj_add_event_cb(btn11, Brandaffirm, GT_EVENT_TYPE_INPUT_RELEASED, e->user_data);
}

void BACK(gt_event_st * e) {

	gt_obj_set_visible(rect8,GT_INVISIBLE);
	gt_obj_set_visible(lab13,GT_INVISIBLE);
	gt_obj_set_visible(btn11,GT_INVISIBLE);
	gt_obj_set_visible(btn12,GT_INVISIBLE);
}

#endif

gt_obj_st * gt_init_DeleteBrand(void)
{
	int number=getNowInfusionListNum();
	number=number-2;
	char buff[50];


	if(number%6==0)   //确定sg_和surplus
	{
		if(number==0)
			sg_maxpage=1;
	sg_maxpage=number/6;
	}
	else
		sg_maxpage=number/6+1;

	sg_surplus=number%6;
	sg_nowpage = 1;

	InfusionNode_t* tempnode = fineInfusionNodeByPosit(3);
	InfusionNodelangue(tubename1,tempnode);

	tempnode=fineInfusionNodeByPosit(4);
	InfusionNodelangue(tubename2,tempnode);

	tempnode=fineInfusionNodeByPosit(5);
	InfusionNodelangue(tubename3,tempnode);

	tempnode=fineInfusionNodeByPosit(6);
	InfusionNodelangue(tubename4,tempnode);

	tempnode=fineInfusionNodeByPosit(7);
	InfusionNodelangue(tubename5,tempnode);

	tempnode=fineInfusionNodeByPosit(8);
	InfusionNodelangue(tubename6,tempnode);


	DeleteBrand =  gt_obj_create(NULL);
	my_set_obj_title(DeleteBrand,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(DeleteBrand, gt_color_hex(0x000000));
	img1 = NULL;
	rect8 = NULL;
	lab8 = NULL;
	lab12 = NULL;
	lab13 = NULL;
	dialog2 = NULL;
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

	#if 0
	gt_obj_add_event_cb(DeleteBrand,one_sec_time,MY_ONE_SECONDS_TIME,NULL);
	#endif

	#if 1

	/** btn1 */
	btn1 = gt_btn_create(DeleteBrand);
	gt_obj_set_pos(btn1, 10, 61);
	gt_obj_set_size(btn1, 226, 60);
	gt_btn_set_font_color(btn1, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn1, 32);
	gt_btn_set_font_family_cn(btn1, 12);
	gt_btn_set_font_family_en(btn1, 43);
	gt_btn_set_font_family_fl(btn1, 54);
	gt_btn_set_font_align(btn1, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn1, tubename1);
	gt_btn_set_color_background(btn1, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn1, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn1,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn1,2);
	gt_btn_set_radius(btn1, 4);
	gt_obj_add_event_cb(btn1, _dialog2_init, GT_EVENT_TYPE_INPUT_RELEASED, "1");
	//gt_obj_add_event_cb(btn1, EnterSpeedMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(DeleteBrand);
	gt_obj_set_pos(btn2, 240, 61);
	gt_obj_set_size(btn2, 226, 60);
	gt_btn_set_font_color(btn2, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn2, 32);
	gt_btn_set_font_family_cn(btn2, 12);
	gt_btn_set_font_family_en(btn2, 43);
	gt_btn_set_font_family_fl(btn2, 54);
	gt_btn_set_font_align(btn2, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn2,tubename2);
	gt_btn_set_color_background(btn2, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn2, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn2,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn2,2);
	gt_btn_set_radius(btn2, 4);
	gt_obj_add_event_cb(btn2, _dialog2_init, GT_EVENT_TYPE_INPUT_RELEASED, "2");
	//gt_obj_add_event_cb(btn2, EnterTimeMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn3 */
	btn3 = gt_btn_create(DeleteBrand);
	gt_obj_set_pos(btn3, 10, 125);
	gt_obj_set_size(btn3, 226, 60);
	gt_btn_set_font_color(btn3, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn3, 32);
	gt_btn_set_font_family_cn(btn3, 12);
	gt_btn_set_font_family_en(btn3, 43);
	gt_btn_set_font_family_fl(btn3, 54);
	gt_btn_set_font_align(btn3, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn3, tubename3);
	gt_btn_set_color_background(btn3, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn3, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn3,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn3,2);
	gt_btn_set_radius(btn3, 4);
	gt_obj_add_event_cb(btn3, _dialog2_init, GT_EVENT_TYPE_INPUT_RELEASED, "3");
	//gt_obj_add_event_cb(btn3, EnterBWMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn4 */
	btn4 = gt_btn_create(DeleteBrand);
	gt_obj_set_pos(btn4, 240, 125);
	gt_obj_set_size(btn4, 226, 60);
	gt_btn_set_font_color(btn4, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn4, 32);
	gt_btn_set_font_family_cn(btn4, 12);
	gt_btn_set_font_family_en(btn4, 43);
	gt_btn_set_font_family_fl(btn4, 54);
	gt_btn_set_font_align(btn4, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn4, tubename4);
	gt_btn_set_color_background(btn4, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn4, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn4,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn4,2);
	gt_btn_set_radius(btn4, 4);
	gt_obj_add_event_cb(btn4, _dialog2_init, GT_EVENT_TYPE_INPUT_RELEASED, "4");
	//gt_obj_add_event_cb(btn4, EnterSquenceMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn5 */
	btn5 = gt_btn_create(DeleteBrand);
	gt_obj_set_pos(btn5, 10, 189);
	gt_obj_set_size(btn5, 226, 60);
	gt_btn_set_font_color(btn5, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn5, 32);
	gt_btn_set_font_family_cn(btn5, 12);
	gt_btn_set_font_family_en(btn5, 43);
	gt_btn_set_font_family_fl(btn5, 54);
	gt_btn_set_font_align(btn5, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn5, tubename5);
	gt_btn_set_color_background(btn5, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn5, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn5,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn5,2);
	gt_btn_set_radius(btn5, 4);
	gt_obj_add_event_cb(btn5, _dialog2_init, GT_EVENT_TYPE_INPUT_RELEASED, "5");
	//gt_obj_add_event_cb(btn5, EnterDripMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn6 */
	btn6 = gt_btn_create(DeleteBrand);
	gt_obj_set_pos(btn6, 240, 189);
	gt_obj_set_size(btn6, 226, 60);
	gt_btn_set_font_color(btn6, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn6, 32);
	gt_btn_set_font_family_cn(btn6, 12);
	gt_btn_set_font_family_en(btn6, 43);
	gt_btn_set_font_family_fl(btn6, 54);
	gt_btn_set_font_align(btn6, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn6, tubename6);
	gt_btn_set_color_background(btn6, gt_color_hex(0x323334));
	gt_btn_set_color_pressed(btn6, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn6,gt_color_hex(0xffffff));
	gt_btn_set_border_width(btn6,2);
	gt_btn_set_radius(btn6, 4);
	gt_obj_add_event_cb(btn6, _dialog2_init, GT_EVENT_TYPE_INPUT_RELEASED, "6");
	//gt_obj_add_event_cb(btn6, EnterDrugLibrary, GT_EVENT_TYPE_INPUT_RELEASED, NULL);




	#else
	/** img1 */
	img1 = gt_img_create(DeleteBrand);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 75, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** lab2 */
	lab2 = gt_label_create(DeleteBrand);
	gt_obj_set_pos(lab2, 75, 65);
	gt_obj_set_size(lab2, 135, 60);
	gt_label_set_font_color(lab2, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab2, 24);
	gt_label_set_font_family_cn(lab2, 20);
	gt_label_set_font_family_en(lab2, 33);
	gt_label_set_font_family_fl(lab2, 50);
	gt_label_set_font_align(lab2, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab2, tubename1);


	/** lab3 */
	lab3 = gt_label_create(DeleteBrand);
	gt_obj_set_pos(lab3, 230, 65);
	gt_obj_set_size(lab3, 135, 60);
	gt_label_set_font_color(lab3, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab3, 24);
	gt_label_set_font_family_cn(lab3, 20);
	gt_label_set_font_family_en(lab3, 33);
	gt_label_set_font_family_fl(lab3, 50);
	gt_label_set_font_align(lab3, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab3, tubename2);


	/** lab4 */
	lab4 = gt_label_create(DeleteBrand);
	gt_obj_set_pos(lab4, 75, 145);
	gt_obj_set_size(lab4, 135, 60);
	gt_label_set_font_color(lab4, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab4, 24);
	gt_label_set_font_family_cn(lab4, 20);
	gt_label_set_font_family_en(lab4, 33);
	gt_label_set_font_family_fl(lab4, 50);
	gt_label_set_font_align(lab4, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab4, tubename3);


	/** lab5 */
	lab5 = gt_label_create(DeleteBrand);
	gt_obj_set_pos(lab5, 230, 145);
	gt_obj_set_size(lab5, 135, 60);
	gt_label_set_font_color(lab5, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab5, 24);
	gt_label_set_font_family_cn(lab5, 20);
	gt_label_set_font_family_en(lab5, 33);
	gt_label_set_font_family_fl(lab5, 50);
	gt_label_set_font_align(lab5, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab5, tubename4);


	/** lab6 */
	lab6 = gt_label_create(DeleteBrand);
	gt_obj_set_pos(lab6, 75, 225);
	gt_obj_set_size(lab6, 135, 60);
	gt_label_set_font_color(lab6, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab6, 24);
	gt_label_set_font_family_cn(lab6, 20);
	gt_label_set_font_family_en(lab6, 33);
	gt_label_set_font_family_fl(lab6, 50);
	gt_label_set_font_align(lab6, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab6, tubename5);


	/** lab7 */
	lab7 = gt_label_create(DeleteBrand);
	gt_obj_set_pos(lab7, 230, 225);
	gt_obj_set_size(lab7, 135, 60);
	gt_label_set_font_color(lab7, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab7, 24);
	gt_label_set_font_family_cn(lab7, 20);
	gt_label_set_font_family_en(lab7, 33);
	gt_label_set_font_family_fl(lab7, 50);
	gt_label_set_font_align(lab7, GT_ALIGN_CENTER_MID);
	gt_label_set_text(lab7, tubename6);


	/** rect2 */
	rect2 = gt_rect_create(DeleteBrand);
	gt_obj_set_pos(rect2, 75, 65);
	gt_obj_set_size(rect2, 135, 60);
	gt_obj_set_opa(rect2, GT_OPA_50);
	gt_rect_set_radius(rect2, 0);
	gt_rect_set_bg_color(rect2, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect2, gt_color_hex(0x778899));
	gt_rect_set_fill(rect2, 1);
	gt_rect_set_border(rect2, 4);
	gt_obj_add_event_cb(rect2, _dialog2_init, GT_EVENT_TYPE_INPUT_RELEASED, "1");



	/** rect3 */
	rect3 = gt_rect_create(DeleteBrand);
	gt_obj_set_pos(rect3, 230, 65);
	gt_obj_set_size(rect3, 135, 60);
	gt_obj_set_opa(rect3, GT_OPA_50);
	gt_rect_set_radius(rect3, 0);
	gt_rect_set_bg_color(rect3, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect3, gt_color_hex(0x778899));
	gt_rect_set_fill(rect3, 1);
	gt_rect_set_border(rect3, 4);
	gt_obj_add_event_cb(rect3, _dialog2_init, GT_EVENT_TYPE_INPUT_RELEASED, "2");



	/** rect4 */
	rect4 = gt_rect_create(DeleteBrand);
	gt_obj_set_pos(rect4, 75, 145);
	gt_obj_set_size(rect4, 135, 60);
	gt_obj_set_opa(rect4, GT_OPA_50);
	gt_rect_set_radius(rect4, 0);
	gt_rect_set_bg_color(rect4, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect4, gt_color_hex(0x778899));
	gt_rect_set_fill(rect4, 1);
	gt_rect_set_border(rect4, 4);
	gt_obj_add_event_cb(rect4, _dialog2_init, GT_EVENT_TYPE_INPUT_RELEASED, "3");



	/** rect5 */
	rect5 = gt_rect_create(DeleteBrand);
	gt_obj_set_pos(rect5, 230, 145);
	gt_obj_set_size(rect5, 135, 60);
	gt_obj_set_opa(rect5, GT_OPA_50);
	gt_rect_set_radius(rect5, 0);
	gt_rect_set_bg_color(rect5, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect5, gt_color_hex(0x778899));
	gt_rect_set_fill(rect5, 1);
	gt_rect_set_border(rect5, 4);
	gt_obj_add_event_cb(rect5, _dialog2_init, GT_EVENT_TYPE_INPUT_RELEASED, "4");



	/** rect6 */
	rect6 = gt_rect_create(DeleteBrand);
	gt_obj_set_pos(rect6, 75, 225);
	gt_obj_set_size(rect6, 135, 60);
	gt_obj_set_opa(rect6, GT_OPA_50);
	gt_rect_set_radius(rect6, 0);
	gt_rect_set_bg_color(rect6, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect6, gt_color_hex(0x778899));
	gt_rect_set_fill(rect6, 1);
	gt_rect_set_border(rect6, 4);
	gt_obj_add_event_cb(rect6, _dialog2_init, GT_EVENT_TYPE_INPUT_RELEASED, "5");



	/** rect7 */
	rect7 = gt_rect_create(DeleteBrand);
	gt_obj_set_pos(rect7, 230, 225);
	gt_obj_set_size(rect7, 135, 60);
	gt_obj_set_opa(rect7, GT_OPA_50);
	gt_rect_set_radius(rect7, 0);
	gt_rect_set_bg_color(rect7, gt_color_hex(0xffffff));
	gt_rect_set_color_border(rect7, gt_color_hex(0x778899));
	gt_rect_set_fill(rect7, 1);
	gt_rect_set_border(rect7, 4);
	gt_obj_add_event_cb(rect7, _dialog2_init, GT_EVENT_TYPE_INPUT_RELEASED, "6");

	#endif

	/** img1 */
	img1 = gt_img_create(DeleteBrand);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 75, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, img1_0_cb, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

#if 0

	/** svg1 */
	svg1 = gt_img_create(DeleteBrand);
	gt_obj_set_pos(svg1, 140, 255);
	gt_obj_set_size(svg1, 65, 65);
	gt_img_set_src(svg1, "f:img_down_65x65.png");
	gt_obj_add_event_cb(svg1, Down, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** svg2 */
	svg2 = gt_img_create(DeleteBrand);
	gt_obj_set_pos(svg2, 360, 255);
	gt_obj_set_size(svg2, 65, 65);
	gt_img_set_src(svg2, "f:img_up_65x65.png");
	gt_obj_add_event_cb(svg2, Up, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

#else

/** btn9 */
	btn9 = gt_btn_create(DeleteBrand);
	gt_obj_set_pos(btn9, 140, 255);
	gt_obj_set_size(btn9, 65, 65);
	gt_btn_set_font_color(btn9, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn9, 32);
	gt_btn_set_font_family_cn(btn9, 12);
	gt_btn_set_font_family_en(btn9, 43);
	gt_btn_set_font_family_fl(btn9, 54);
	gt_btn_set_font_align(btn9, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn9, "↑");
	gt_btn_set_color_background(btn9, gt_color_hex(0x000000));
	gt_btn_set_color_pressed(btn9, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn9,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn9, 45);
	gt_btn_set_border_width(btn9,4);
	gt_obj_add_event_cb(btn9, Up, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn10 */
	btn10 = gt_btn_create(DeleteBrand);
	gt_obj_set_pos(btn10, 360, 255);
	gt_obj_set_size(btn10, 65, 65);
	gt_btn_set_font_color(btn10, gt_color_hex(0xffffff));
	gt_btn_set_font_size(btn10, 32);
	gt_btn_set_font_family_cn(btn10, 12);
	gt_btn_set_font_family_en(btn10, 43);
	gt_btn_set_font_family_fl(btn10, 54);
	gt_btn_set_font_align(btn10, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn10, "↓");
	gt_btn_set_color_background(btn10, gt_color_hex(0x000000));
	gt_btn_set_color_pressed(btn10, gt_color_hex(0x00a8ff));
	gt_btn_set_color_border(btn10,gt_color_hex(0xffffff));
	gt_btn_set_radius(btn10, 45);
	gt_btn_set_border_width(btn10,4);
	gt_obj_add_event_cb(btn10, Down, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	#endif

	/** lab8 */
	lab8 = gt_label_create(DeleteBrand);
	gt_obj_set_pos(lab8, 250, 270);
	gt_obj_set_size(lab8, 76, 24);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 24);
	gt_label_set_font_family_en(lab8, 41);
	gt_label_set_font_family_cn(lab8, 11);
	gt_label_set_font_family_fl(lab8, 53);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	snprintf(buff,sizeof(buff),"1/%d",sg_maxpage);
	gt_label_set_text(lab8, buff);

	if(sg_maxpage == 1)
	{
		showpage(sg_surplus);
	}
	else
	{
		showpage(0);
	}

	#if 0
	/*对话框外框*/
	/** rect8 */
	rect8 = gt_rect_create(DeleteBrand);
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
	/** lab13 */
	lab13 = gt_label_create(DeleteBrand);
	gt_obj_set_pos(lab13, 130, 110);
	gt_obj_set_size(lab13, 200, 120);
	gt_label_set_font_color(lab13, gt_color_hex(0x000000));
	gt_label_set_text(lab13, title[SystemSetting.langue][1]);
	gt_label_set_font_size(lab13, 24);
	gt_label_set_font_family_en(lab13, 41);
	gt_label_set_font_family_cn(lab13, 11);
	gt_label_set_font_family_fl(lab13, 53);
	gt_label_set_font_align(lab13, GT_ALIGN_CENTER_MID);
	gt_obj_set_visible(lab13,GT_INVISIBLE);

	/*对话框确认按键*/
	/** btn11 */
	btn11 = gt_btn_create(DeleteBrand);
	gt_obj_set_pos(btn11, 260, 195);
	gt_obj_set_size(btn11, 80, 45);
	gt_btn_set_font_color(btn11, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn11, 24);
	gt_btn_set_font_family_cn(btn11, 11);
	gt_btn_set_font_family_en(btn11, 41);
	gt_btn_set_font_family_fl(btn11, 53);
	gt_btn_set_font_align(btn11, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn11, title[SystemSetting.langue][3]);
	gt_btn_set_color_background(btn11, gt_color_hex(0x0080ff));
	gt_btn_set_color_pressed(btn11, gt_color_hex(0x00a8ff));
	// gt_btn_set_color_border(btn11, gt_color_hex(0x228B22));
	// gt_btn_set_border_width(btn11, 4);
	gt_btn_set_radius(btn11, 4);
	gt_obj_add_event_cb(btn11, Brandaffirm, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	gt_obj_set_visible(btn11,GT_INVISIBLE);

	/*对话框确认按键*/
	/** btn12 */
	btn12 = gt_btn_create(DeleteBrand);
	gt_obj_set_pos(btn12, 140, 195);
	gt_obj_set_size(btn12, 80, 45);
	gt_btn_set_font_color(btn12, gt_color_hex(0x000000));
	gt_btn_set_font_size(btn12, 24);
	gt_btn_set_font_family_cn(btn12, 11);
	gt_btn_set_font_family_en(btn12, 41);
	gt_btn_set_font_family_fl(btn12, 53);
	gt_btn_set_font_align(btn12, GT_ALIGN_CENTER_MID);
	gt_btn_set_text(btn12, title[SystemSetting.langue][2]);
	gt_btn_set_color_background(btn12, gt_color_hex(0x0080ff));
	gt_btn_set_color_pressed(btn12, gt_color_hex(0x00a8ff));
	// gt_btn_set_color_border(btn12, gt_color_hex(0x228B22));
	// gt_btn_set_border_width(btn12, 4);
	gt_btn_set_radius(btn12, 4);
	gt_obj_add_event_cb(btn12, BACK, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	gt_obj_set_visible(btn12,GT_INVISIBLE);

	#endif

	return DeleteBrand;
}

