/*
 * Copyright (c) 2006-2018, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2018-12-13     BalanceTWK   first version
 * 2019-06-11     WillianChan   Add SD card hot plug detection
 */
#ifndef __DRV_SDIO_H__
#define __DRV_SDIO_H__

#ifdef __cplusplus
 extern "C" {
#endif

#include "drv_common.h"

#define SDIO_INSTANCE_TYPE          SDIO_TypeDef

#ifndef SDIO_BUFF_SIZE
#define SDIO_BUFF_SIZE              (4096)
#endif

#ifndef SDIO_ALIGN_LEN
#define SDIO_ALIGN_LEN              (CACHE_LINE_SIZE)
#endif
#define SDIO_ALIGN_MAX              (4096)

#ifndef SDIO_SDMA_DSCP_ALIGN_LEN
#define SDIO_SDMA_DSCP_ALIGN_LEN    (SDIO_ALIGN_LEN)
#endif
#ifndef SDIO_SDMA_BUFF_ALIGN_LEN
#define SDIO_SDMA_BUFF_ALIGN_LEN    (SDIO_ALIGN_LEN)
#endif

#ifndef SDIO_ADMA1_DSCP_ALIGN_LEN
#define SDIO_ADMA1_DSCP_ALIGN_LEN   (SDIO_ALIGN_LEN)
#endif
#ifndef SDIO_ADMA1_BUFF_ALIGN_LEN
#define SDIO_ADMA1_BUFF_ALIGN_LEN   (4096)
#endif

#ifndef SDIO_ADMA2_DSCP_ALIGN_LEN
#define SDIO_ADMA2_DSCP_ALIGN_LEN   (SDIO_ALIGN_LEN)
#endif
#ifndef SDIO_ADMA2_BUFF_ALIGN_LEN
#define SDIO_ADMA2_BUFF_ALIGN_LEN   (SDIO_ALIGN_LEN)
#endif

#define HW_SDIO_FLAG_CC        SDIO_FLAG_CC     //Command Complete
#define HW_SDIO_FLAG_TC        SDIO_FLAG_TC     //Transfer Complete
#define HW_SDIO_FLAG_BGE       SDIO_FLAG_BGE    //Block Gap Event
#define HW_SDIO_FLAG_DMAINT    SDIO_FLAG_DMAINT //DMA Interrupt
#define HW_SDIO_FLAG_BWR       SDIO_FLAG_BWR    //Buffer Write Ready
#define HW_SDIO_FLAG_BRR       SDIO_FLAG_BRR    //Buffer Read Ready
#define HW_SDIO_FLAG_CIN       SDIO_FLAG_CIN    //Card Insertion
#define HW_SDIO_FLAG_CR        SDIO_FLAG_CR     //Card Removal
#define HW_SDIO_FLAG_CINT      SDIO_FLAG_CINT   //Card Interrupt
#define HW_SDIO_FLAG_INT_A     SDIO_FLAG_INT_A  //Interrupt on line A
#define HW_SDIO_FLAG_INT_B     SDIO_FLAG_INT_B  //Interrupt on line B
#define HW_SDIO_FLAG_INT_C     SDIO_FLAG_INT_C  //Interrupt on line C
#define HW_SDIO_FLAG_RTNGE     SDIO_FLAG_RTNGE  //Re-Tuning Event
#define HW_SDIO_FLAG_EINT      SDIO_FLAG_EINT   //Error Interrupt
#define HW_SDIO_FLAG_ECT       SDIO_FLAG_ECT    //Command Timeout Error
#define HW_SDIO_FLAG_ECCRC     SDIO_FLAG_ECCRC  //Command CRC Error
#define HW_SDIO_FLAG_ECEB      SDIO_FLAG_ECEB   //Command End Bit Error
#define HW_SDIO_FLAG_ECI       SDIO_FLAG_ECI    //Command Index Error
#define HW_SDIO_FLAG_EDT       SDIO_FLAG_EDT    //Data Timeout Error
#define HW_SDIO_FLAG_EDCRC     SDIO_FLAG_EDCRC  //Data CRC Error
#define HW_SDIO_FLAG_EDEB      SDIO_FLAG_EDEB   //Data End Bit Error
#define HW_SDIO_FLAG_ECL       SDIO_FLAG_ECL    //Current Limit Error
#define HW_SDIO_FLAG_EAC       SDIO_FLAG_EAC    //Auto CMD Error
#define HW_SDIO_FLAG_EADMA     SDIO_FLAG_EADMA  //ADMA Error
#define HW_SDIO_FLAG_ETNG      SDIO_FLAG_ETNG   //Tuning Error

#define HW_SDIO_FLAG_CMD_ERROR \
    (HW_SDIO_FLAG_ECT    | HW_SDIO_FLAG_ECCRC | \
     HW_SDIO_FLAG_ECEB   | HW_SDIO_FLAG_ECI)
#define HW_SDIO_FLAG_DATA_ERROR \
    (SDIO_FLAG_EDT       | SDIO_FLAG_EDCRC | \
     SDIO_FLAG_EDEB)
#define HW_SDIO_FLAG_ERRORS \
    (HW_SDIO_FLAG_ECT    | HW_SDIO_FLAG_ECCRC | \
     HW_SDIO_FLAG_ECEB   | HW_SDIO_FLAG_ECI   | \
     HW_SDIO_FLAG_EDT    | HW_SDIO_FLAG_EDCRC | \
     HW_SDIO_FLAG_EDEB   | HW_SDIO_FLAG_ECL   | \
     HW_SDIO_FLAG_EAC    | HW_SDIO_FLAG_EADMA | \
     HW_SDIO_FLAG_ETNG )
#define HW_SDIO_STATIC_FLAGS    ((uint32_t)(HW_SDIO_FLAG_CC | HW_SDIO_FLAG_TC))

#define HW_SDIO_IT_CC          SDIO_IT_CC       //Command Complete
#define HW_SDIO_IT_TC          SDIO_IT_TC       //Transfer Complete
#define HW_SDIO_IT_BGE         SDIO_IT_BGE      //Block Gap Event
#define HW_SDIO_IT_DMAINT      SDIO_IT_DMAINT   //DMA Interrupt
#define HW_SDIO_IT_BWR         SDIO_IT_BWR      //Buffer Write Ready
#define HW_SDIO_IT_BRR         SDIO_IT_BRR      //Buffer Read Ready
#define HW_SDIO_IT_CIN         SDIO_IT_CIN      //Card Insertion
#define HW_SDIO_IT_CR          SDIO_IT_CR       //Card Removal
#define HW_SDIO_IT_CINT        SDIO_IT_CINT     //Card Interrupt
#define HW_SDIO_IT_INT_A       SDIO_IT_INT_A    //Interrupt on line A
#define HW_SDIO_IT_INT_B       SDIO_IT_INT_B    //Interrupt on line B
#define HW_SDIO_IT_INT_C       SDIO_IT_INT_C    //Interrupt on line C
#define HW_SDIO_IT_RTNGE       SDIO_IT_RTNGE    //Re-Tuning Event
#define HW_SDIO_IT_EINT        SDIO_IT_EINT     //Error Interrupt
#define HW_SDIO_IT_ECT         SDIO_IT_ECT      //Command Timeout Error
#define HW_SDIO_IT_ECCRC       SDIO_IT_ECCRC    //Command CRC Error
#define HW_SDIO_IT_ECEB        SDIO_IT_ECEB     //Command End Bit Error
#define HW_SDIO_IT_ECI         SDIO_IT_ECI      //Command Index Error
#define HW_SDIO_IT_EDT         SDIO_IT_EDT      //Data Timeout Error
#define HW_SDIO_IT_EDCRC       SDIO_IT_EDCRC    //Data CRC Error
#define HW_SDIO_IT_EDEB        SDIO_IT_EDEB     //Data End Bit Error
#define HW_SDIO_IT_ECL         SDIO_IT_ECL      //Current Limit Error
#define HW_SDIO_IT_EAC         SDIO_IT_EAC      //Auto CMD Error
#define HW_SDIO_IT_EADMA       SDIO_IT_EADMA    //ADMA Error
#define HW_SDIO_IT_ETNG        SDIO_IT_ETNG     //Tuning Error

#define HW_SDIO_IT_CMD_ERROR \
    (HW_SDIO_IT_ECT    | HW_SDIO_IT_ECCRC | \
     HW_SDIO_IT_ECEB   | HW_SDIO_IT_ECI)
#define HW_SDIO_IT_DATA_ERROR \
    (SDIO_IT_EDT       | SDIO_IT_EDCRC | \
     SDIO_IT_EDEB)
#define HW_SDIO_IT_ERRORS \
    (HW_SDIO_IT_ECT    | HW_SDIO_IT_ECCRC | \
     HW_SDIO_IT_ECEB   | HW_SDIO_IT_ECI   | \
     HW_SDIO_IT_EDT    | HW_SDIO_IT_EDCRC | \
     HW_SDIO_IT_EDEB   | HW_SDIO_IT_ECL   | \
     HW_SDIO_IT_EAC    | HW_SDIO_IT_EADMA | \
     HW_SDIO_IT_ETNG )
#define HW_SDIO_STATIC_IT    ((uint32_t)(HW_SDIO_IT_CC | HW_SDIO_IT_TC))

#define HW_SDIO_POWER_OFF                      (0x00U)
#define HW_SDIO_POWER_UP                       (0x02U)
#define HW_SDIO_POWER_ON                       (0x03U)

#define HW_SDIO_FLOW_ENABLE                    (0x01U << 14)
#define HW_SDIO_BUSWIDE_1B                     (0x00U << 11)
#define HW_SDIO_BUSWIDE_4B                     (0x01U << 11)
#define HW_SDIO_BUSWIDE_8B                     (0x02U << 11)
#define HW_SDIO_BYPASS_ENABLE                  (0x01U << 10)
#define HW_SDIO_IDLE_ENABLE                    (0x01U << 9)
#define HW_SDIO_CLK_ENABLE                     (0x01U << 8)

#define HW_SDIO_SUSPEND_CMD                    (0x01U << 11)
#define HW_SDIO_CPSM_ENABLE                    (0x01U << 10)
#define HW_SDIO_WAIT_END                       (0x01U << 9)
#define HW_SDIO_WAIT_INT                       (0x01U << 8)
#define HW_SDIO_RESPONSE_NO                    (0x00U << 6)
#define HW_SDIO_RESPONSE_SHORT                 (0x01U << 6)
#define HW_SDIO_RESPONSE_LONG                  (0x03U << 6)

#define HW_SDIO_DATA_LEN_MASK                  (0x01FFFFFFU)

#define HW_SDIO_IO_ENABLE                      (0x01U << 11)
#define HW_SDIO_RWMOD_CK                       (0x01U << 10)
#define HW_SDIO_RWSTOP_ENABLE                  (0x01U << 9)
#define HW_SDIO_RWSTART_ENABLE                 (0x01U << 8)
#define HW_SDIO_DBLOCKSIZE_1                   (0x00U << 4)
#define HW_SDIO_DBLOCKSIZE_2                   (0x01U << 4)
#define HW_SDIO_DBLOCKSIZE_4                   (0x02U << 4)
#define HW_SDIO_DBLOCKSIZE_8                   (0x03U << 4)
#define HW_SDIO_DBLOCKSIZE_16                  (0x04U << 4)
#define HW_SDIO_DBLOCKSIZE_32                  (0x05U << 4)
#define HW_SDIO_DBLOCKSIZE_64                  (0x06U << 4)
#define HW_SDIO_DBLOCKSIZE_128                 (0x07U << 4)
#define HW_SDIO_DBLOCKSIZE_256                 (0x08U << 4)
#define HW_SDIO_DBLOCKSIZE_512                 (0x09U << 4)
#define HW_SDIO_DBLOCKSIZE_1024                (0x0AU << 4)
#define HW_SDIO_DBLOCKSIZE_2048                (0x0BU << 4)
#define HW_SDIO_DBLOCKSIZE_4096                (0x0CU << 4)
#define HW_SDIO_DBLOCKSIZE_8192                (0x0DU << 4)
#define HW_SDIO_DBLOCKSIZE_16384               (0x0EU << 4)
#define HW_SDIO_DMA_ENABLE                     (0x01U << 3)
#define HW_SDIO_STREAM_ENABLE                  (0x01U << 2)
#define HW_SDIO_TO_HOST                        (0x01U << 1)
#define HW_SDIO_DPSM_ENABLE                    (0x01U << 0)

#define HW_SDIO_DATATIMEOUT                    (0xEU)

#define DRV_SDIO_USE_EVENT                      1U


#ifdef __cplusplus
 }
#endif

#endif /* __DRV_SDIO_H__ */
