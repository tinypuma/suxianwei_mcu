/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-21     mazy         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_DDR_MODULE_ENABLED

__DDR_INIT int DDR_InitConfig(void)
{
    uint32_t i = 0;
    uint32_t cnt = 0;
    uint32_t ddrDelay[3] = {MEM_CTRL_MCFG2R_RD_DELAY_1, MEM_CTRL_MCFG2R_RD_DELAY_2, MEM_CTRL_MCFG2R_RD_DELAY_0};
    uint64_t ddrVerifyReadData[16], ddrVerifyWriteData[16];

    MEMCTRL->UCR = MEM_CTRL_UCR_POWER_DOWN;  //power down
    MEMCTRL->CLR    = 6;
    MEMCTRL->TDQSSR = 1;
    MEMCTRL->TMRDR  = 3;
    MEMCTRL->TRASR  = 11;
    MEMCTRL->TRCR   = 11;
    MEMCTRL->TRCDR  = 14;
    MEMCTRL->TRFCR  = 0x234;
    MEMCTRL->TRPR   = 0x1D;
    MEMCTRL->TRRDR  = 4;
    MEMCTRL->TWRR   = 4;
    MEMCTRL->TWTRR  = 2;
    MEMCTRL->TXPR   = 1;
    MEMCTRL->TXSRR  = 40;
    MEMCTRL->TESRR  = 20;
    MEMCTRL->UCR = MEM_CTRL_UCR_POWER_UP;  //power up
    while((MEMCTRL->USR & MEM_CTRL_USR_INIT_STATUS_Msk) != MEM_CTRL_USR_INIT_DONE)  //wait init done
    {
        if(++cnt > 10*10000)  //3ms
        {
            HAL_RCC_SystemReset();  //software reset cpu
        }
    }

    for(i=0; i<20000; i++) __NOP();  //least delay 210us, in 300MHZ of cpu0 clock delay 366us if i increase from 0 to 10000

#ifdef SRAM_SIZE_8M
    MEMCTRL->MCR = DDR_8M_CONF_PARA;
#elif SRAM_SIZE_16M
    MEMCTRL->MCR = DDR_16M_CONF_PARA;
#elif SRAM_SIZE_32M
    MEMCTRL->MCR = DDR_32M_CONF_PARA;
#elif SRAM_SIZE_64M
    MEMCTRL->MCR = DDR_64M_CONF_PARA;
#else
    #error please define SRAM_SIZE
#endif

    for(i=0; i<1000; i++) __NOP();  //latest delay 1us

    MEMCTRL->RPR = 400;
    MEMCTRL->DCMDR = (3 << MEM_CTRL_DCMDR_MEMCMD_Pos);  //NOP
    for(i = 0; i<100; i++) __NOP();
    MEMCTRL->DCMDR = 0;                                 //prechargeall
    for(i = 0; i<100; i++) __NOP();
    MEMCTRL->DCMDR = (2 << MEM_CTRL_DCMDR_MEMCMD_Pos) | MEM_CTRL_DCMDR_BANK_ADDR_1;  //enable dll
    for(i = 0; i<100; i++) __NOP();
    MEMCTRL->DCMDR = (2 << MEM_CTRL_DCMDR_MEMCMD_Pos) | (0x133U << MEM_CTRL_DCMDR_0_13_ADDR_Pos);  //reset dll, burst length 8 words, sequential, cas latency 3
    for(i = 0; i<1000; i++) __NOP();  //wait dll lock stable
    MEMCTRL->DCMDR = 0;                                 //prechargeall
    for(i = 0; i<100; i++) __NOP();
    MEMCTRL->DCMDR = (1 << MEM_CTRL_DCMDR_MEMCMD_Pos);  //autorefresh
    for(i = 0; i<100; i++) __NOP();
    MEMCTRL->DCMDR = (1 << MEM_CTRL_DCMDR_MEMCMD_Pos);  //autorefresh
    for(i = 0; i<100; i++) __NOP();
    MEMCTRL->DCMDR = (2 << MEM_CTRL_DCMDR_MEMCMD_Pos) | (0x33U << MEM_CTRL_DCMDR_0_13_ADDR_Pos);  //burst length 8 words, sequential, cas latency 3
    for(i = 0; i<100; i++) __NOP();
    MEMCTRL->DCMDR = (2 << MEM_CTRL_DCMDR_MEMCMD_Pos) | (0x33U << MEM_CTRL_DCMDR_0_13_ADDR_Pos);  //burst length 8 words, sequential, cas latency 3
    for(i = 0; i<100; i++) __NOP();

    for(uint32_t delayParIdx=0; delayParIdx<3; delayParIdx++)
    {
        MEMCTRL->MCCMDR = MEM_CTRL_MCCMDR_MEMC_CMD_PAUSE;
        for(i=0; i<1000; i++) __NOP();  //delay 36us
        MEMCTRL->MCCMDR = MEM_CTRL_MCCMDR_MEMC_CMD_CONFIG;
        for(i=0; i<1000; i++) __NOP();  //delay 36us
        MEMCTRL->MCFG2R = ddrDelay[delayParIdx] | MEM_CTRL_MCFG2R_MEM_TYPE_DDR;
        for(i=0; i<1000; i++) __NOP();  //delay 36us
        MEMCTRL->MCCMDR = MEM_CTRL_MCCMDR_MEMC_CMD_GO;

        //generate verify write data
        for(i=0; i<16; i++)
        {
            ddrVerifyWriteData[i] = (uint64_t)(i + 16*delayParIdx);
        }

        //write data
        uint64_t *pt  = (uint64_t *)0x20000000;
        for(i=0; i<16; i++)
        {
            pt[i] = ddrVerifyWriteData[i];
        }

        //read back
        pt  = (uint64_t *)0x20000000;
        for(i=0; i<16; i++)
        {
            ddrVerifyReadData[i] = pt[i];
        }

        //verify
        uint8_t dataMatchFlag = 1;
        for(i=0; i<16; i++)
        {
            if(ddrVerifyWriteData[i] != ddrVerifyReadData[i])
            {
                if(delayParIdx != 2)
                {
                    dataMatchFlag = 0;
                    break;
                }
                else
                {
                    return -1;
                }
            }
        }

        //ddr delay calibrate pass
        if(dataMatchFlag == 1)
        {
            return 0;
        }
    }
}

void DDR_Size_Verify(void)
{
    uint32_t memctrl_mcr_register_val = 0;

#ifdef SRAM_SIZE_8M
    memctrl_mcr_register_val = DDR_8M_CONF_PARA;
#elif SRAM_SIZE_16M
    memctrl_mcr_register_val = DDR_16M_CONF_PARA;
#elif SRAM_SIZE_32M
    memctrl_mcr_register_val = DDR_32M_CONF_PARA;
#elif SRAM_SIZE_64M
    memctrl_mcr_register_val = DDR_64M_CONF_PARA;
#else
    #error please define SRAM_SIZE
#endif

    assert_param(memctrl_mcr_register_val == MEMCTRL->MCR);
}

#endif
