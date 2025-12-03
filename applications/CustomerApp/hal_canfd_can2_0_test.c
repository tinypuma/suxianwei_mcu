#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include "main.h"
#include "gc90xx_hal_conf.h"
//特别注意：使用V2.0的开发板进行CAN通信测试需要将TJA1042这个芯片的STB引脚拉低，否则数据无法正常收发
//标准帧0x7F0~0x7FF；扩展帧：0x1FC00000~0x1FFFFFFF用户不可以使用

#define TEST_CANx    2
//CANFD0 2
//CANFD1 3

#define TEST_CANx_MODE    0x10
//阻塞：TX 0x00  RX 0x01 TXRX 0x02
//中断：TX 0x10  RX 0x11 TXRX 0x12

#define TEST_CANFD_StdId_x            0x70
#define TEST_CANFD_ExtId_x            0x1313
#define TEST_CANFD_BAUDRATE_LAST      CANFD_BAUDRATE_250kbps  //做CAN使用时，只需修改此处波特率
#define TEST_CANFD_BAUDRATE_FAST      CANFD_BAUDRATE_2mbps    //做CAN使用时，修改此处不影响
#define TEST_CANFD_ID_STD_EXT          CANFD_ID_STD    //CANFD_ID_STD CANFD_ID_EXT
#define TEST_CANFD_RTR_x               CANFD_RTR_DATA  //CANFD_RTR_DATA CANFD_RTR_REMOTE
#define TEST_CANFD_DLC_x               CANFD_DLC_8     //CANFD_DLC_8    CANFD_DLC_64
#define TEST_CANFD_Frame_CANx          CANFD_Frame_CAN20 //CANFD_Frame_CAN20  CANFD_Frame_CANFD
#define TEST_CANFD_BRS_x               CANFD_BRS_Disable  //CANFD_BRS_Enable  CANFD_BRS_Disable

#define TEST_TX_INTERFACE              1    //0:HAL_CANFD_AddTxMessage   1:HAL_CANFD_TxPrimaryMessage

static CANFD_MsgTypeDef tx_msg;
static CANFD_MsgTypeDef rx_msg;
static CANFD_FilterTypeDef filter;
static CANFD_FilterTypeDef filter2;
static CANFD_FilterTypeDef filter3;
#if TEST_CANx == 2
static CANFD_HandleTypeDef hcanfd = {.Instance = CANFD0};
#elif TEST_CANx == 3
static CANFD_HandleTypeDef hcanfd = {.Instance = CANFD1};
#else
#endif

#if TEST_CANx_MODE == 0x10 || TEST_CANx_MODE == 0x11 || TEST_CANx_MODE == 0x12
static uint16_t canfd_error_cnt = 0;
static uint16_t canfd_buserror_cnt = 0;

static uint16_t canfd_tx_sec_complete_cnt = 0;
static uint16_t canfd_tx_pri_complete_cnt = 0;
static uint16_t canfd_rxcomplete_cnt = 0;

static void CANFD_ErrorCallback(CANFD_HandleTypeDef *handle_canfd)
{
    canfd_error_cnt++;
}

static void CANFD_BusErrorCallback(CANFD_HandleTypeDef *handle_canfd)
{
    canfd_buserror_cnt++;
}
static void CANFD_TX_SEC_ComCallback(CANFD_HandleTypeDef *handle_canfd)
{
    canfd_tx_sec_complete_cnt++;
}
static void CANFD_TX_PRI_ComCallback(CANFD_HandleTypeDef *handle_canfd)
{
    canfd_tx_pri_complete_cnt++;
}

