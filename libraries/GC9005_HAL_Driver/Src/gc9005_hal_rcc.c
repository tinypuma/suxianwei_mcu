/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-18     huyt         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_RCC_MODULE_ENABLED

/**
  * @brief  Configures the system clock (SYSCLK).
  * @param  RCC_SYSCLKSource: specifies the clock source used as system clock.
  *   This parameter can be one of the following values:
  *     @arg RCC_SYSCLKSource_HSE: HSE selected as system clock
  *     @arg RCC_SYSCLKSource_PLL: PLL selected as system clock
  * @retval None
  */
__HAL_RCC_DRIVER_ATTRIBUTE void HAL_RCC_SYSCLKConfig(uint32_t RCC_SYSCLKSource)
{
    if(RCC_SYSCLKSource == RCC_SYSCLK_Source_HSE)
    {
        RCC->SYS_CTRL &= ~RCC_SYS_CTRL_CLK_SEL;
    }
    else if(RCC_SYSCLKSource == RCC_SYSCLK_Source_PLL)
    {
        RCC->SYS_CTRL &= ~RCC_SYS_CTRL_CLK_SEL;
        //clock frequency = f_in*m/n/2^od
        /*
         * 1MHz <= f_in/n <= 50MHz
         * 500MHz <= f_in*m/n <= 1500MHz
         * M>=2, N>=1
         */
        uint8_t pll_n  = 1;
        uint8_t pll_m  = 50;
        uint8_t pll_od = 0;
        RCC->SYS_PLL_CTRL |= RCC_SYS_PLL_CTRL_PLL_PDRST;
        RCC->SYS_PLL_CTRL &= ~(RCC_SYS_PLL_CTRL_PLL_M | RCC_SYS_PLL_CTRL_PLL_N | RCC_SYS_PLL_CTRL_PLL_OD | RCC_SYS_PLL_CTRL_PLL_BP);
        RCC->SYS_PLL_CTRL |= ((pll_n << RCC_SYS_PLL_CTRL_PLL_N_Pos) |
                              (pll_m << RCC_SYS_PLL_CTRL_PLL_M_Pos) |
                              (pll_od << RCC_SYS_PLL_CTRL_PLL_OD_Pos));
        for(uint32_t i = 0; i < 200; i++) __NOP();// at least 10ns
        HAL_RCC_SetCLK48();
        RCC->SYS_PLL_CTRL &= ~RCC_SYS_PLL_CTRL_PLL_PDRST;
        while(!(RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_LOCKOUT));

        RCC->SYS_CTRL |= RCC_SYS_CTRL_CLK_SEL;
    }

    for(uint32_t i = 0; i < 10000; i++) __NOP();
}
__HAL_RCC_DRIVER_ATTRIBUTE void HAL_RCC_DispConfig(uint32_t m, uint32_t n, uint32_t od, enum RCC_Disp_Pre pre)
{
    //clock frequency = f_in*m/n/2^od
    /*
     * 1MHz <= f_in/n <= 50MHz
     * 500MHz <= f_in*m/n <= 1500MHz
     * M>=2, N>=1
     */
    HAL_RCC_DISPCLKConfigEx(m, n, od);

    RCC->DISP_CTRL = (pre << RCC_DISP_CTRL_PRES0_Pos);

    for(int i = 0; i < 20000; i++)
    {
        __NOP();
    }
}
__HAL_RCC_DRIVER_ATTRIBUTE void HAL_RCC_SetCLK48(void)
{
    uint32_t pll = 0;
    pll = HAL_RCC_GetPLLCLKFreq();
    RCC->CLK48_CTRL &= ~RCC_CLK48_CTRL_PRES;
    if(pll == 720000000)
    {
        RCC->CLK48_CTRL |= (0 << RCC_CLK48_CTRL_PRES_Pos);
    } else if (pll == 960000000) {
        RCC->CLK48_CTRL |= (1 << RCC_CLK48_CTRL_PRES_Pos);
    } else if (pll == 1200000000) {
        RCC->CLK48_CTRL |= (2 << RCC_CLK48_CTRL_PRES_Pos);
    } else if (pll == 1440000000) {
        RCC->CLK48_CTRL |= (3 << RCC_CLK48_CTRL_PRES_Pos);
    } else {
        RCC->CLK48_CTRL |= (3 << RCC_CLK48_CTRL_PRES_Pos);
    }
}

/**
  * @brief  Returns the clock source used as system clock.
  * @param  None
  * @retval The clock source used as system clock. The returned value can
  *   be one of the following:
  *     - 0x0: EHS XTAL used as system clock
  *     - 0x1: PLL used as system clock
  */
uint32_t HAL_RCC_GetSYSCLKSource(void)
{
    return RCC->SYS_CTRL & RCC_SYS_CTRL_CLK_SEL;
}

/**
  * @brief  Configures the CPU clock (CPUCLK).
  * @param  CLK_Div:
  *   This parameter can be one of the following values:
  *     @arg CPU0_CLK_DIV_2
  *     @arg CPU0_CLK_DIV_3
  *     @arg CPU0_CLK_DIV_4
  *     @arg CPU0_CLK_DIV_6
  * @retval None
  */
