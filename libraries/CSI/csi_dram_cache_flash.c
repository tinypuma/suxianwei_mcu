/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-09-02     huyt       the first version
 */
#include "csi_dram_cache_flash.h"
#ifdef CONFIG_CSI_DRV_DRAM_CACHE_FLASH_ENABLED

static csi_error_t dramcacheflash_gzip_self_adaption(csi_dramcacheflash_t *dramcacheflash);
#if(defined CSI_DRAM_CACHE_NAND_ENABLE && CSI_DRAM_CACHE_NAND_ENABLE == 1U)
static const uint32_t gd_nand_con_rom[] =
{
    0x00C05700,
    0x480088B1,
    0x59000F88,
    0x37940400,
    0xDA331131,
    0x5A003AA8,
    0x4A00A001,
    0x3A901300,
    0x1128E081,
    0x4A008AB1,
    0xA5B03100,
    0xAC501005,
    0x3F004A00,
    0xE0813A90,
    0x8A903268,
    0x8A10A5B0,
    0xC22A3A6C,
    0x8AB1CDDA,
    0x2A603A60,
    0x10FD7A05,
    0x10FB6A02,
    0x1008AD10,
    0x10EEB240,
    0x8CC18331,
    0x760082B0,
    0x10D510DE,
    0x00015A00,
    0xFF004A00,
    0xF0003A90,
    0xE0813890,
    0x6A002AA0,
    0x12FA10FB
};
static const uint32_t nand_flash_rom[] =
{
    0x00C05700,
    0x480088B1,
    0x59000F88,
    0x8CB10400,
    0x30002000,
    0x38903794,
    0x2AA0E081,
    0x10FB6A00,
    0x3AA8DA33,
    0xA0015A00,
    0x13004A00,
    0xE0813A90,
    0xE0813890,
    0x6A002AA0,
    0x326810FB,
    0xA5B08A90,
    0x3A6C8A10,
    0xCEEAC22A,
    0x2A603C60,
    0x10FD7A05,
    0x10FB6A02,
    0x1007AE10,
    0x10EFB240,
    0x8DD18331,
    0xBD5082B0,
    0xF00010DD
};
#endif
#if(defined CSI_DRAM_CACHE_NOR_ENABLE && CSI_DRAM_CACHE_NOR_ENABLE == 1U)
static const uint32_t nor_flash_rom[] =
{
    0x30002000,
    0x316C3268,
    0x00015700,
    0x28603760,
    0x10FD7805,
    0x10FB6802,
    0x0000F000
};
#endif
static int set_device_size(int mB)
{
    int size = 0;
    mB = mB >> 3;
    while(mB != 1)
    {
        mB = mB >> 1;
        size = size + 1;
    }
    return (size << 4);
}
/**
  * @brief  Check Acf File in Flash compressed or not
  * @retval FlashState
  */
static csi_error_t dramcacheflash_gzip_self_adaption(csi_dramcacheflash_t *dramcacheflash)
{
    uint32_t flag = 0;

    //check uncompress file
    if(csi_dramcacheflash_read(dramcacheflash, dramcacheflash->config.BaseAddr+0x20, &flag, 4) != 4)
    {
        return CSI_ERROR;
    }
    if(flag == 0x494d4841)//"AHMI"
    {
        dramcacheflash->config.GzipEn = CSI_DRAMCACHE_GZIP_DISABLE;
        ((DramCache_TypeDef *)HANDLE_REG_BASE(dramcacheflash))->Gzip_EN = CSI_DRAMCACHE_GZIP_DISABLE;
        return CSI_OK;
    }

    //check compress file
    if(csi_dramcacheflash_read(dramcacheflash, dramcacheflash->config.BaseAddr+0x40000, &flag, 4) != 4)
    {
        return CSI_ERROR;
    }
    if(flag == 0x494d4841)//"AHMI"
    {
        dramcacheflash->config.GzipEn = CSI_DRAMCACHE_GZIP_ENABLE;
        ((DramCache_TypeDef *)HANDLE_REG_BASE(dramcacheflash))->Gzip_EN = CSI_DRAMCACHE_GZIP_ENABLE;
        return CSI_OK;
    }
    dramcacheflash->config.GzipEn = CSI_DRAMCACHE_GZIP_DISABLE;
    ((DramCache_TypeDef *)HANDLE_REG_BASE(dramcacheflash))->Gzip_EN = CSI_DRAMCACHE_GZIP_DISABLE;
    return CSI_ERROR;
}