static void CANFD_RXMSGCallback(CANFD_HandleTypeDef *handle_canfd)
{
    uint8_t ret = 0;
    uint8_t i = 0;
    canfd_rxcomplete_cnt++;
    //接收
    rt_memset(&rx_msg, 0, sizeof(rx_msg));    //每次清楚一下数据，不可省略
    ret = HAL_CANFD_GetRxMessage_IT(&hcanfd, &rx_msg);

#if   TEST_CANx_MODE == 0x11
    if( ret == HAL_OK)
    {
        rt_kprintf("ret=%d,rx pass\n",ret);
        if(rx_msg.IDE == CANFD_ID_STD)
        {
            rt_kprintf("StdId=%d IDE=%d RTR=%d DLC=%d FDF=%d BRS=%d Timestamp=%d\n",rx_msg.StdId,rx_msg.IDE,rx_msg.RTR,rx_msg.DLC,rx_msg.FDF,rx_msg.BRS,rx_msg.Timestamp);
        }
        else if(rx_msg.IDE == CANFD_ID_EXT)
        {
            rt_kprintf("ExtId=%d IDE=%d RTR=%d DLC=%d FDF=%d BRS=%d Timestamp=%d\n",rx_msg.ExtId,rx_msg.IDE,rx_msg.RTR,rx_msg.DLC,rx_msg.FDF,rx_msg.BRS,rx_msg.Timestamp);
        }
        else
        {
            rt_kprintf("rx ng\n");
        }

        for(i = 0; i < rx_msg.DLC; i++)
        {
            rt_kprintf("rx_msg.Data[%d]=0x%x\n",i,rx_msg.Data[i]);
        }
    }
    else
    {
        rt_kprintf("ret=%d,rx ng\n",ret);
    }
#elif TEST_CANx_MODE == 0x12
#if(TEST_TX_INTERFACE)
        ret = HAL_CANFD_TxPrimaryMessage(&hcanfd, &rx_msg, HAL_MAX_DELAY);
        if(ret == HAL_OK)
        {
            rt_kprintf("ret=%d,canfd_tx_pri_complete_cnt=%d,canfd_error_cnt,canfd_buserror_cnt,tx pass\n",ret, canfd_tx_pri_complete_cnt,canfd_error_cnt,canfd_buserror_cnt);
        }
        else
        {
            rt_kprintf("ret=%d,tx ng\n",ret);
        }
#else
        ret = HAL_CANFD_AddTxMessage(&hcanfd, &rx_msg);
        if(ret == HAL_OK)
        {
            rt_kprintf("ret=%d,canfd_tx_sec_complete_cnt=%d,canfd_error_cnt,canfd_buserror_cnttx, pass\n",ret, canfd_tx_sec_complete_cnt,canfd_error_cnt,canfd_buserror_cnt);
        }
        else
        {
            rt_kprintf("ret=%d,tx ng\n",ret);
        }
#endif
#endif
}

static void TEST_CANFD0_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_CANFD_IRQHandler(&hcanfd);

    /* leave interrupt */
    rt_interrupt_leave();
}
static void TEST_CANFD1_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_CANFD_IRQHandler(&hcanfd);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif

#if TEST_CANx_MODE == 0x12
static void CANFD_TXRXTest_IT(void)    //单片机先接收后发送
{
    rt_kprintf("rxtx test start\n");
    // nothing to do
}
#elif TEST_CANx_MODE == 0x10
static void CANFD_TXTest_IT(void)      //单片机仅发送
{
    rt_kprintf("tx test start\n");
    uint8_t ret = 0;
        uint8_t dat = 0;

        tx_msg.StdId = TEST_CANFD_StdId_x;
        tx_msg.ExtId = TEST_CANFD_ExtId_x;
        tx_msg.IDE = TEST_CANFD_ID_STD_EXT;
        tx_msg.RTR = TEST_CANFD_RTR_x;
        tx_msg.DLC = TEST_CANFD_DLC_x;
        tx_msg.FDF = TEST_CANFD_Frame_CANx;
        tx_msg.BRS = TEST_CANFD_BRS_x;

        tx_msg.Data[0] = 0x12;
        tx_msg.Data[1] = 0x34;
        tx_msg.Data[2] = 0x56;
        tx_msg.Data[3] = 0x78;
        tx_msg.Data[4] = 0x90;
        tx_msg.Data[5] = 0x12;
        tx_msg.Data[6] = 0x34;

        rt_memset(&tx_msg.Data[8], 0x3C, 56);

        tx_msg.Timestamp = 0;
        while(1)
        {
            tx_msg.Data[7] = dat++;

    #if(TEST_TX_INTERFACE)
            ret = HAL_CANFD_TxPrimaryMessage(&hcanfd, &tx_msg, HAL_MAX_DELAY);
            if(ret == HAL_OK)
            {
                 rt_kprintf("ret=%d,canfd_tx_pri_complete_cnt=%d,canfd_error_cnt,canfd_buserror_cnt,tx pass\n",ret, canfd_tx_pri_complete_cnt,canfd_error_cnt,canfd_buserror_cnt);
            }
            else
            {
                 rt_kprintf("ret=%d,tx ng\n",ret);
            }
    #else
            ret = HAL_CANFD_AddTxMessage(&hcanfd, &tx_msg);
            if(ret == HAL_OK)
            {
                 rt_kprintf("ret=%d,canfd_tx_sec_complete_cnt=%d,canfd_error_cnt,canfd_buserror_cnttx,tx pass\n",ret, canfd_tx_sec_complete_cnt,canfd_error_cnt,canfd_buserror_cnt);
            }
            else
            {
                rt_kprintf("ret=%d,tx ng\n",ret);
            }
    #endif
            rt_thread_mdelay(500);
        }
}
#elif TEST_CANx_MODE == 0x11
static void CANFD_RXTest_IT(void)      //单片机仅接收
{
    rt_kprintf("rx test start\n");
    // nothing to do
}
#elif TEST_CANx_MODE == 0x02
static void CANFD_TXRXTest(void)       //单片机先接收后发送
{
    uint8_t ret = 0;

    while(1)
    {
        rt_memset(&rx_msg, 0, sizeof(rx_msg));    //每次清楚一下数据
        ret = HAL_CANFD_GetRxMessage(&hcanfd, &rx_msg, HAL_MAX_DELAY);
        if(ret == HAL_OK)
        {
            rt_kprintf("ret=%d,rx pass\n", ret);
        }
        else
        {
            rt_kprintf("ret=%d,rx ng\n", ret);
        }

#if(TEST_TX_INTERFACE)
        ret = HAL_CANFD_TxPrimaryMessage(&hcanfd, &rx_msg, HAL_MAX_DELAY);
#else
        ret = HAL_CANFD_AddTxMessage(&hcanfd, &rx_msg);
#endif
        if(ret == HAL_OK)
        {
             rt_kprintf("ret=%d,tx pass\n",ret);
        }
        else
        {
             rt_kprintf("ret=%d,tx ng\n",ret);
        }
        rt_thread_delay(1000);
    }
}
#elif TEST_CANx_MODE == 0x01
static void CANFD_RXTest(void)         //单片机仅接收
{
    uint8_t ret = 0;
    uint8_t i = 0;

    while(1)
    {
        rt_memset(&rx_msg, 0, sizeof(rx_msg));    //每次清楚一下数据，不可省略
        ret = HAL_CANFD_GetRxMessage(&hcanfd, &rx_msg, HAL_MAX_DELAY);

        if( ret == HAL_OK)
        {
            rt_kprintf("ret=%d,rx pass\n",ret);
            if(rx_msg.IDE == CANFD_ID_STD)
            {
                rt_kprintf("StdId=%d IDE=%d RTR=%d DLC=%d FDF=%d BRS=%d Timestamp=%d\n",rx_msg.StdId,rx_msg.IDE,rx_msg.RTR,rx_msg.DLC,rx_msg.FDF,rx_msg.BRS,rx_msg.Timestamp);
            }
            else if(rx_msg.IDE == CANFD_ID_EXT)
            {
                rt_kprintf("ExtId=%d IDE=%d RTR=%d DLC=%d FDF=%d BRS=%d Timestamp=%d\n",rx_msg.ExtId,rx_msg.IDE,rx_msg.RTR,rx_msg.DLC,rx_msg.FDF,rx_msg.BRS,rx_msg.Timestamp);
            }
            else
            {
                rt_kprintf("rx ng\n");
            }

            for(i = 0; i < rx_msg.DLC; i++)
            {
                rt_kprintf("rx_msg.Data[%d]=0x%x\n",i,rx_msg.Data[i]);
            }
        }
        else
        {
            rt_kprintf("ret=%d,rx ng\n",ret);
        }
    }
}
#elif TEST_CANx_MODE == 0x00
static void CANFD_TXTest(void)
{
    uint8_t ret = 0;

    tx_msg.StdId = TEST_CANFD_StdId_x;
    tx_msg.ExtId = TEST_CANFD_ExtId_x;
    tx_msg.IDE   = TEST_CANFD_ID_STD_EXT;
    tx_msg.RTR   = TEST_CANFD_RTR_x;
    tx_msg.DLC   = TEST_CANFD_DLC_x;
    tx_msg.FDF   = TEST_CANFD_Frame_CANx;
    tx_msg.BRS   = TEST_CANFD_BRS_x;

    tx_msg.Data[0] = 0x12;
    tx_msg.Data[1] = 0x34;
    tx_msg.Data[2] = 0x56;
    tx_msg.Data[3] = 0x78;
    tx_msg.Data[4] = 0x90;
    tx_msg.Data[5] = 0x12;
    tx_msg.Data[6] = 0x34;
    tx_msg.Data[7] = 0x56;

    rt_memset(&tx_msg.Data[8], 0x3C, 56);

    tx_msg.Timestamp = 0;
    while(1)
    {
#if(TEST_TX_INTERFACE)
        ret = HAL_CANFD_TxPrimaryMessage(&hcanfd, &tx_msg, HAL_MAX_DELAY);
#else
        ret = HAL_CANFD_AddTxMessage(&hcanfd, &tx_msg);
#endif
        if(ret == HAL_OK)
        {
             rt_kprintf("ret=%d,tx pass\n",ret);
        }
        else
        {
             rt_kprintf("ret=%d,tx ng\n",ret);
        }

        rt_thread_mdelay(500);
    }
}
#endif

