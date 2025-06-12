#include "ui.h"
#include "infusion.h"
#include "library_infusion.h"








/** BrandChoice */
gt_obj_st * BrandChoice = NULL;
static gt_obj_st * lab8 = NULL;
static gt_obj_st * btn1 = NULL;
static gt_obj_st * btn2 = NULL;
static gt_obj_st * btn3 = NULL;
static gt_obj_st * btn4 = NULL;
static gt_obj_st * btn5 = NULL;
static gt_obj_st * btn6 = NULL;
static gt_obj_st * btn7 = NULL;
static gt_obj_st * btn8 = NULL;


static char buffer[30];



static void BrandShowpage(unsigned int Surplus)  //用来帮助显示最后一页
{
	switch(Surplus)
	{
		case 1:
		
			gt_obj_set_visible(btn2,GT_INVISIBLE);

			// gt_obj_set_visible(lab3,GT_INVISIBLE);
			// gt_obj_set_visible(rect3,GT_INVISIBLE);
		case 2:
			gt_obj_set_visible(btn3,GT_INVISIBLE);

			// gt_obj_set_visible(lab4,GT_INVISIBLE);
			// gt_obj_set_visible(rect4,GT_INVISIBLE);
		case 3:
			gt_obj_set_visible(btn4,GT_INVISIBLE);

			// gt_obj_set_visible(lab5,GT_INVISIBLE);
			// gt_obj_set_visible(rect5,GT_INVISIBLE);
		case 4:
			gt_obj_set_visible(btn5,GT_INVISIBLE);

			// gt_obj_set_visible(lab6,GT_INVISIBLE);
			// gt_obj_set_visible(rect6,GT_INVISIBLE);
		case 5:
			gt_obj_set_visible(btn6,GT_INVISIBLE);

			// gt_obj_set_visible(lab7,GT_INVISIBLE);
			// gt_obj_set_visible(rect7,GT_INVISIBLE);
			break;
		case 0:
			gt_obj_set_visible(btn1,GT_VISIBLE);
			gt_obj_set_visible(btn2,GT_VISIBLE);
			gt_obj_set_visible(btn3,GT_VISIBLE);
			gt_obj_set_visible(btn4,GT_VISIBLE);
			gt_obj_set_visible(btn5,GT_VISIBLE);
			gt_obj_set_visible(btn6,GT_VISIBLE);
			// gt_obj_set_visible(lab7,GT_VISIBLE);
			// gt_obj_set_visible(lab6,GT_VISIBLE);
			// gt_obj_set_visible(lab5,GT_VISIBLE);
			// gt_obj_set_visible(lab4,GT_VISIBLE);
			// gt_obj_set_visible(lab3,GT_VISIBLE);
			// gt_obj_set_visible(lab2,GT_VISIBLE);
			// gt_obj_set_visible(rect2,GT_VISIBLE);  
			// gt_obj_set_visible(rect3,GT_VISIBLE);
			// gt_obj_set_visible(rect4,GT_VISIBLE);
			// gt_obj_set_visible(rect5,GT_VISIBLE);
			// gt_obj_set_visible(rect6,GT_VISIBLE);
			// gt_obj_set_visible(rect7,GT_VISIBLE);
			break;
	}
	
}
static const char title[5][1][50]={
	"输液器选择",

	"Select IV Set Brand",

	"Seleccionar IV Set Marca",

	"輸液器選擇",

	"Selecionar marca de equipo"
		
};

static unsigned int sg_maxpage;
static unsigned int sg_nowpage;
static unsigned int sg_surplus;



static void Choice(gt_event_st * e) {
	
	uint8_t temp;
	/*
		要再乘上页数 来具体表明是哪个输液器品牌
	*/ 
	temp= atoi(e->user_data);
	InfusionNode_t* tempnode = fineInfusionNodeByPosit(temp*sg_nowpage);

	//取出内容
	infusion_data.Calibdata1 = tempnode->message.Calibdata1;
	infusion_data.Calibdata2 = tempnode->message.Calibdata2 ;
	infusion_data.Pressure_AD0 = tempnode->message.AD0;
	infusion_data.Pressure_AD40 = tempnode->message.AD40;
	infusion_data.Pressure_AD70 = tempnode->message.AD70;
	infusion_data.Pressure_AD120 = tempnode->message.AD120;
	infusion_data.Pressure_value40 = tempnode->message.P40;
	infusion_data.Pressure_value70 = tempnode->message.P70;
	infusion_data.Pressure_value120 = tempnode->message.P120;


	strcpy(InfusionNow.tubename,getTheTubeNodeName(tempnode));
	snprintf(buffer,sizeof(buffer),"%s",InfusionNow.tubename);
	not_first_start_write_history_info(EA_Set,Ev_Tube,buffer);
	
	gt_disp_stack_go_back(1);
}

