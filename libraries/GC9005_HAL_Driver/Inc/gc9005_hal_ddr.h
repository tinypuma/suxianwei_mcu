/**
  ******************************************************************************
  * @file    gc9005_hal_ddr.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-08
  * @brief   This file contains all the functions prototypes for the DDR
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_DDR_H__
#define __GC9005_HAL_DDR_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_DDR_MODULE_ENABLED

#define DDR_8M_CONF_PARA   (MEM_CTRL_MCR_COLUMN_BITS_8  | MEM_CTRL_MCR_ROW_BITS_12 | MEM_CTRL_MCR_MEM_BURST_8 | MEM_CTRL_MCR_QOS_M_BITS_ARID_7_10)
#define DDR_16M_CONF_PARA  (MEM_CTRL_MCR_COLUMN_BITS_9  | MEM_CTRL_MCR_ROW_BITS_12 | MEM_CTRL_MCR_MEM_BURST_8 | MEM_CTRL_MCR_QOS_M_BITS_ARID_7_10)
#define DDR_32M_CONF_PARA  (MEM_CTRL_MCR_COLUMN_BITS_9  | MEM_CTRL_MCR_ROW_BITS_13 | MEM_CTRL_MCR_MEM_BURST_8 | MEM_CTRL_MCR_QOS_M_BITS_ARID_7_10)
#define DDR_64M_CONF_PARA  (MEM_CTRL_MCR_COLUMN_BITS_10 | MEM_CTRL_MCR_ROW_BITS_13 | MEM_CTRL_MCR_MEM_BURST_8 | MEM_CTRL_MCR_QOS_M_BITS_ARID_7_10)

int DDR_InitConfig(void);
void DDR_Size_Verify(void);

#endif /* HAL_DDR_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_DDR_H__ */