__HAL_RCC_DRIVER_ATTRIBUTE void HAL_RCC_CPUCLKConfig(uint32_t CLK_Div)
{
    if(4 > CLK_Div)
    {
        MODIFY_REG(RCC->CPU0_CTRL, RCC_CPU0_CTRL_PRES_Msk, CLK_Div);
    }
}

void HAL_RCC_USBCLKConfig(uint32_t CLK_Div)
{

}

void HAL_RCC_PCLKConfig(uint32_t CLK_Div)
{

}

void HAL_RCC_PCLKEnable(FunctionalState NewState)
{
    if(NewState)
    {
        RCC->USB_CTRL |= RCC_USB_CTRL_CLK_EN;
    }
    else
    {
        RCC->USB_CTRL &= ~RCC_USB_CTRL_CLK_EN;
    }
}

uint32_t HAL_RCC_GetAPBClock(void)
{
    uint32_t tempreg = 0;
    uint32_t clk = 0;
    uint32_t pll = 0;
    uint32_t od = 0;

    tempreg = RCC->SYS_CTRL & RCC_SYS_CTRL_CLK_SEL;
    if(tempreg)
    {
        clk = RCC_HSE_Frequency;
        pll = clk * (RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_M) / ((RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_N) >> 8);
        od = (RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_OD) >> RCC_SYS_PLL_CTRL_PLL_OD_Pos;
        while(od)
        {
            od--;
            pll /= 2;
        }
        tempreg = ((RCC->CLK48_CTRL & RCC_CLK48_CTRL_PRES_Msk) >> RCC_CLK48_CTRL_PRES_Pos);
        if(tempreg == 0) {
            clk = pll / 15;
        }
        else if (tempreg == 1) {
            clk = pll / 20;
        }
        else if (tempreg == 2) {
            clk = pll / 25;
        }
        else if (tempreg == 3) {
            clk = pll / 30;
        }
    }
    else {
        clk = RCC_HSE_Frequency;
    }
    return clk;
}
__HAL_RCC_DRIVER_ATTRIBUTE uint32_t HAL_RCC_GetCPU0CLK(void)
{
    uint32_t source = HAL_RCC_GetSYSCLKSource();
    uint32_t clk = 0;
    if(source == RCC_SYSCLK_Source_HSE)
    {
        switch(RCC->CPU0_CTRL & RCC_CPU0_CTRL_PRES)
        {
        case CPU0_CLK_DIV_2:
            clk = RCC_HSE_Frequency/2;
            break;
        case CPU0_CLK_DIV_3:
            clk = RCC_HSE_Frequency/3;
            break;
        case CPU0_CLK_DIV_4:
            clk = RCC_HSE_Frequency/4;
            break;
        case CPU0_CLK_DIV_6:
            clk = RCC_HSE_Frequency/6;
            break;
        default:
            break;
        }
    }
    else if(source == RCC_SYSCLK_Source_PLL)
    {
        uint32_t pll = RCC_HSE_Frequency * (RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_M) / ((RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_N) >> 8);
        uint32_t od = ((RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_OD) >> RCC_SYS_PLL_CTRL_PLL_OD_Pos);
        while(od--)
        {
            pll /= 2;
        }
        switch(RCC->CPU0_CTRL & RCC_CPU0_CTRL_PRES)
        {
        case CPU0_CLK_DIV_2:
            clk = pll/2;
            break;
        case CPU0_CLK_DIV_3:
            clk = pll/3;
            break;
        case CPU0_CLK_DIV_4:
            clk = pll/4;
            break;
        case CPU0_CLK_DIV_6:
            clk = pll/6;
            break;
        default:
            break;
        }
    }
    return clk;
}
__HAL_RCC_DRIVER_ATTRIBUTE uint32_t HAL_RCC_GetSYSCLK(void)
{
    uint32_t source = HAL_RCC_GetSYSCLKSource();
    uint32_t clk = 0;

    if(source == RCC_SYSCLK_Source_HSE)
    {
        switch(RCC->CPU0_CTRL & RCC_CPU0_CTRL_PRES)
        {
        case CPU0_CLK_DIV_2:
            clk = RCC_HSE_Frequency/2/2;
            break;
        case CPU0_CLK_DIV_3:
            clk = RCC_HSE_Frequency/3/2;
            break;
        case CPU0_CLK_DIV_4:
            clk = RCC_HSE_Frequency/4/2;
            break;
        case CPU0_CLK_DIV_6:
            clk = RCC_HSE_Frequency/6/2;
            break;
        default:
            break;
        }
    } else if (source == RCC_SYSCLK_Source_PLL)
    {
        uint32_t pll = RCC_HSE_Frequency * (RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_M) / ((RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_N) >> 8);
        uint32_t od = (RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_OD) >> RCC_SYS_PLL_CTRL_PLL_OD_Pos;
        while(od--)
        {
            pll /= 2;
        }
        switch(RCC->CPU0_CTRL & RCC_CPU0_CTRL_PRES)
        {
        case CPU0_CLK_DIV_2:
            clk = pll/2/2;
            break;
        case CPU0_CLK_DIV_3:
            clk = pll/3/2;
            break;
        case CPU0_CLK_DIV_4:
            clk = pll/4/2;
            break;
        case CPU0_CLK_DIV_6:
            clk = pll/6/2;
            break;
        default:
            break;
        }
    }
    return clk;
}