static void BrandUp(gt_event_st* e){
	char buff[30];
	if(sg_nowpage>1)
	{
		sg_nowpage--;
		BrandShowpage(0);
	}
	else if(sg_nowpage==1)
	{
		BrandShowpage(sg_surplus);
		sg_nowpage=sg_maxpage;
	}
	else if(sg_nowpage==sg_maxpage)
	{
		sg_nowpage--;
		BrandShowpage(0);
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

static void BrandDown(gt_event_st* e){
	char buff[30];
	if(sg_nowpage<sg_maxpage-1)  //这个用来控制最后一页显示
	{
		sg_nowpage++;
		BrandShowpage(0);
	}
	else if(sg_nowpage==sg_maxpage-1)
	{
		BrandShowpage(sg_surplus);
		sg_nowpage++;
	}
	else if(sg_nowpage==sg_maxpage&&sg_nowpage!=1)
	{
		sg_nowpage=1;
		BrandShowpage(0);
	}
	else if(sg_nowpage==sg_maxpage&&sg_nowpage==1)
	{
		sg_nowpage=1;
		BrandShowpage(sg_surplus);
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



gt_obj_st * gt_init_BrandChoice(void)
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
	#if 0
	fineInfusionNode_six_ById(0);
	#else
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
	#endif



	BrandChoice =  gt_obj_create(NULL);
	my_set_obj_title(BrandChoice,title[SystemSetting.langue][0]);
	gt_screen_set_bgcolor(BrandChoice, gt_color_hex(0x000000));
	lab8 = NULL;
	btn1 = NULL;
	btn2 = NULL;
	btn3 = NULL;
	btn4 = NULL;
	btn5 = NULL;
	btn6 = NULL;
	btn7 = NULL;
	btn8 = NULL;
	 
	#if 0
	gt_obj_add_event_cb(BrandChoice,one_sec_time,MY_ONE_SECONDS_TIME,NULL);
	#endif


	/** btn1 */
	btn1 = gt_btn_create(BrandChoice);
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
	btn2 = gt_btn_create(BrandChoice);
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
	btn3 = gt_btn_create(BrandChoice);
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
	btn4 = gt_btn_create(BrandChoice);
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
	btn5 = gt_btn_create(BrandChoice);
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
	btn6 = gt_btn_create(BrandChoice);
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
	//gt_obj_add_event_cb(btn6, EnterDrugLibrary, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	#if 0

	/** svg1 */
	svg1 = gt_img_create(BrandChoice);
	gt_obj_set_pos(svg1, 360, 255);
	gt_obj_set_size(svg1, 65, 65);
	gt_img_set_src(svg1, "f:img_down_65x65.png");
	gt_obj_add_event_cb(svg1, BrandDown, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** svg2 */
	svg2 = gt_img_create(BrandChoice);
	gt_obj_set_pos(svg2, 140, 255);
	gt_obj_set_size(svg2, 65, 65);
	gt_img_set_src(svg2, "f:img_up_65x65.png");
	gt_obj_add_event_cb(svg2, BrandUp, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	#else

	/** btn7 */
	btn7 = gt_btn_create(BrandChoice);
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
	gt_obj_add_event_cb(btn7, BrandUp, GT_EVENT_TYPE_INPUT_RELEASED, NULL);

	/** btn8 */
	btn8 = gt_btn_create(BrandChoice);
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
	gt_obj_add_event_cb(btn8, BrandDown, GT_EVENT_TYPE_INPUT_RELEASED, NULL);
	
	#endif

	/** lab8 */
	lab8 = gt_label_create(BrandChoice);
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
		BrandShowpage(sg_surplus);
	}
	else
	{
		BrandShowpage(0);
	}

	return BrandChoice;
}

