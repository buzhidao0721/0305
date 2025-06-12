#include "ui.h"
#include "infusion.h"



static const char title[5][2][50]={
	"输液器选择",
	"设定品牌名",

	"Select IV Set Brand",
	"Set IV Set Brand Name",

	"Seleccionar IV Set Marca",
	"Ajuste la marca de IV set ",

	"輸液器選擇",
	"設定品牌名",

	"Selecionar marca de equipo",
	"Selecionar marca de equipo"

};

static int sg_maxpage;
static int sg_nowpage;
static int sg_surplus;

static int RecData = 0 ;
static char buffer[30];


/** BrandChoice2 */
gt_obj_st * BrandChoice2 = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * img1 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * btn7 = NULL;
static gt_obj_st * btn8 = NULL;
int BrandSerialNumber;

static void showpage(unsigned int Surplus)  //用来帮助显示最后一页
{
	switch(Surplus)
	{
		case 1:
			gt_obj_set_visible(btn2,GT_INVISIBLE);
			// gt_obj_set_visible(rect3,GT_INVISIBLE);
		case 2:
			gt_obj_set_visible(btn3,GT_INVISIBLE);
			// gt_obj_set_visible(rect4,GT_INVISIBLE);
		case 3:
			gt_obj_set_visible(btn4,GT_INVISIBLE);
			// gt_obj_set_visible(rect5,GT_INVISIBLE);
		case 4:
			gt_obj_set_visible(btn5,GT_INVISIBLE);
			// gt_obj_set_visible(rect6,GT_INVISIBLE);
		case 5:
			gt_obj_set_visible(btn6,GT_INVISIBLE);
			// gt_obj_set_visible(rect7,GT_INVISIBLE);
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


static void Choice(gt_event_st * e) {
	uint8_t temp;  //表明被选择的是哪个品牌
	int id;
	gt_obj_st * target_scr;
	/*
		要再乘上页数 来具体表明是哪个输液器品牌
	*/
	temp= atoi(e->user_data);
	//还要读出品牌信息赋值给变量从而修改
	BrandSerialNumber = temp*sg_nowpage;
	InfusionNode_t* tempnode = fineInfusionNodeByPosit(BrandSerialNumber);
	//取出内容
	if(SystemSetting.langue == Chinese)
		strcpy(infusion_data.tubename,tempnode->message.ch_name);
	else if(SystemSetting.langue == Chinese2)
		strcpy(infusion_data.tubename,tempnode->message.ch2_name);
	else if(SystemSetting.langue == English)
		strcpy(infusion_data.tubename,tempnode->message.en_name);
	else if(SystemSetting.langue == Spanish)
		strcpy(infusion_data.tubename,tempnode->message.es_name);
	else if(SystemSetting.langue == Portuguese)
		strcpy(infusion_data.tubename,tempnode->message.pu_name);

	infusion_data.Calibdata1 = tempnode->message.Calibdata1;
	infusion_data.Calibdata2 = tempnode->message.Calibdata2;
	infusion_data.Pressure_AD0 = tempnode->message.AD0;
	infusion_data.Pressure_AD40 = tempnode->message.AD40;
	infusion_data.Pressure_AD70 = tempnode->message.AD70;
	infusion_data.Pressure_AD120 = tempnode->message.AD120;
	infusion_data.Pressure_value40 = tempnode->message.P40;
	infusion_data.Pressure_value70 = tempnode->message.P70;
	infusion_data.Pressure_value120 = tempnode->message.P120;



	if(RecData == BrandCome1)
	{
		id = GT_SCR_ID_50;
	}
	else if(RecData == BrandCome2)
	{
		id = GT_SCR_ID_54;
	}
	else if(RecData == BrandCome3)
	{
		id = GT_SCR_ID_61;
	}
	else if(RecData == BrandCome4)
	{
		id = GT_SCR_ID_55;
	}
	else if(RecData == BrandCome5)
	{
		strcpy(keyboards.title,title[SystemSetting.langue][1]);
		keyboards.id = 4;
		id = GT_SCR_ID_83;
	}
	else if(RecData == BrandCome6)
	{
		id = GT_SCR_ID_73;
	}
	else
	{
		;
	}

	gt_disp_stack_load_scr_anim(id, GT_SCR_ANIM_TYPE_NONE, 500, 0, true);
}

static void back(gt_event_st * e){
	gt_disp_stack_go_back(1);
};


static void Up(gt_event_st* e){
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

	fineInfusionNode_six_ById(sg_nowpage*6-6);
	//更新内容
	gt_btn_set_text(btn1, tubename1);
	gt_btn_set_text(btn2, tubename2);
	gt_btn_set_text(btn3, tubename3);
	gt_btn_set_text(btn4, tubename4);
	gt_btn_set_text(btn5, tubename5);
	gt_btn_set_text(btn6, tubename6);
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

	fineInfusionNode_six_ById(sg_nowpage*6-6);
	//更新内容
	gt_btn_set_text(btn1, tubename1);
	gt_btn_set_text(btn2, tubename2);
	gt_btn_set_text(btn3, tubename3);
	gt_btn_set_text(btn4, tubename4);
	gt_btn_set_text(btn5, tubename5);
	gt_btn_set_text(btn6, tubename6);
}

static void EventUpdata(gt_event_st * e)
{
	if(atoi(e->param) == 1)
	{
		RecData = 1;
	}
	else if(atoi(e->param) == 2)
	{
		RecData = 2;
	}
	else if(atoi(e->param) == 3)
	{
		RecData = 3;
	}
	else if(atoi(e->param) == 4)
	{
		RecData = 4;
	}
	else if(atoi(e->param) == 5)
	{
		RecData = 5;
	}
	else if(atoi(e->param) == 6)
	{
		RecData = 6;
	}

}


//需要接收是从哪里进来的
gt_obj_st * gt_init_BrandChoice2()
{
	int number=getNowInfusionListNum();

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


	sg_nowpage = 1;

	InfusionNode_t* tempnode = fineInfusionNodeByPosit(sg_nowpage*6-5);
	InfusionNodelangue(tubename1,tempnode);

	tempnode=fineInfusionNodeByPosit(sg_nowpage*6-4);
	InfusionNodelangue(tubename2,tempnode);

	tempnode=fineInfusionNodeByPosit(sg_nowpage*6-3);
	InfusionNodelangue(tubename3,tempnode);

	tempnode=fineInfusionNodeByPosit(sg_nowpage*6-2);
	InfusionNodelangue(tubename4,tempnode);

	tempnode=fineInfusionNodeByPosit(sg_nowpage*6-1);
	InfusionNodelangue(tubename5,tempnode);

	tempnode=fineInfusionNodeByPosit(sg_nowpage*6);
	InfusionNodelangue(tubename6,tempnode);

	BrandChoice2 =  gt_obj_create(NULL);
	my_set_obj_title(BrandChoice2,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(BrandChoice2, gt_color_hex(0x000000));
	gt_obj_add_event_cb(BrandChoice2, EventUpdata, MY_EVENT_UPDATA, NULL);
	lab8 = NULL;
	img1 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	btn7 = NULL;
	btn8 = NULL;
	calibrate = false;

	RecData = brandchoice2_from;


	/** btn1 */
	btn1 = gt_btn_create(BrandChoice2);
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
	gt_btn_set_radius(btn1, 4);
	gt_btn_set_border_width(btn1,2);
	gt_obj_add_event_cb(btn1, Choice, GT_EVENT_TYPE_INPUT_RELEASED, "1");
	//gt_obj_add_event_cb(btn1, EnterSpeedMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn2 */
	btn2 = gt_btn_create(BrandChoice2);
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
	gt_btn_set_radius(btn2, 4);
	gt_btn_set_border_width(btn2,2);
	gt_obj_add_event_cb(btn2, Choice, GT_EVENT_TYPE_INPUT_RELEASED, "2");
	//gt_obj_add_event_cb(btn2, EnterTimeMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn3 */
	btn3 = gt_btn_create(BrandChoice2);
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
	gt_btn_set_radius(btn3, 4);
	gt_btn_set_border_width(btn3,2);
	gt_obj_add_event_cb(btn3, Choice, GT_EVENT_TYPE_INPUT_RELEASED, "3");
	//gt_obj_add_event_cb(btn3, EnterBWMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn4 */
	btn4 = gt_btn_create(BrandChoice2);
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
	gt_btn_set_radius(btn4, 4);
	gt_btn_set_border_width(btn4,2);
	gt_obj_add_event_cb(btn4, Choice, GT_EVENT_TYPE_INPUT_RELEASED, "5");
	//gt_obj_add_event_cb(btn4, EnterSquenceMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn5 */
	btn5 = gt_btn_create(BrandChoice2);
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
	gt_btn_set_radius(btn5, 4);
	gt_btn_set_border_width(btn5,2);
	gt_obj_add_event_cb(btn5, Choice, GT_EVENT_TYPE_INPUT_RELEASED, "5");
	//gt_obj_add_event_cb(btn5, EnterDripMode, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** btn6 */
	btn6 = gt_btn_create(BrandChoice2);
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
	gt_btn_set_radius(btn6, 4);
	gt_btn_set_border_width(btn6,2);
	gt_obj_add_event_cb(btn6, Choice, GT_EVENT_TYPE_INPUT_RELEASED, "6");

#if 0

	/** svg1 */
	svg1 = gt_img_create(BrandChoice2);
	gt_obj_set_pos(svg1, 120, 255);
	gt_obj_set_size(svg1, 65, 65);
	gt_img_set_src(svg1, "f:img_down_65x65.png");
	gt_obj_add_event_cb(svg1, Down, GT_EVENT_TYPE_INPUT_RELEASED, NULL);


	/** svg2 */
	svg2 = gt_img_create(BrandChoice2);
	gt_obj_set_pos(svg2, 360, 255);
	gt_obj_set_size(svg2, 65, 65);
	gt_img_set_src(svg2, "f:img_up_65x65.png");
	gt_obj_add_event_cb(svg2, Up, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

#else
	/** btn7 */
	btn7 = gt_btn_create(BrandChoice2);
	gt_obj_set_pos(btn7, 120, 255);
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
	gt_obj_add_event_cb(btn7, Up, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn8 */
	btn8 = gt_btn_create(BrandChoice2);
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
	gt_obj_add_event_cb(btn8, Down, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	#endif

	/** lab8 */
	lab8 = gt_label_create(BrandChoice2);
	gt_obj_set_pos(lab8, 250, 270);
	gt_obj_set_size(lab8, 76, 24);
	gt_label_set_font_color(lab8, gt_color_hex(0xffffff));
	gt_label_set_font_size(lab8, 24);
	gt_label_set_font_family_en(lab8, 41);
	gt_label_set_font_family_cn(lab8, 11);
	gt_label_set_font_family_fl(lab8, 53);
	gt_label_set_font_align(lab8, GT_ALIGN_CENTER_MID);
	snprintf(buffer,sizeof(buffer),"1/%d",sg_maxpage);
	gt_label_set_text(lab8, buffer);

	if(sg_maxpage == 1)
	{
		showpage(sg_surplus);
	}
	else
	{
		showpage(0);
	}


	/** img1 */
	img1 = gt_img_create(BrandChoice2);
	gt_obj_set_pos(img1, 0, 250);
	gt_obj_set_size(img1, 75, 70);
	gt_img_set_src(img1, "f:img_back_80x70.png");
	gt_obj_add_event_cb(img1, back, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	return BrandChoice2;
}