uint32_t HAL_RCC_GetCPUFreq(void)
{
    return HAL_RCC_GetCPU0CLK();
}
uint32_t HAL_RCC_GetFreqofSource(uint16_t source)
{
    if(source == 0)
    {
        return HAL_RCC_GetAPBClock();
    } else if(source == 1){
        return HAL_RCC_GetSYSCLK();
    }
    return HAL_RCC_GetAPBClock();
}
/**
  * @brief  Returns the PCLK1 frequency
  * @note   Each time PCLK1 changes, this function must be called to update the
  *         right PCLK1 value. Otherwise, any configuration based on this function will be incorrect.
  * @retval PCLK1 frequency
  */
uint32_t HAL_RCC_GetPCLK1Freq(void)
{
    /* Get HCLK source and Compute PCLK1 frequency ---------------------------*/
    return HAL_RCC_GetAPBClock();
}

/**
  * @brief  Returns the PCLK2 frequency
  * @note   Each time PCLK2 changes, this function must be called to update the
  *         right PCLK2 value. Otherwise, any configuration based on this function will be incorrect.
  * @retval PCLK2 frequency
  */
uint32_t HAL_RCC_GetPCLK2Freq(void)
{
    /* Get HCLK source and Compute PCLK2 frequency ---------------------------*/
    return HAL_RCC_GetAPBClock();
}

__HAL_RCC_DRIVER_ATTRIBUTE uint32_t HAL_RCC_GetPLLCLKFreq(void)
{
    /* pll = f_in*m/n/2^od
     * 1MHz <= f_in/n <= 50MHz
     * 500MHz <= f_in*m/n <= 1500MHz
     * M>=2, N>=1
     */
    uint64_t pll = RCC_HSE_Frequency * (RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_M) / ((RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_N) >> 8);
    uint32_t od = (RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_OD) >> RCC_SYS_PLL_CTRL_PLL_OD_Pos;
    while(od--)
    {
        pll /= 2;
    }
    return (uint32_t)pll;
}

__HAL_RCC_DRIVER_ATTRIBUTE void HAL_RCC_Init_SYSPLL_DDRPLL(void)
{
    int restart_flag = 0;
    if(RCC->DDR_PLL_CTRL & (RCC_DDR_PLL_CTRL_PLL_M | RCC_DDR_PLL_CTRL_PLL_N | RCC_DDR_PLL_CTRL_PLL_OD)) //restart ,don't need do anything
    {
        restart_flag = 1;
    }
    if(RCC->SYS_PLL_CTRL & (RCC_SYS_PLL_CTRL_PLL_M | RCC_SYS_PLL_CTRL_PLL_N | RCC_SYS_PLL_CTRL_PLL_OD)) //restart ,don't need do anything
    {
        restart_flag = 1;
    } 
    if(1 == restart_flag)
    {
        HAL_RCC_GetSYSCLK();
        return;
    }
    //clock frequency = f_in*m/n/2^od
    /*
     * 1MHz <= f_in/n <= 50MHz
     * 500MHz <= f_in*m/n <= 1500MHz
     * M>=2, N>=1
     */
    uint8_t pll_n = 1;
    uint8_t pll_m = 50;
    uint8_t pll_od = 0;
    RCC->SYS_PLL_CTRL |= RCC_SYS_PLL_CTRL_PLL_PDRST;
    RCC->SYS_PLL_CTRL &= ~(RCC_SYS_PLL_CTRL_PLL_M | RCC_SYS_PLL_CTRL_PLL_N | RCC_SYS_PLL_CTRL_PLL_OD | RCC_SYS_PLL_CTRL_PLL_BP);
    RCC->SYS_PLL_CTRL |= ((pll_n << RCC_SYS_PLL_CTRL_PLL_N_Pos) |
                          (pll_m << RCC_SYS_PLL_CTRL_PLL_M_Pos) |
                          (pll_od << RCC_SYS_PLL_CTRL_PLL_OD_Pos));
    for(int i = 0; i < 200; i++) __NOP();  // at least 10ns
    HAL_RCC_SetCLK48();
    RCC->SYS_PLL_CTRL &= ~RCC_SYS_PLL_CTRL_PLL_PDRST;

    //config DDR PLL
    //clock frequency = f_in*m/n/2^od
    /*
     * 1MHz <= f_in/n <= 50MHz
     * 500MHz <= f_in*m/n <= 1500MHz
     * M>=2, N>=1
     */
    pll_n = 1;
    pll_m = 32;
    pll_od = 1;
    RCC->DDR_PLL_CTRL |= RCC_DDR_PLL_CTRL_PLL_PDRST;
    RCC->DDR_PLL_CTRL &= ~(RCC_DDR_PLL_CTRL_PLL_M | RCC_DDR_PLL_CTRL_PLL_N | RCC_DDR_PLL_CTRL_PLL_OD | RCC_DDR_PLL_CTRL_PLL_BP);
    RCC->DDR_PLL_CTRL |= ((pll_n << RCC_DDR_PLL_CTRL_PLL_N_Pos) |
                          (pll_m << RCC_DDR_PLL_CTRL_PLL_M_Pos) |
                          (pll_od << RCC_DDR_PLL_CTRL_PLL_OD_Pos));

    for(int i = 0; i < 200; i++) __NOP();  // at least 10ns
    RCC->DDR_PLL_CTRL &= ~RCC_DDR_PLL_CTRL_PLL_PDRST;
    while(!(RCC->SYS_PLL_CTRL & RCC_SYS_PLL_CTRL_PLL_LOCKOUT));
    RCC->SYS_CTRL |= RCC_SYS_CTRL_CLK_SEL;
    while(!(RCC->DDR_PLL_CTRL & RCC_DDR_PLL_CTRL_PLL_LOCKOUT));
    /* DDR_CLK gived, you can initialize DDR then.*/    
}