void CANFD_InterruptInit(void);
void create_hal_canfd_can2_0_entry(void* parameter)
{
      HAL_CANFD_StructInit(&hcanfd);
    hcanfd.Init.Mode          = CANFD_Mode_Normal;
    hcanfd.Init.ISO_En        = CANFD_DISABLE;
    hcanfd.Init.Prescaler     = CANFD_PRESCALER_2;
    hcanfd.Init.Baudrate_slow = TEST_CANFD_BAUDRATE_LAST;
    hcanfd.Init.Baudrate_fast = TEST_CANFD_BAUDRATE_FAST;

    HAL_CANFD_Init(&hcanfd);

#if TEST_CANx_MODE == 0x10 || TEST_CANx_MODE == 0x11 || TEST_CANx_MODE == 0x12
    CANFD_InterruptInit();
#endif
    /* CAN 筛选器初始化 */
    //Example: if AMASK x(0)=0 and all other AMASK x bits are 1 then the value of the last ID bit has to be equal to ACODE(0) for an accepted message.
    //All other ID bits are ignored by the filter.
    //例如:如果AMASK x(0)=0，并且所有其他AMASK x位都是1，那么最后一个ID位的值必须等于接受消息的ACODE(0)。所有其他的ID位都被过滤器忽略。
    //简单地说：FilterMaskId为0的数据位，必须按照FilterId的设定地来；FilterMaskId为1的数据位，FilterId随便
    filter.FilterId     = 0xFFFFFFFF;   //ID
    filter.FilterMaskId = 0xFFFFFFFF;
    filter.FilterBank   = CANFD_ACRAMR_0;         //筛选器组1
    filter.FilterMode   = CANFD_Filter_STD_EXT;   //accept both standard and extend frame
    HAL_CANFD_ConfigFilter(&hcanfd, &filter);

    filter2.FilterId     = 0xFFFFFFFF;   //ID
    filter2.FilterMaskId = 0xFFFFFFFF;
    filter2.FilterBank   = CANFD_ACRAMR_1;         //筛选器组1
    filter2.FilterMode   = CANFD_Filter_STD;   //accept both standard and extend frame
        HAL_CANFD_ConfigFilter(&hcanfd, &filter2);

    filter3.FilterId     = 0xFFFFFFFF;   //ID
    filter3.FilterMaskId = 0xFFFFFFFF;
    filter3.FilterBank   = CANFD_ACRAMR_2;         //筛选器组1
    filter3.FilterMode   = CANFD_Filter_EXT;   //accept both standard and extend frame
     HAL_CANFD_ConfigFilter(&hcanfd, &filter3);

#if TEST_CANx_MODE == 0x00      //单片机仅发送
    CANFD_TXTest();
#elif TEST_CANx_MODE == 0x01    //单片机仅接收
    CANFD_RXTest();
#elif TEST_CANx_MODE == 0x02    //单片机先接收后发送
    CANFD_TXRXTest();
#elif TEST_CANx_MODE == 0x11    //单片机仅接收
    CANFD_RXTest_IT();
#elif TEST_CANx_MODE == 0x10    //单片机仅发送
    CANFD_TXTest_IT();
#elif TEST_CANx_MODE == 0x12    //单片机先接收后发送
    CANFD_TXRXTest_IT();
#endif

    while (1)
    {
        rt_thread_mdelay(100);
    }
}