csi_error_t csi_dramcacheflash_config_default(csi_dramcacheflash_t *dramcacheflash)
{
    if(dramcacheflash == NULL)
    {
        return CSI_ERROR;
    }
    dramcacheflash->config.BaseAddr = 0;// flash addr offset
    dramcacheflash->config.RAMBaseAddr = DRAM_CACHE_RAM_BASE;
    dramcacheflash->config.DDRBaseAddr = 0x23000000;
    dramcacheflash->config.SingleWayEn = CSI_DRAMCACHE_SingleWay0En;
    dramcacheflash->config.GzipEn = CSI_DRAMCACHE_GZIP_DISABLE;
    dramcacheflash->config.GzipBaseAddr = 0x0U;
    return CSI_OK;
}
csi_error_t csi_dramcacheflash_init(csi_dramcacheflash_t *dramcacheflash)
{
    csi_error_t ret = CSI_OK;
    if(dramcacheflash == NULL)
    {
        return CSI_ERROR;
    }
    HANDLE_REG_BASE(dramcacheflash) = QSPI_DRAM_CACHE_BASE;
    HANDLE_IRQ_NUM(dramcacheflash) = 0;
    HANDLE_DEV_IDX(dramcacheflash) = 0;
    HANDLE_IRQ_HANDLER(dramcacheflash) = NULL;
    /* Initialize QSPIFLASH based on qspi controler */
    ret = csi_spiflash_qspi_init(&dramcacheflash->flash, 0, NULL);
    if(ret != CSI_OK)
    {
        return ret;
    }

    uint32_t* ptr;
    ptr = (uint32_t*)dramcacheflash->config.RAMBaseAddr;
    for(uint32_t i = 0; i < sizeof(nor_flash_rom)/4; i++)
    {
        *ptr++ = nor_flash_rom[i];
    }
    ((DramCache_TypeDef *)HANDLE_REG_BASE(dramcacheflash))->PageInfo = set_device_size(dramcacheflash->flash.flash_prv_info.page_size) + CSI_DRAM_CACHE_USING_NOR_FLASH;
    ((DramCache_TypeDef *)HANDLE_REG_BASE(dramcacheflash))->BaseAddr = dramcacheflash->config.DDRBaseAddr;
    ((DramCache_TypeDef *)HANDLE_REG_BASE(dramcacheflash))->SingleWay_EN = dramcacheflash->config.SingleWayEn;
    ((DramCache_TypeDef *)HANDLE_REG_BASE(dramcacheflash))->Gzip_EN = dramcacheflash->config.GzipEn;
    ((DramCache_TypeDef *)HANDLE_REG_BASE(dramcacheflash))->FlashRDAddrOffset = dramcacheflash->config.GzipBaseAddr;
    ((DramCache_TypeDef *)HANDLE_REG_BASE(dramcacheflash))->GzipBaseAddr = dramcacheflash->config.GzipBaseAddr;
    ret = dramcacheflash_gzip_self_adaption(dramcacheflash);
    if(ret != CSI_OK)
    {
        dramcacheflash->flag = 0x01;
    }
    return CSI_OK;
}
void csi_dramcacheflash_uninit(csi_dramcacheflash_t *dramcacheflash)
{
    csi_spiflash_qspi_uninit(&dramcacheflash->flash);
}

int32_t     csi_dramcacheflash_read(csi_dramcacheflash_t *dramcacheflash, uint32_t offset, void *data, uint32_t size)
{
    int32_t retval;
    ((DramCache_TypeDef *)HANDLE_REG_BASE(dramcacheflash))->DramCacheFlush = 1;
    retval = csi_spiflash_read(&dramcacheflash->flash, offset, data, size);
    ((DramCache_TypeDef *)HANDLE_REG_BASE(dramcacheflash))->DramCacheFlush = 1;
    return retval;
}
int32_t     csi_dramcacheflash_program(csi_dramcacheflash_t *dramcacheflash, uint32_t offset, const void *data, uint32_t size)
{
    return csi_spiflash_program(&dramcacheflash->flash, offset, data, size);
}
csi_error_t csi_dramcacheflash_erase(csi_dramcacheflash_t *dramcacheflash, uint32_t offset, uint32_t size)
{
    return csi_spiflash_erase(&dramcacheflash->flash, offset, size);
}
csi_error_t csi_dramcacheflash_block_erase(csi_dramcacheflash_t *dramcacheflash, uint32_t offset, uint32_t size)
{
    return csi_spiflash_block_erase(&dramcacheflash->flash, offset, size);
}
csi_error_t csi_dramcacheflash_chip_erase(csi_dramcacheflash_t *dramcacheflash)
{
    return csi_spiflash_chip_erase(&dramcacheflash->flash);
}





#endif /* CONFIG_CSI_DRV_DRAM_CACHE_FLASH_ENABLED */