__HAL_RCC_DRIVER_ATTRIBUTE void HAL_RCC_DDRCLKConfig(void)
{
    //config DDR PLL
    //clock frequency = f_in*m/n/2^od
    /*
     * 1MHz <= f_in/n <= 50MHz
     * 500MHz <= f_in*m/n <= 1500MHz
     * M>=2, N>=1
     */
    uint8_t pll_n  = 1;
    uint8_t pll_m  = 30;
    uint8_t pll_od = 2;
    uint32_t cnt = 0;

    __HAL_RCC_DDR_CLK_OFF();

    if(RCC->DDR_PLL_CTRL & (RCC_DDR_PLL_CTRL_PLL_M | RCC_DDR_PLL_CTRL_PLL_N | RCC_DDR_PLL_CTRL_PLL_OD)) //restart, don't need do anything
    {
        return;
    }

    RCC->DDR_PLL_CTRL |= RCC_DDR_PLL_CTRL_PLL_PDRST;

    for(uint32_t i=0; i<10000; i++) __NOP();

    RCC->DDR_PLL_CTRL &= ~(RCC_DDR_PLL_CTRL_PLL_M | RCC_DDR_PLL_CTRL_PLL_N | RCC_DDR_PLL_CTRL_PLL_OD | RCC_DDR_PLL_CTRL_PLL_BP);
    RCC->DDR_PLL_CTRL |= ((pll_n << RCC_DDR_PLL_CTRL_PLL_N_Pos) |
                          (pll_m << RCC_DDR_PLL_CTRL_PLL_M_Pos) |
                          (pll_od << RCC_DDR_PLL_CTRL_PLL_OD_Pos));

    for(int i=0; i<200; i++) __NOP();  // at least 10ns

    RCC->DDR_PLL_CTRL &= ~RCC_DDR_PLL_CTRL_PLL_PDRST;

    __HAL_RCC_DDR_CLK_ON();

    while(!(RCC->DDR_PLL_CTRL & RCC_DDR_PLL_CTRL_PLL_LOCKOUT))
    {
        if(++cnt > 10*10000)  //3ms
        {
            HAL_RCC_SystemReset();  //software reset cpu
        }
    }

    for(uint32_t i=0; i<10000; i++) __NOP();
}

void HAL_RCC_DISPCLKConfig(void)
{
    //config Display PLL
    //clock frequency = f_in*m/n/2^od
    /*
     * 1MHz <= f_in/n <= 50MHz
     * 500MHz <= f_in*m/n <= 1500MHz
     * M>=2, N>=1
     */
    HAL_RCC_DISPCLKConfigEx(100, 3, 1);
}

void HAL_RCC_DISPCLKConfigEx(uint32_t m, uint32_t n, uint32_t od)
{
    //config Display PLL
    //clock frequency = f_in*m/n/2^od
    /*
     * 1MHz <= f_in/n <= 50MHz
     * 500MHz <= f_in*m/n <= 1500MHz
     * M>=2, N>=1
     */
    uint8_t pll_n = n;
    uint8_t pll_m = m;
    uint8_t pll_od = od;

    RCC->DISP_PLL_CTRL |= RCC_DISP_PLL_CTRL_PLL_PDRST;
    RCC->DISP_PLL_CTRL &= ~(RCC_DISP_PLL_CTRL_PLL_M | RCC_DISP_PLL_CTRL_PLL_N | RCC_DISP_PLL_CTRL_PLL_OD | RCC_DISP_PLL_CTRL_PLL_BP);
    RCC->DISP_PLL_CTRL |= ((pll_n << RCC_DISP_PLL_CTRL_PLL_N_Pos) |
                          (pll_m << RCC_DISP_PLL_CTRL_PLL_M_Pos) |
                          (pll_od << RCC_DISP_PLL_CTRL_PLL_OD_Pos));

    RCC->DISP_PLL_CTRL |= RCC_DISP_PLL_CTRL_PLL_PDRST;
    int count = 0;
    while(count++ < 200) // at least 10ns
    {
        __NOP();
    }
    RCC->DISP_PLL_CTRL &= ~RCC_DISP_PLL_CTRL_PLL_PDRST;
    while(!(RCC->DISP_PLL_CTRL & RCC_DISP_PLL_CTRL_PLL_LOCKOUT));
}

