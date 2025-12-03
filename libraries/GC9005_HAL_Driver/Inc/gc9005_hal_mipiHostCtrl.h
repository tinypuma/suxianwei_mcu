/**
  ******************************************************************************
  * @file    gc9005_hal_mipiHostCtrl.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-11-23
  * @brief   This file contains all the functions prototypes for the mipi
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_MIPIHOSTCTRL_H__
#define __GC9005_HAL_MIPIHOSTCTRL_H__

#ifdef __cplusplus
 extern "C" {
#endif
/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_MIPI_MODULE_ENABLED

typedef struct
{
            const   uint32_t VERSION;               //offset: 0
    __IO            uint32_t PWR_UP;                //offset: 4
    __IO            uint32_t CLKMGR_CFG;            //offset: 8
    __IO            uint32_t DPI_VCID;              //offset: c
    __IO            uint32_t DPI_COLOR_CODING;      //offset: 10
    __IO            uint32_t DPI_CFG_POL;           //offset: 14
    __IO            uint32_t DPI_LP_CMD_TIM;        //offset: 18
            const   uint32_t reserved0[4];          //reserved
    __IO            uint32_t PCKHDL_CFG;            //offset: 2c
    __IO            uint32_t GEN_VCID;              //offset: 30
    __IO            uint32_t MODE_CFG;              //offset: 34
    __IO            uint32_t VID_MODE_CFG;          //offset: 38
    __IO            uint32_t VID_PKT_SIZE;          //offset: 3c
    __IO            uint32_t VID_NUM_CHUNKS;        //offset: 40
    __IO            uint32_t VID_NULL_SIZE;         //offset: 44
    __IO            uint32_t VID_HSA_TIME;          //offset: 48
    __IO            uint32_t VID_HBP_TIME;          //offset: 4c
    __IO            uint32_t VID_HLINE_TIME;        //offset: 50
    __IO            uint32_t VID_VSA_LINES;         //offset: 54
    __IO            uint32_t VID_VBP_LINES;         //offset: 58
    __IO            uint32_t VID_VFP_LINES;         //offset: 5c
    __IO            uint32_t VID_VACTIVE_LINES;     //offset: 60
    __IO            uint32_t EDPI_CMD_SIZE;         //offset: 64
    __IO            uint32_t CMD_MODE_CFG;          //offset: 68
    __IO            uint32_t GEN_HDR;               //offset: 6c
    __IO            uint32_t GEN_PLD_DATA;          //offset: 70
    __IO            uint32_t CMD_PKT_STATUS;        //offset: 74
    __IO            uint32_t TO_CNT_CFG;            //offset: 78
    __IO            uint32_t HS_RD_TO_CNT;          //offset: 7c
    __IO            uint32_t LP_RD_TO_CNT;          //offset: 80
    __IO            uint32_t HS_WR_TO_CNT;          //offset: 84
    __IO            uint32_t LP_WR_TO_CNT;          //offset: 88
    __IO            uint32_t BTA_TO_CNT;            //offset: 8c
    __IO            uint32_t SDF_3D;                //offset: 90
    __IO            uint32_t LPCLK_CTRL;            //offset: 94
    __IO            uint32_t PHY_TMR_LPCLK_CFG;     //offset: 98
    __IO            uint32_t PHY_TMR_CFG;           //offset: 9c
    __IO            uint32_t PHY_RSTZ;              //offset: a0
    __IO            uint32_t PHY_IF_CFG;            //offset: a4
    __IO            uint32_t PHY_ULPS_CTRL;         //offset: a8
    __IO            uint32_t PHY_TX_TRIGGERS;       //offset: ac
    __IO            uint32_t PHY_STATUS;            //offset: b0
    __IO            uint32_t PHY_TST_CTRL0;         //offset: b4
    __IO            uint32_t PHY_TST_CTRL1;         //offset: b8
    __IO            uint32_t INT_ST0;               //offset: bc
    __IO            uint32_t INT_ST1;               //offset: c0
    __IO            uint32_t INT_MSK0;              //offset: c4
    __IO            uint32_t INT_MSK1;              //offset: c8
    __IO            uint32_t PHY_CAL;               //offset: cc
    __IO            uint32_t VID_VBP_HS_LINES;      //offset: d0
    __IO            uint32_t VID_VFP_HS_LINES;      //offset: d4
    __IO            uint32_t INT_FORCE0;            //offset: d8
    __IO            uint32_t INT_FORCE1;            //offset: dc
    __IO            uint32_t AUTO_ULPS_MODE;        //offset: e0
    __IO            uint32_t AUTO_ULPS_ENTRY_DELAY; //offset: e4
    __IO            uint32_t AUTO_ULPS_WAKEUP_TIME; //offset: e8
    __IO            uint32_t EDPI_ADV_FEATURES;     //offset: ec
    __IO            uint32_t DSC_PARAMETER;         //offset: f0
    __IO            uint32_t PHY_TMR_RD_CFG;        //offset: f4
    __IO            uint32_t AUTO_ULPS_MIN_TIME;    //offset: f8
            const   uint32_t reserved1;             //reserved
    __IO            uint32_t VID_SHADOW_CTRL;       //offset: 100
    __IO            uint32_t DPI_VCID_ACT;          //offset: 10c
    __IO            uint32_t DPI_COLOR_CODING_ACT;  //offset: 110
    __IO            uint32_t DPI_LP_CMD_TIM_ACT;    //offset: 118
    __IO            uint32_t VID_MODE_CFG_ACT;      //offset: 138
    __IO            uint32_t VID_PKT_SIZE_ACT;      //offset: 13c
    __IO            uint32_t VID_NUM_CHUNKS_ACT;    //offset: 140
    __IO            uint32_t VID_NULL_SIZE_ACT;     //offset: 144
    __IO            uint32_t VID_HSA_TIME_ACT;      //offset: 148
    __IO            uint32_t VID_HBP_TIME_ACT;      //offset: 14c
    __IO            uint32_t VID_HLINE_TIME_ACT;    //offset: 150
    __IO            uint32_t VID_VSA_LINES_ACT;     //offset: 154
    __IO            uint32_t VID_VBP_LINES_ACT;     //offset: 158
    __IO            uint32_t VID_VFP_LINES_ACT;     //offset: 15c
    __IO            uint32_t VID_VACTIVE_LINES_ACT; //offset: 160
    __IO            uint32_t SDF_3D_ACT;            //offset: 190           
}MIPIHostCtrl_TypeDef;

#define GC_MIPIHostCtrl ((MIPIHostCtrl_TypeDef*)(0x50002000))


#define MAX_CMD_LEN     (100)
#define DISP_MIPI_RATE  (1.5f)

#define GENERIC_SHORT_WRITE_1PARA  0x13
#define GENERIC_SHORT_WRITE_2PARA  0x23
#define GENERIC_LONG_WRITE         0x29
#define DCS_WRITE_0PARA            0x05

#define SSD_SEND(...)   __VA_ARGS__
#define SEND_CMD(arrName, arrMembers)        const static uint8_t arrName[] = {arrMembers};\
                                             assert_param(sizeof(arrName) < MAX_CMD_LEN);\
                                             memcpy(cmd, arrName, sizeof(arrName));\
                                             type = GENERIC_LONG_WRITE;\
                                             MIPIHostCtrl_WritePackage(vc, type, cmd, sizeof(arrName))

#define SEND_SINGLE_CMD(arrCmd)              cmd[0] = (arrCmd);\
                                             type = DCS_WRITE_0PARA;\
                                             MIPIHostCtrl_WritePackage(vc, type, cmd, 1)


void MIPI_StructInit(MIPI_InitStruct* mipiInitSt);
void MIPIHostCtrl_InitConfig(MIPI_InitStruct* mipiInitSt);
int MIPIHostCtrl_WritePackage(uint8_t vc, uint8_t type, const uint8_t *param, uint16_t len);
int MIPIHostCtrl_ReadPackage(uint8_t vc, uint8_t type, uint8_t msb_byte, uint8_t lsb_byte, uint8_t *buffer, uint8_t bytes_to_read);

#endif /* HAL_MIPI_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_MIPIHOSTCTRL_H__ */
