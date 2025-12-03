/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-09-02     huyt       the first version
 */
#ifndef _CSI_DRAM_CACHE_FLASH_H_
#define _CSI_DRAM_CACHE_FLASH_H_
#ifdef __cplusplus
extern "C" {
#endif
#include <csi_common.h>
#include <csi_spiflash.h>
#ifdef CONFIG_CSI_DRV_DRAM_CACHE_FLASH_ENABLED

#define CSI_DRAM_CACHE_NOR_ENABLE               1U
#define CSI_DRAM_CACHE_NAND_ENABLE              0U

#define CSI_DRAM_CACHE_PAGE_SIZE_1KB            0
#define CSI_DRAM_CACHE_PAGE_SIZE_2KB            1
#define CSI_DRAM_CACHE_PAGE_SIZE_4KB            2
#define CSI_DRAM_CACHE_PAGE_SIZE_8KB            3
#define CSI_DRAM_CACHE_USING_NOR_FLASH          (1<<2)
#define CSI_DRAM_CACHE_USING_NAND_FLASH         (0<<2)

typedef struct
{
    volatile uint32_t Reserved[48];     //0x00~0xBC -> QSPI Reg
    volatile uint32_t CMDInfo;          //0xC0
    volatile uint32_t PageStartAddr;    //0xC4
    volatile uint32_t PageInfo;         //0xC8
    volatile uint32_t BaseAddr;         //0xCC
    volatile uint32_t FlashRdDelay;     //0xD0
    volatile uint32_t DramCacheFlush;   //0xD4
    volatile uint32_t Gzip_EN;          //0xD8
    volatile uint32_t RequestNUM;       //0xDC
    volatile uint32_t LastRequestAddr;  //0xE0
    volatile uint32_t SingleWay_EN;     //0xE4
    volatile uint32_t MaxFlashRDCycle;  //0xE8
    volatile uint32_t FlashRDInfTine;   //0xEC
    volatile uint32_t FlashRDBL;        //0xF0
    volatile uint32_t FlashRDErrAddr;   //0xF4
    volatile uint32_t FlashRDErrBurst;  //0xF8
    volatile uint32_t FlashRDAddrOffset;//0xFC
    volatile uint32_t DMAStart;         //0x100
    volatile uint32_t DMAStartAddr;     //0x104
    volatile uint32_t DMABurstLen;      //0x108
    volatile uint32_t DMADestinyAddr;   //0x10C
    volatile uint32_t DMAInt;           //0x110
    volatile uint32_t GzipBaseAddr;     //0x114
    volatile uint32_t OverTimeMaxCnt;   //0x118
}DramCache_TypeDef;
/** @defgroup DramCache GzipEnDefine
  * @brief
  */
typedef enum
{
    CSI_DRAMCACHE_GZIP_DISABLE,
    CSI_DRAMCACHE_GZIP_ENABLE,
}csi_dramcache_gzip_en_t;
/** @defgroup DramCache SingleWayEnDefine
  * @brief
  */
typedef enum
{
    CSI_DRAMCACHE_SingleWay0En = 0x01U,
    CSI_DRAMCACHE_SingleWay1En = 0x02U,
    CSI_DRAMCACHE_SingleWay2En = 0x04U,
    CSI_DRAMCACHE_SingleWay3En = 0x08U,
}csi_dramcache_way_t;
typedef struct
{
    uint32_t BaseAddr;
    uint32_t RAMBaseAddr;
    uint32_t DDRBaseAddr;       /*!< Specifies the Mapping Address of DDR. This parameter can be a value of @ref 0x20000000~0x24000000 */
    uint32_t GzipBaseAddr;      /*!< Specifies GZIP Base Addr. */
    uint32_t SingleWayEn : 8;   /*!< Specifies configure whether the four independent ways are valid. This parameter can be a value of @ref csi_dramcache_way_t */
    uint32_t GzipEn      : 1;   /*!< Specifies Whether to enable GZIP. This parameter can be a value of @ref csi_dramcache_gzip_en_t */
    uint32_t             : 23;
}csi_dramcache_config_t;

typedef struct _csi_dramcacheflash
{
    csi_dev_t dev;          //csi Device unity handle
    csi_spiflash_t flash;   //csi Device unity handle
    csi_dramcache_config_t config;
    uint32_t flag;
}csi_dramcacheflash_t;

csi_error_t csi_dramcacheflash_config_default(csi_dramcacheflash_t *dramcacheflash);
csi_error_t csi_dramcacheflash_init(csi_dramcacheflash_t *dramcacheflash);
void        csi_dramcacheflash_uninit(csi_dramcacheflash_t *dramcacheflash);

int32_t     csi_dramcacheflash_read(csi_dramcacheflash_t *dramcacheflash, uint32_t offset, void *data, uint32_t size);
int32_t     csi_dramcacheflash_program(csi_dramcacheflash_t *dramcacheflash, uint32_t offset, const void *data, uint32_t size);
csi_error_t csi_dramcacheflash_erase(csi_dramcacheflash_t *dramcacheflash, uint32_t offset, uint32_t size);//use sector erase opcode<4kb erase>
csi_error_t csi_dramcacheflash_block_erase(csi_dramcacheflash_t *dramcacheflash, uint32_t offset, uint32_t size);//use block erase opcode<64kb erase>
csi_error_t csi_dramcacheflash_chip_erase(csi_dramcacheflash_t *dramcacheflash);




#endif /* CONFIG_CSI_DRV_DRAM_CACHE_FLASH_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* _CSI_DRAM_CACHE_FLASH_H_ */