void HAL_RCC_SetDISPCLK(uint32_t pre)
{
    if(pre > 7)
    {
        pre = 7;
    }

    // display pll 48MHz
    uint32_t tmpReg = RCC->DISP_CTRL;
    tmpReg &= ~(RCC_DISP_CTRL_PRES0 | RCC_DISP_CTRL_PRES1);
    tmpReg |= pre;
    RCC->DISP_CTRL = tmpReg;
}

void HAL_RCC_EnableCPU1CLK(void)
{
    RCC->CPU1_CTRL |= RCC_CPU1_CTRL_CLK_EN;
}

void HAL_RCC_DisableCPU1CLK(void)
{
    RCC->CPU1_CTRL &= ~RCC_CPU1_CTRL_CLK_EN;
}

/* if arg==TRUE, this RAM will be used by CPU0.
 * if arg==FALSE, this RAM will be used by DLA.
 */
void HAL_RCC_Set_No_DLA_RAM(uint8_t arg)
{
    if(arg == TRUE)
    {
        RCC->NO_DLA_RAM_CTRL |= RCC_NO_DLA_RAM_CTRL;
    }
    else
    {
        RCC->NO_DLA_RAM_CTRL &= ~RCC_NO_DLA_RAM_CTRL;
    }
}

/*   
void HAL_RCC_SetSPI0PreDiv(uint32_t div)
{
    if(div <= APBtoSPI_PRE_DIV128)
    {
         RCC->SPI0_CTRL = div;
    }
}

void HAL_RCC_SetSPI1PreDiv(uint32_t div)
{
    if(div <= APBtoSPI_PRE_DIV128)
    {
         RCC->SPI1_CTRL = div;
    }
}


void HAL_RCC_SetSPI2PreDiv(uint32_t div)
{
    if(div <= APBtoSPI_PRE_DIV128)
    {
         RCC->SPI2_CTRL = div;
    }
}

void HAL_RCC_SetSPI3PreDiv(uint32_t div)
{
    if(div <= APBtoSPI_PRE_DIV128)
    {
         RCC->SPI3_CTRL = div;
    }
}

void HAL_RCC_SetSPI4PreDiv(uint32_t div)
{
    if(div <= APBtoSPI_PRE_DIV128)
    {
         RCC->SPI4_CTRL = div;
    }
}
*/

void HAL_RCC_ResetDDR(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_DDR);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_DDR;
}

void HAL_RCC_ResetI2S(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_I2S);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_I2S;
}

void HAL_RCC_ResetCANFD0(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_FD_CAN0);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_FD_CAN0;
}

void HAL_RCC_ResetCANFD1(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_FD_CAN1);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_FD_CAN1;
}

void HAL_RCC_ResetH264(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_H264);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_H264;
}

void HAL_RCC_ResetQSPI(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_QSPI);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_QSPI;
}

void HAL_RCC_ResetSD(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_SD);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_SD;
}

void HAL_RCC_ResetUSB(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_USB);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_USB;
}

void HAL_RCC_ResetSPI0(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_SPI0);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_SPI0;
}

void HAL_RCC_ResetSPI1(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_SPI1);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_SPI1;
}

void HAL_RCC_ResetSPI2(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_SPI2);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_SPI2;
}

void HAL_RCC_ResetSPI3(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_SPI3);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_SPI3;
}

void HAL_RCC_ResetSPI4(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_SPI4);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_SPI4;
}

void HAL_RCC_ResetDISP(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_DISP);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_DISP;
}

void HAL_RCC_ResetI2C0(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_I2C0);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_I2C0;
}

void HAL_RCC_ResetI2C1(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_I2C1);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_I2C1;
}

void HAL_RCC_ResetI2C2(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_I2C2);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_I2C2;
}

void HAL_RCC_ResetI2C3(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_I2C3);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_I2C3;
}

void HAL_RCC_ResetCAN0(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_CAN0);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_CAN0;
}

void HAL_RCC_ResetCAN1(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_CAN1);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_CAN1;
}

void HAL_RCC_ResetDC(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_DC);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_DC;
}

void HAL_RCC_ResetUSB1(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_USB);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_USB;
}

void HAL_RCC_ResetUSB2(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_USB2);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_USB2;
}

void HAL_RCC_ResetCPU1SYS(void)
{
    RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_CPU1);
    RCC->RSTN_CTRL |= RCC_RSTN_CTRL_CPU1;
}

void HAL_RCC_ResetWDG(void)
{
    RCC->WDG_CTRL &= (~RCC_WDG_SPEED_UP);
}

void HAL_RCC_SetADC0PreDiv(uint32_t div)
{
    if(div <= APBtoADC_PRE_DIV128)
    {
         RCC->ADC0_CTRL = div;
    }
}

void HAL_RCC_SetADC1PreDiv(uint32_t div)
{
    if(div <= APBtoADC_PRE_DIV128)
    {
         RCC->ADC1_CTRL = div;
    }
}

void HAL_RCC_SetSPI0PreDiv(uint32_t div)
{
    if(div <= APBtoSPI_PRE_DIV128)
    {
        RCC->SPI0_CTRL = div;
    }
}

void HAL_RCC_SetSPI1PreDiv(uint32_t div)
{
    if(div <= APBtoSPI_PRE_DIV128)
    {
        RCC->SPI1_CTRL = div;
    }
}

