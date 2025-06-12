
/* include --------------------------------------------------------------*/
#include "gt_port_vf.h"
#include "../gt.h"
#include "../src/others/gt_log.h"


/* private define -------------------------------------------------------*/
#define IMG_001_60X60_PNG		0x51d8dc
#define IMG_002_60X60_PNG		0x52030c
#define IMG_003_60X60_PNG		0x522d3c
#define IMG_004_60X60_PNG		0x52576c
#define IMG_005_60X60_PNG		0x52819c
#define IMG_006_60X60_PNG		0x52abcc
#define IMG_40_DISMISS__50X44_PNG		0x52d5fc
#define IMG_46_KEYBOARD_SHIFT_20X30_PNG		0x52efc4
#define IMG_AUDIOPAUSE_30X30_PNG		0x52f6cc
#define IMG_BLACKWARNING_135X48_PNG		0x530158
#define IMG_LIGHT_35X35_PNG		0x534889
#define IMG_RUN_19X30_PNG		0x5356e4
#define IMG_RUNSTRIP_214X30_PNG		0x535d92
#define IMG_VOLUME_35X35_PNG		0x53a8ce
#define IMG_WARNINGBATTERY_00_50X30_PNG		0x53b729
#define IMG_WARNINGBATTERY_0_55X30_PNG		0x53c8bd
#define IMG_WARNINGBATTERY_1_55X30_PNG		0x53dc13
#define IMG_WARNINGBATTERY_3_55X30_PNG		0x53ef69
#define IMG_WARNINGBATTERY_4_55X30_PNG		0x5402bf
#define IMG_WARNINGBATTERY_5_55X30_PNG		0x541615
#define IMG_WARNINGBATTERY_2_55X30_PNG		0x54296b
#define IMG_WHITEWARNING_135X50_PNG		0x543cc1
#define IMG_BACK_80X70_PNG		0x5483f2
#define IMG_BACK_80X73_PNG		0x54c592
#define IMG_BATTERY_00_50X30_PNG		0x550a02
#define IMG_BATTERY_0_55X30_PNG		0x551b96
#define IMG_BATTERY_1_55X30_PNG		0x552eec
#define IMG_BATTERY_2_55X30_PNG		0x554242
#define IMG_BATTERY_3_55X30_PNG		0x555598
#define IMG_BATTERY_4_55X30_PNG		0x5568ee
#define IMG_BATTERY_5_55X30_PNG		0x557c44
#define IMG_DAIJI_120X110_PNG		0x558f9a
#define IMG_ELECTRONIC_LOCKS_CLOSE_51_29_48X48_PNG		0x562a4a
#define IMG_ELECTRONIC_LOCKS_OPEN_51_28_48X48_PNG		0x56454a
#define IMG_FORWARD_45X40_PNG		0x56604a
#define IMG_GUANJI_120X110_PNG		0x567562
#define IMG_NUM_DEL_85X83_PNG		0x571012
#define IMG_SRART1_45X40_PNG		0x572b9c
#define IMG_STOP2_45X40_PNG		0x5740b4
#define IMG_WARNING_35X35_PNG		0x5755cc
#define IMG_YIYE_480X320_PNG		0x576427
#define IMG_ZHONGKE_480X320_PNG		0x5c1427
#define IMG_ZHONGXING_CH_480X320_PNG		0x60c427
#define IMG_ZHONGXING_CH_VET_480X320_PNG		0x657427
#define IMG_ZHONGXING_EN_VET_480X320_PNG		0x6a2427
#define IMG_ZHONGXING_PEO_480X320_PNG		0x6ed427


/* private typedef ------------------------------------------------------*/