#if TEST_CANx_MODE == 0x10 || TEST_CANx_MODE == 0x11 || TEST_CANx_MODE == 0x12
void CANFD_InterruptInit(void)
{
    HAL_CANFD_AutoReTxCtrl(&hcanfd, CANFD_TBSEL_STB, false);
    HAL_CANFD_RegisterCallback(&hcanfd, HAL_CANFD_ERROR_CB_ID, CANFD_ErrorCallback);
    HAL_CANFD_RegisterCallback(&hcanfd, HAL_CANFD_BUS_ERROR_CB_ID, CANFD_BusErrorCallback);
    HAL_CANFD_RegisterCallback(&hcanfd, HAL_CANFD_TX_SEC_COMPLETE_CB_ID, CANFD_TX_SEC_ComCallback);
    HAL_CANFD_RegisterCallback(&hcanfd, HAL_CANFD_TX_PRI_COMPLETE_CB_ID, CANFD_TX_PRI_ComCallback);
    HAL_CANFD_RegisterCallback(&hcanfd, HAL_CANFD_RX_MSG_CB_ID, CANFD_RXMSGCallback);

#if TEST_CANx == 2
    ECLIC_Register_IRQ(CANFD0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 0, TEST_CANFD0_IRQHandler);
#elif TEST_CANx == 3
    ECLIC_Register_IRQ(CANFD1_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 0, TEST_CANFD1_IRQHandler);
#else
#endif

    HAL_CANFD_IT_Enable(&hcanfd, CANFD_IT_ALL);
//    CANFD_IT_TSIE  //Transmission Secondary Interrupt Flag
//    CANFD_IT_TPIE  //Transmission Primary Interrupt Flag
//    CANFD_IT_RIE   //Receive Interrupt Flag
}
#endif

void HAL_CANFD_MspInit(CANFD_HandleTypeDef *hcanfd)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    /* Peripheral clock enable
    PA0      ------> CAN2_RX
    PA1      ------> CAN2_TX
    PA2      ------> CAN3_RX
    PA3      ------> CAN3_TX
    */
    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    if(hcanfd->Instance == CANFD0)
    {
        __HAL_RCC_CANFD0_SET_PRES(hcanfd->Init.Prescaler);
        __HAL_RCC_CANFD0_FD_ENABLE();
        __HAL_RCC_CANFD0_CLK_ENABLE();
        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        GPIO_InitStruct.Pin = GPIO_PIN_0;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        GPIO_InitStruct.Pin = GPIO_PIN_1;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    }
    else if(hcanfd->Instance == CANFD1)
    {
        __HAL_RCC_CANFD1_SET_PRES(hcanfd->Init.Prescaler);
        __HAL_RCC_CANFD1_FD_ENABLE();
        __HAL_RCC_CANFD1_CLK_ENABLE();
        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        GPIO_InitStruct.Pin = GPIO_PIN_2;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        GPIO_InitStruct.Pin = GPIO_PIN_3;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    }
}

#define THREAD_PRIORITY    16
#define THREAD_STACK_SIZE  2048
#define THREAD_TIMESLICE   5

rt_align(RT_ALIGN_SIZE)
static rt_uint8_t thread_stack[THREAD_STACK_SIZE];
static struct rt_thread tid_canfd_can2_0;
int create_hal_canfd_can2_0_init(void)
{
    rt_thread_init(&tid_canfd_can2_0, "hal_canfd_can2_0", create_hal_canfd_can2_0_entry, NULL, thread_stack,
                   THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    rt_thread_startup(&tid_canfd_can2_0);

    return 0;
}

INIT_APP_EXPORT(create_hal_canfd_can2_0_init);