void HAL_RCC_SetSPI2PreDiv(uint32_t div)
{
    if(div <= APBtoSPI_PRE_DIV128)
    {
        RCC->SPI2_CTRL = div;
    }
}

void HAL_RCC_SetSPI3PreDiv(uint32_t div)
{
    if(div <= APBtoSPI_PRE_DIV128)
    {
        RCC->SPI3_CTRL = div;
    }
}

void HAL_RCC_SetSPI4PreDiv(uint32_t div)
{
    if(div <= APBtoSPI_PRE_DIV128)
    {
        RCC->SPI4_CTRL = div;
    }
}

__HAL_RCC_DRIVER_ATTRIBUTE void RCC_QSPICLKConfig(uint32_t CLK_Div)
{
    uint32_t temp = 0;
    if(CLK_Div <= RCC_QSPI_CLK_DIV10)
    {
        temp = (CLK_Div << 1);
        temp |= RCC_QSPI_CLK_EN;
        RCC->QSPI_CTRL = temp;
    }
}

void HAL_RCC_EnableH264CLK(void)
{
    RCC->H264_CTRL |= RCC_H264_CTRL_CLK_EN;
}

void HAL_RCC_SetH264PreDiv(uint32_t div)
{
    if(div <= 3)
    {
        RCC->H264_CTRL &= ~RCC_H264_CTRL_PRES_Msk;
        RCC->H264_CTRL |= div;
    }
}

void HAL_RCC_EnableUSB1CLK(void)
{
    RCC->USB_CTRL |= (RCC_USB_CTRL_CLK_EN | RCC_USB_CTRL_VBUSSES);
}

void HAL_RCC_EnableUSB2CLK(void)
{
    RCC->USB_CTRL |= RCC_USB_CTRL_12_CLK_EN;
}

void HAL_RCC_DisableUSB2CLK(void)
{
    RCC->USB_CTRL &= ~RCC_USB_CTRL_12_CLK_EN;
}

/**
  * @brief  Returns the AHB frequency
  * @retval AHB frequency
  */
uint32_t HAL_RCC_GetAHBClock(void)
{
    return HAL_RCC_GetSYSCLK();
}
uint32_t HAL_RCC_GetCANFDCLKFreq(uint8_t div)
{
    uint32_t pll = 0;
    uint32_t f_clock = 0;
    pll = HAL_RCC_GetPLLCLKFreq();
    switch(div)
    {
        case BSP_CANFD_PRESCALER_18:
            f_clock = pll/18;
        break;
        case BSP_CANFD_PRESCALER_24:
            f_clock = pll/24;
        break;
        case BSP_CANFD_PRESCALER_30:
            f_clock = pll/30;
        break;
        case BSP_CANFD_PRESCALER_36:
            f_clock = pll/36;
        break;
        default:
        break;
    }
    return f_clock;
}