/* static variables -----------------------------------------------------*/
static const gt_vfs_st virt_file_sys[] ={
	/* name, w, h, addr, size, is_alpha */
    {"f:img_001_60x60.png", 60, 60, IMG_001_60X60_PNG, 10800, 1},
	{"f:img_002_60x60.png", 60, 60, IMG_002_60X60_PNG, 10800, 1},
	{"f:img_003_60x60.png", 60, 60, IMG_003_60X60_PNG, 10800, 1},
	{"f:img_004_60x60.png", 60, 60, IMG_004_60X60_PNG, 10800, 1},
	{"f:img_005_60x60.png", 60, 60, IMG_005_60X60_PNG, 10800, 1},
	{"f:img_006_60x60.png", 60, 60, IMG_006_60X60_PNG, 10800, 1},
	{"f:img_40_dismiss__50x44.png", 50, 44, IMG_40_DISMISS__50X44_PNG, 6600, 1},
	{"f:img_46_keyboard_shift_20x30.png", 20, 30, IMG_46_KEYBOARD_SHIFT_20X30_PNG, 1800, 1},
	{"f:img_AudioPause_30x30.png", 30, 30, IMG_AUDIOPAUSE_30X30_PNG, 2700, 1},
	{"f:img_BlackWarning_135x48.png", 135, 45, IMG_BLACKWARNING_135X48_PNG, 18225, 1},
	{"f:img_Light_35x35.png", 35, 35, IMG_LIGHT_35X35_PNG, 3675, 1},
	{"f:img_Run_19x30.png", 19, 30, IMG_RUN_19X30_PNG, 1710, 1},
	{"f:img_Runstrip_214x30.png", 214, 30, IMG_RUNSTRIP_214X30_PNG, 19260, 1},
	{"f:img_Volume_35x35.png", 35, 35, IMG_VOLUME_35X35_PNG, 3675, 1},
	{"f:img_WarningBattery_00_50x30.png", 50, 30, IMG_WARNINGBATTERY_00_50X30_PNG, 4500, 1},
	{"f:img_WarningBattery_0_55x30.png", 55, 30, IMG_WARNINGBATTERY_0_55X30_PNG, 4950, 1},
	{"f:img_WarningBattery_1_55x30.png", 55, 30, IMG_WARNINGBATTERY_1_55X30_PNG, 4950, 1},
	{"f:img_WarningBattery_3_55x30.png", 55, 30, IMG_WARNINGBATTERY_3_55X30_PNG, 4950, 1},
	{"f:img_WarningBattery_4_55x30.png", 55, 30, IMG_WARNINGBATTERY_4_55X30_PNG, 4950, 1},
	{"f:img_WarningBattery_5_55x30.png", 55, 30, IMG_WARNINGBATTERY_5_55X30_PNG, 4950, 1},
	{"f:img_Warningbattery_2_55x30.png", 55, 30, IMG_WARNINGBATTERY_2_55X30_PNG, 4950, 1},
	{"f:img_WhiteWarning_135x50.png", 135, 45, IMG_WHITEWARNING_135X50_PNG, 18225, 1},
	{"f:img_back_80x70.png", 80, 70, IMG_BACK_80X70_PNG, 16800, 1},
	{"f:img_back_80x73.png", 80, 73, IMG_BACK_80X73_PNG, 17520, 1},
	{"f:img_battery_00_50x30.png", 50, 30, IMG_BATTERY_00_50X30_PNG, 4500, 1},
	{"f:img_battery_0_55x30.png", 55, 30, IMG_BATTERY_0_55X30_PNG, 4950, 1},
	{"f:img_battery_1_55x30.png", 55, 30, IMG_BATTERY_1_55X30_PNG, 4950, 1},
	{"f:img_battery_2_55x30.png", 55, 30, IMG_BATTERY_2_55X30_PNG, 4950, 1},
	{"f:img_battery_3_55x30.png", 55, 30, IMG_BATTERY_3_55X30_PNG, 4950, 1},
	{"f:img_battery_4_55x30.png", 55, 30, IMG_BATTERY_4_55X30_PNG, 4950, 1},
	{"f:img_battery_5_55x30.png", 55, 30, IMG_BATTERY_5_55X30_PNG, 4950, 1},
	{"f:img_daiji_120x110.png", 120, 110, IMG_DAIJI_120X110_PNG, 39600, 1},
	{"f:img_electronic_locks_close_51_29_48x48.png", 48, 48, IMG_ELECTRONIC_LOCKS_CLOSE_51_29_48X48_PNG, 6912, 1},
	{"f:img_electronic_locks_open_51_28_48x48.png", 48, 48, IMG_ELECTRONIC_LOCKS_OPEN_51_28_48X48_PNG, 6912, 1},
	{"f:img_forward_45x40.png", 45, 40, IMG_FORWARD_45X40_PNG, 5400, 1},
	{"f:img_guanji_120x110.png", 120, 110, IMG_GUANJI_120X110_PNG, 39600, 1},
	{"f:img_num_del_85x83.png", 50, 47, IMG_NUM_DEL_85X83_PNG, 7050, 1},
	{"f:img_srart1_45x40.png", 45, 40, IMG_SRART1_45X40_PNG, 5400, 1},
	{"f:img_stop2_45x40.png", 45, 40, IMG_STOP2_45X40_PNG, 5400, 1},
	{"f:img_warning_35x35.png", 35, 35, IMG_WARNING_35X35_PNG, 3675, 1},
	{"f:img_yiye_480x320.png", 480, 320, IMG_YIYE_480X320_PNG, 307200, 0},
	{"f:img_zhongke_480x320.png", 480, 320, IMG_ZHONGKE_480X320_PNG, 307200, 0},
	{"f:img_zhongxing_ch_480x320.png", 480, 320, IMG_ZHONGXING_CH_480X320_PNG, 307200, 0},
	{"f:img_zhongxing_ch_vet_480x320.png", 480, 320, IMG_ZHONGXING_CH_VET_480X320_PNG, 307200, 0},
	{"f:img_zhongxing_en_vet_480x320.png", 480, 320, IMG_ZHONGXING_EN_VET_480X320_PNG, 307200, 0},
	{"f:img_zhongxing_peo_480x320.png", 480, 320, IMG_ZHONGXING_PEO_480X320_PNG, 307200, 0},
    {NULL,0,0,0,0},
    /* totalSize: 7570471 => 7393.04KB */
};

/* macros ---------------------------------------------------------------*/



/* static functions -----------------------------------------------------*/


/* global functions / API interface -------------------------------------*/

#if GT_USE_MODE_FLASH
/**
 * @brief [flash] write or read data from flash
 *
 * @param data_write the data to be written
 * @param len_write the length of the data to be written
 * @param data_read the data to be read from flash
 * @param len_read the length need to read from flash
 *
 * @return uint32_t The number of bytes data read back preferentially,
 *      otherwise the number of bytes written successfully.
 */
extern uint32_t spi_wr(uint8_t * data_write, uint32_t len_write, uint8_t * data_read, uint32_t len_read);

#endif

void gt_port_vf_init(void)
{
    gt_vf_init(virt_file_sys);

#if GT_USE_MODE_FLASH
	gt_vf_drv_register(spi_wr);
#endif
}

/* end ------------------------------------------------------------------*/