void HAL_RCC_ConfigI2SCLK(uint32_t audioFreq, uint32_t byte_cycles)
{
    /*
     * fs=48K
     * SCLK=2*fs*16
     * MCLK=256*fs
     * */
    /* the first colunm is different frequences of sys_pll.
     * the first raw is different frequences of sampling.
     * reference div0/div1/div2 divide values list:
     * I2S CLK = PLL/div0/div1/div2/8
     * div0 7/13/16/17
     * div1 1/2/3/5/7/9/11/13
     * div1 1/2/3/4/5/6/7/8
     * -------------------------------------------------------------------------------------------------------------------------------------
     *          |   48K         |   44.1K       |   32K         |   24K         |   16K         |   12K         |   11.025K |   8K
     * -------------------------------------------------------------------------------------------------------------------------------------
     *  720M    |   7/1/4   x   |   16/2/1      |   7/2/3   x   |   7/2/4   x   |   17/5/1  x   |   13/9/1      |   16/2/4  |   16/11/1
     * -------------------------------------------------------------------------------------------------------------------------------------
     *  960M    |   13/3/1      |   7/2/3       |   7/2/4   x   |   13/3/2      |   13/3/3      |   13/3/4      |   17/5/2  |   13/9/2
     * -------------------------------------------------------------------------------------------------------------------------------------
     *  1200M   |   7/7/1       |   13/2/2  x   |   7/5/2   x   |   7/7/2       |   7/7/3       |   13/5/3      |   7/5/6   |   7/7/6
     * -------------------------------------------------------------------------------------------------------------------------------------
     *  1440M   |   7/2/4   x   |   16/2/2      |   17/5/1  x   |   13/9/1      |   16/11/1     |   13/9/2      |   17/5/3  |   16/11/2
     * -------------------------------------------------------------------------------------------------------------------------------------
     */
    uint8_t tempreg;
    uint32_t pll_frequency = HAL_RCC_GetPLLCLKFreq();
    assert_param(pll_frequency == RCC_PLL_FREQ0 ||
                 pll_frequency == RCC_PLL_FREQ1 ||
                 pll_frequency == RCC_PLL_FREQ2 ||
                 pll_frequency == RCC_PLL_FREQ3);
    I2S_DIV0_TypeDef div0 = I2S_DIV_Invalid;
    I2S_DIV1_TypeDef div1 = I2S_DIV_Invalid;
    I2S_DIV2_TypeDef div2 = I2S_DIV_Invalid;
    switch(audioFreq)
    {
        case I2S_AUDIOFREQ_8K:
        {
            switch (pll_frequency)
            {
                case PLL_CLK_720M:
                    div0 = I2S_DIV0_16;
                    div1 = I2S_DIV1_11;
                    div2 = I2S_DIV2_1;
                    break;
                case PLL_CLK_960M:
                    div0 = I2S_DIV0_13;
                    div1 = I2S_DIV1_9;
                    div2 = I2S_DIV2_2;
                    break;
                case PLL_CLK_1200M:
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_7;
                    div2 = I2S_DIV2_6;
                    break;
                case PLL_CLK_1440M:
                    break;
                    div0 = I2S_DIV0_16;
                    div1 = I2S_DIV1_11;
                    div2 = I2S_DIV2_2;
                default:
                    break;
            }
        }break;
        case I2S_AUDIOFREQ_11K:
        {
            switch (pll_frequency)
            {
                case PLL_CLK_720M:
                    div0 = I2S_DIV0_16;
                    div1 = I2S_DIV1_2;
                    div2 = I2S_DIV2_4;
                    break;
                case PLL_CLK_960M:
                    div0 = I2S_DIV0_17;
                    div1 = I2S_DIV1_5;
                    div2 = I2S_DIV2_2;
                    break;
                case PLL_CLK_1200M:
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_5;
                    div2 = I2S_DIV2_6;
                    break;
                case PLL_CLK_1440M:
                    break;
                    div0 = I2S_DIV0_17;
                    div1 = I2S_DIV1_5;
                    div2 = I2S_DIV2_3;
                default:
                    break;
            }
        }break;
        case I2S_AUDIOFREQ_12K:
        {
            switch (pll_frequency)
            {
                case PLL_CLK_720M:
                    div0 = I2S_DIV0_16;
                    div1 = I2S_DIV1_1;
                    div2 = I2S_DIV2_7;
                    break;
                case PLL_CLK_960M:
                    div0 = I2S_DIV0_17;
                    div1 = I2S_DIV1_9;
                    div2 = I2S_DIV2_1;
                    break;
                case PLL_CLK_1200M:
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_7;
                    div2 = I2S_DIV2_4;
                    break;
                case PLL_CLK_1440M:
                    break;
                    div0 = I2S_DIV0_16;
                    div1 = I2S_DIV1_7;
                    div2 = I2S_DIV2_2;
                default:
                    break;
            }
        }break;
        case I2S_AUDIOFREQ_16K:
        {
            switch (pll_frequency)
            {
                case PLL_CLK_720M:
                    div0 = I2S_DIV0_17;
                    div1 = I2S_DIV1_5;
                    div2 = I2S_DIV2_1;
                    break;
                case PLL_CLK_960M:
                    div0 = I2S_DIV0_13;
                    div1 = I2S_DIV1_3;
                    div2 = I2S_DIV2_3;
                    break;
                case PLL_CLK_1200M:
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_7;
                    div2 = I2S_DIV2_3;
                    break;
                case PLL_CLK_1440M:
                    break;
                    div0 = I2S_DIV0_16;
                    div1 = I2S_DIV1_11;
                    div2 = I2S_DIV2_1;
                default:
                    break;
            }
        }break;
        case I2S_AUDIOFREQ_22K:
        {
            switch (pll_frequency)
            {
                case PLL_CLK_720M:
                    div0 = I2S_DIV0_16;
                    div1 = I2S_DIV1_2;
                    div2 = I2S_DIV2_2;
                    break;
                case PLL_CLK_960M:
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_2;
                    div2 = I2S_DIV2_6;
                    break;
                case PLL_CLK_1200M:
                    div0 = I2S_DIV0_13;
                    div1 = I2S_DIV1_2;
                    div2 = I2S_DIV2_4;
                    break;
                case PLL_CLK_1440M:
                    break;
                    div0 = I2S_DIV0_16;
                    div1 = I2S_DIV1_2;
                    div2 = I2S_DIV2_4;
                default:
                    break;
            }
        }break;
        case I2S_AUDIOFREQ_32K:
        {
            switch (pll_frequency)
            {
                case PLL_CLK_720M:
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_2;
                    div2 = I2S_DIV2_3;
                    break;
                case PLL_CLK_960M:
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_2;
                    div2 = I2S_DIV2_4;
                    break;
                case PLL_CLK_1200M:
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_5;
                    div2 = I2S_DIV2_2;
                    break;
                case PLL_CLK_1440M:
                    break;
                    div0 = I2S_DIV0_17;
                    div1 = I2S_DIV1_5;
                    div2 = I2S_DIV2_1;
                default:
                    break;
            }
        }break;
        case I2S_AUDIOFREQ_44K:
        {
            switch (pll_frequency)
            {
                case PLL_CLK_720M:
                    div0 = I2S_DIV0_16;
                    div1 = I2S_DIV1_2;
                    div2 = I2S_DIV2_1;
                    break;
                case PLL_CLK_960M:
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_2;
                    div2 = I2S_DIV2_3;
                    break;
                case PLL_CLK_1200M:
                    div0 = I2S_DIV0_13;
                    div1 = I2S_DIV1_2;
                    div2 = I2S_DIV2_2;
                    break;
                case PLL_CLK_1440M:
                    break;
                    div0 = I2S_DIV0_16;
                    div1 = I2S_DIV1_2;
                    div2 = I2S_DIV2_2;
                default:
                    break;
            }
        }break;
        case I2S_AUDIOFREQ_48K:
        {
            switch (pll_frequency)
            {
                case PLL_CLK_720M:
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_1;
                    div2 = I2S_DIV2_4;
                    break;
                case PLL_CLK_960M:
                    div0 = I2S_DIV0_13;
                    div1 = I2S_DIV1_3;
                    div2 = I2S_DIV2_1;
                    break;
                case PLL_CLK_1200M:
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_7;
                    div2 = I2S_DIV2_1;
                    break;
                case PLL_CLK_1440M:
                    break;
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_2;
                    div2 = I2S_DIV2_4;
                default:
                    break;
            }
        }break;
        case I2S_AUDIOFREQ_96K:
        {
            switch (pll_frequency)
            {
                case PLL_CLK_720M:
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_1;
                    div2 = I2S_DIV2_2;
                    break;
                case PLL_CLK_960M:
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_3;
                    div2 = I2S_DIV2_1;
                    break;
                case PLL_CLK_1200M:
                    div0 = I2S_DIV0_16;
                    div1 = I2S_DIV1_3;
                    div2 = I2S_DIV2_1;
                    break;
                case PLL_CLK_1440M:
                    break;
                    div0 = I2S_DIV0_7;
                    div1 = I2S_DIV1_2;
                    div2 = I2S_DIV2_2;
                default:
                    break;
            }
        }break;
        default:
            assert_param(0);
            break;
    }
    assert_param(div0 != I2S_DIV_Invalid &&
                 div1 != I2S_DIV_Invalid &&
                 div2 != I2S_DIV_Invalid);
    __HAL_RCC_I2S_SET_DIV(div0, div1, div2);
}
HAL_StatusTypeDef HAL_RCC_ConfigSPICLK(uint8_t id, uint32_t hz, uint16_t *cpsdvr, uint16_t *scr)
{
    /* bitrate = Fspiclk/(CPSDVR*(1 + SCR))
     * */
    uint32_t freq = (uint32_t)HAL_RCC_GetAPBClock();
    uint32_t div = 0;
    uint16_t temp_cpsdvr = 0;
    uint16_t temp_scr = 0;
    uint8_t div_src = 1;

    for(int index = 0; index <= 7; index++)
    {
        div_src = 1;
        for(int count = 0; count < index; count++)
        {
            div_src *= 2;
        }
        div = (freq/div_src/hz);
        for(int i = 2; i <= 254; i+=2)
        {
            temp_scr = div/i - 1;
            if(temp_scr <= 255)
            {
                temp_cpsdvr = i;
                break;
            }
        }
        if(((temp_cpsdvr >= 2) && (temp_cpsdvr <= 254)) && (temp_scr <= 0xFF))
        {
            div_src = index;
            goto __exit;
        }
    }
    return HAL_ERROR;
__exit:
    //baudrate = Fspiclk / (CPSDVR * (1 + SCR))
    *cpsdvr = temp_cpsdvr; // Clock predivision coefficient Value range 2-254, only Even number
    *scr = temp_scr;       // Value range 0-255
    /* Reset */
    switch (id) {
    case 0:{
        HAL_RCC_ResetSPI0();
        /* Set clock divider */
        HAL_RCC_SetSPI0PreDiv(div_src);
    }break;
    case 1:{
        HAL_RCC_ResetSPI1();
        /* Set clock divider */
        HAL_RCC_SetSPI1PreDiv(div_src);
    }break;
    case 2:{
        HAL_RCC_ResetSPI2();
        /* Set clock divider */
        HAL_RCC_SetSPI2PreDiv(div_src);
    }break;
    case 3:{
        HAL_RCC_ResetSPI3();
        /* Set clock divider */
        HAL_RCC_SetSPI3PreDiv(div_src);
    }break;
    case 4:{
        HAL_RCC_ResetSPI4();
        /* Set clock divider */
        HAL_RCC_SetSPI4PreDiv(div_src);
    }break;
        default: assert_param(0);
            break;
    }
    return HAL_OK;
}
#ifdef CHIP_100PINS
void HAL_RCC_EnableCodecGroup(uint8_t group)
{
    switch(group)
    {
    case 0: CODEC->POWER.value |= 0x00010F07;
    case 1: CODEC->POWER.value |= 0x00000100;
    case 2: CODEC->POWER.value |= 0x00000200;
    case 3: CODEC->POWER.value |= 0x00000400;
    default: break;
    }
}
void HAL_RCC_DisableCodecGroup(uint8_t group)
{
    switch(group)
    {
    case 0: CODEC->POWER.value &= ~0x00010F07;
    case 1: CODEC->POWER.value &= ~0x00000100;
    case 2: CODEC->POWER.value &= ~0x00000200;
    case 3: CODEC->POWER.value &= ~0x00000400;
    default: break;
    }
}
#endif /* CHIP_100PINS */

#endif /* HAL_RCC_MODULE_ENABLED */
