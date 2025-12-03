#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include "gc90xx_hal_conf.h"
//特别注意：使用V2.0的开发板进行CAN通信测试需要将TJA1042这个芯片的STB引脚拉低，否则数据无法正常收发

#define TEST_CANx    0
//CAN2   0      IOMAX表中的CAN2的引脚，对应库中CAN外设为 CAN0
//CAN3   1      IOMAX表中的CAN3的引脚，对应库中CAN外设为 CAN1

#define TEST_CANx_MODE    0x10
//阻塞：TX 0x00  RX 0x01 TXRX 0x02
//中断：TX 0x10  RX 0x11 TXRX 0x12

#define TEST_CAN_StdId_x            0x88
#define TEST_CAN_ExtId_x            0x1313

#define TEST_CAN_ID_STD_EXT          CAN_ID_STD    //CAN_ID_STD CAN_ID_EXT
#define TEST_CAN_RTR_x               CAN_RTR_DATA
#define TEST_CAN_DLC_x               8

static CAN_MsgTypeDef tx_msg;
static CAN_MsgTypeDef rx_msg;
static CAN_FilterTypeDef filter1;    //标准帧过滤器设置
static CAN_FilterTypeDef filter2;    //扩展帧过滤器设置
#if TEST_CANx == 0
static CAN_HandleTypeDef hcan = {.Instance = CAN0};
#elif TEST_CANx == 1
static CAN_HandleTypeDef hcan = {.Instance = CAN1};
#else
#endif

#if TEST_CANx_MODE == 0x10 || TEST_CANx_MODE == 0x11 || TEST_CANx_MODE == 0x12
static uint16_t can_error_cnt = 0;
static uint16_t can_buserror_cnt = 0;

static uint16_t can_txcomplete_cnt = 0;
static uint16_t can_rxcomplete_cnt = 0;

static void CAN_ErrorCallback(CAN_HandleTypeDef *handle_can)
{
    can_error_cnt++;
}
static void CAN_BusErrorCallback(CAN_HandleTypeDef *handle_can)
{
    can_buserror_cnt++;
}
static void CAN_TxCompleteCallback(CAN_HandleTypeDef *handle_can)
{
    can_txcomplete_cnt++;
}

static void CAN_RXMSGCallback(CAN_HandleTypeDef *handle_can)
{
    uint8_t ret = 0;
    uint8_t i = 0;
    can_rxcomplete_cnt++;
    //接收
    rt_memset(&rx_msg, 0, sizeof(rx_msg));    //每次清楚一下数据，不可省略
    ret = HAL_CAN_GetRxMessage_IT(&hcan, &rx_msg);

#if   TEST_CANx_MODE == 0x11
    if( ret == HAL_OK)
    {
        rt_kprintf("ret=%d,rx pass\n",ret);
        if(rx_msg.IDE == CAN_ID_STD)
        {
            rt_kprintf("StdId=0x%x IDE=%d RTR=%d DLC=%d Timestamp=%d\n",rx_msg.StdId,rx_msg.IDE,rx_msg.RTR,rx_msg.DLC,rx_msg.Timestamp);
        }
        else if(rx_msg.IDE == CAN_ID_EXT)
        {
            rt_kprintf("ExtId=0x%x IDE=%d RTR=%d DLC=%d Timestamp=%d\n",rx_msg.ExtId,rx_msg.IDE,rx_msg.RTR,rx_msg.DLC,rx_msg.Timestamp);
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
        ret = HAL_CAN_TxMessage(&hcan, &rx_msg, HAL_MAX_DELAY);
        if(ret == HAL_OK)
        {
            rt_kprintf("ret=%d,can_txcomplete_cnt=%d,can_error_cnt=%d,can_buserror_cnt=%d,tx pass\n",ret, can_txcomplete_cnt,can_error_cnt,can_buserror_cnt);
        }
        else
        {
            rt_kprintf("ret=%d,tx ng\n",ret);
        }
#endif
}

static void TEST_CAN0_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_CAN_IRQHandler(&hcan);

    /* leave interrupt */
    rt_interrupt_leave();
}
static void TEST_CAN1_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_CAN_IRQHandler(&hcan);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif

#if TEST_CANx_MODE == 0x12
static void CAN_TXRXTest_IT(void)    //单片机先接收后发送
{
    rt_kprintf("rxtx test start\n");
    // nothing to do
}
#elif TEST_CANx_MODE == 0x10
static void CAN_TXTest_IT(void)      //单片机仅发送
{
    rt_kprintf("tx test start\n");
    uint8_t ret = 0;
        uint8_t dat = 0;

        tx_msg.StdId = TEST_CAN_StdId_x;
        tx_msg.ExtId = TEST_CAN_ExtId_x;
        tx_msg.IDE = TEST_CAN_ID_STD_EXT;
        tx_msg.RTR = TEST_CAN_RTR_x;
        tx_msg.DLC = TEST_CAN_DLC_x;

        tx_msg.Data[0] = 0x12;
        tx_msg.Data[1] = 0x34;
        tx_msg.Data[2] = 0x56;
        tx_msg.Data[3] = 0x78;
        tx_msg.Data[4] = 0x90;
        tx_msg.Data[5] = 0x12;
        tx_msg.Data[6] = 0x34;

        tx_msg.Timestamp = 0;
        while(1)
        {
            tx_msg.Data[7] = dat++;

            ret = HAL_CAN_TxMessage(&hcan, &tx_msg, HAL_MAX_DELAY);
            if(ret == HAL_OK)
            {
                 rt_kprintf("ret=%d,can_txcomplete_cnt=%d,can_error_cnt=%d,can_buserror_cnt=%d,tx pass\n",ret, can_txcomplete_cnt,can_error_cnt,can_buserror_cnt);
            }
            else
            {
                 rt_kprintf("ret=%d,tx ng\n",ret);
            }

           rt_thread_mdelay(500);
        }
}
#elif TEST_CANx_MODE == 0x11
static void CAN_RXTest_IT(void)      //单片机仅接收
{
    rt_kprintf("rx test start\n");
    // nothing to do
}
#elif TEST_CANx_MODE == 0x02
static void CAN_TXRXTest(void)       //单片机先接收后发送
{
    uint8_t ret = 0;

    while(1)
    {
        rt_memset(&rx_msg, 0, sizeof(rx_msg));    //每次清楚一下数据
        ret = HAL_CAN_GetRxMessage(&hcan, &rx_msg, HAL_MAX_DELAY);
        if(ret == HAL_OK)
        {
            rt_kprintf("ret=%d,rx pass\n", ret);
        }
        else
        {
            rt_kprintf("ret=%d,rx ng\n", ret);
        }

        ret = HAL_CAN_TxMessage(&hcan, &rx_msg, HAL_MAX_DELAY);

        if(ret == HAL_OK)
        {
             rt_kprintf("ret=%d,tx pass\n",ret);
        }
        else
        {
             rt_kprintf("ret=%d,tx ng\n",ret);
        }

        rt_thread_mdelay(100);
    }
}
#elif TEST_CANx_MODE == 0x01
static void CAN_RXTest(void)         //单片机仅接收
{
    uint8_t ret = 0;
    uint8_t i = 0;

    while(1)
    {
        rt_memset(&rx_msg, 0, sizeof(rx_msg));    //每次清楚一下数据，不可省略
        ret = HAL_CAN_GetRxMessage(&hcan, &rx_msg, HAL_MAX_DELAY);

        if( ret == HAL_OK)
        {
            rt_kprintf("ret=%d,rx pass\n",ret);
            if(rx_msg.IDE == CAN_ID_STD)
            {
                rt_kprintf("StdId=0x%x IDE=%d RTR=%d DLC=%d Timestamp=%d\n",rx_msg.StdId,rx_msg.IDE,rx_msg.RTR,rx_msg.DLC,rx_msg.Timestamp);
            }
            else if(rx_msg.IDE == CAN_ID_EXT)
            {
                rt_kprintf("ExtId=0x%x IDE=%d RTR=%d DLC=%d Timestamp=%d\n",rx_msg.ExtId,rx_msg.IDE,rx_msg.RTR,rx_msg.DLC,rx_msg.Timestamp);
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

        rt_thread_mdelay(100);
    }
}
#elif TEST_CANx_MODE == 0x00
static void CAN_TXTest(void)
{
    uint8_t ret = 0;
    uint8_t dat = 0;

    tx_msg.StdId = TEST_CAN_StdId_x;
    tx_msg.ExtId = TEST_CAN_ExtId_x;
    tx_msg.IDE   = TEST_CAN_ID_STD_EXT;
    tx_msg.RTR   = TEST_CAN_RTR_x;
    tx_msg.DLC   = TEST_CAN_DLC_x;

    tx_msg.Data[0] = 0x12;
    tx_msg.Data[1] = 0x34;
    tx_msg.Data[2] = 0x56;
    tx_msg.Data[3] = 0x78;
    tx_msg.Data[4] = 0x90;
    tx_msg.Data[5] = 0x12;
    tx_msg.Data[6] = 0x34;

    tx_msg.Timestamp = 0;
    while(1)
    {
        tx_msg.Data[7] = dat++;

        ret = HAL_CAN_TxMessage(&hcan, &tx_msg, HAL_MAX_DELAY);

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

void CAN_InterruptInit(void);
void create_hal_can_entry(void *argv)
{
    HAL_CAN_StructInit(&hcan);
    hcan.Init.Mode          = CAN_MODE_NORMAL;
    hcan.Init.BaudRate      = CAN_BaudRate_250k;

    HAL_CAN_Init(&hcan);

#if TEST_CANx_MODE == 0x10 || TEST_CANx_MODE == 0x11 || TEST_CANx_MODE == 0x12
    CAN_InterruptInit();
#endif
    /* CAN 筛选器初始化 */
    //Example: if AMASK x(0)=0 and all other AMASK x bits are 1 then the value of the last ID bit has to be equal to ACODE(0) for an accepted message.
    //All other ID bits are ignored by the filter.
    //例如:如果AMASK x(0)=0，并且所有其他AMASK x位都是1，那么最后一个ID位的值必须等于接受消息的ACODE(0)。所有其他的ID位都被过滤器忽略。
    //简单地说：FilterMaskId为0的数据位，必须按照FilterId的设定地来；FilterMaskId为1的数据位，FilterId随便

    uint32_t id = 0x0357;
    uint32_t id_mask = 0xFFFF;
    filter1.FilterIdHigh     = CAN_GET_STD_ID_SGL_MSB(id, 1);   // 第2个参数为是否过滤远程帧：1过滤掉远程帧；0不过滤掉远程帧
    filter1.FilterIdLow      = CAN_GET_STD_ID_SGL_LSB(id, 1);
    filter1.FilterMaskIdHigh = CAN_GET_STD_MSK_SGL_MSB(id_mask, 1);   //ID
    filter1.FilterMaskIdLow  = CAN_GET_STD_MSK_SGL_LSB(id_mask, 1);
    filter1.FilterBank   = CAN_ACRAMR_1;         //筛选器组1
    filter1.FilterMode   = CAN_SingleFilter_Mode;   //accept both standard and extend frame
    HAL_CAN_ConfigFilter(&hcan, &filter1);

    id = 0x0357;
    id_mask = 0xFFFFFFFF;
    filter2.FilterIdHigh     = CAN_GET_EXT_ID_SGL_MSB(id, 1);   // 第2个参数为是否过滤远程帧：1过滤掉远程帧；0不过滤掉远程帧
    filter2.FilterIdLow      = CAN_GET_EXT_ID_SGL_LSB(id, 1);
    filter2.FilterMaskIdHigh = CAN_GET_EXT_MSK_SGL_MSB(id_mask, 1);   //ID
    filter2.FilterMaskIdLow  = CAN_GET_EXT_MSK_SGL_LSB(id_mask, 1);
    filter2.FilterBank   = CAN_ACRAMR_2;         //筛选器组2
    filter2.FilterMode   = CAN_SingleFilter_Mode;   //accept both standard and extend frame
    HAL_CAN_ConfigFilter(&hcan, &filter2);

#if TEST_CANx_MODE == 0x00      //单片机仅发送
    CAN_TXTest();
#elif TEST_CANx_MODE == 0x01    //单片机仅接收
    CAN_RXTest();
#elif TEST_CANx_MODE == 0x02    //单片机先接收后发送
    CAN_TXRXTest();
#elif TEST_CANx_MODE == 0x11    //单片机仅接收
    CAN_RXTest_IT();
#elif TEST_CANx_MODE == 0x10    //单片机仅发送
    CAN_TXTest_IT();
#elif TEST_CANx_MODE == 0x12    //单片机先接收后发送
    CAN_TXRXTest_IT();
#endif

    while (1)
    {
        rt_thread_mdelay(1000);
    }
}

#if TEST_CANx_MODE == 0x10 || TEST_CANx_MODE == 0x11 || TEST_CANx_MODE == 0x12
void CAN_InterruptInit(void)
{
    HAL_CAN_RegisterCallback(&hcan, HAL_CAN_ERROR_CB_ID, CAN_ErrorCallback);
    HAL_CAN_RegisterCallback(&hcan, HAL_CAN_BUS_ERROR_CB_ID, CAN_BusErrorCallback);
    HAL_CAN_RegisterCallback(&hcan, HAL_CAN_TX_COMPLETE_CB_ID, CAN_TxCompleteCallback);
    HAL_CAN_RegisterCallback(&hcan, HAL_CAN_RX_COMPLETE_CB_ID, CAN_RXMSGCallback);

#if TEST_CANx == 0
    ECLIC_Register_IRQ(CAN0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 0, TEST_CAN0_IRQHandler);
#elif TEST_CANx == 1
    ECLIC_Register_IRQ(CAN1_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 0, TEST_CAN1_IRQHandler);
#else
#endif

    __HAL_CAN_IT_ENABLE(&hcan,CAN_IT_ERR_ENABLE|CAN_IT_TX_ENABLE|CAN_IT_RX_ENABLE);
}
#endif

void HAL_CAN_MspInit(CAN_HandleTypeDef *hcan)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    /* Peripheral clock enable */
    /**CAN GPIO Configuration
    PC28      ------> CAN2_RX
    PC29      ------> CAN2_TX
    PC30      ------> CAN3_RX
    PC31      ------> CAN3_TX
    */
    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    if(hcan->Instance == CAN0)
    {
        HAL_RCC_ResetCAN0();
        __HAL_RCC_CAN0_CLK_ENABLE();
        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        GPIO_InitStruct.Pin = GPIO_PIN_28;
        HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        GPIO_InitStruct.Pin = GPIO_PIN_29;
        HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    }
    else if(hcan->Instance == CAN1)
    {
        HAL_RCC_ResetCAN1();
        __HAL_RCC_CAN1_CLK_ENABLE();
        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        GPIO_InitStruct.Pin = GPIO_PIN_30;
        HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        GPIO_InitStruct.Pin = GPIO_PIN_31;
        HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    }
}


#define THREAD_PRIORITY    16
#define THREAD_STACK_SIZE  2048
#define THREAD_TIMESLICE   5

rt_align(RT_ALIGN_SIZE)
static rt_uint8_t thread_stack[THREAD_STACK_SIZE];
static struct rt_thread tid_can;
int create_hal_can_init(void)
{
    rt_thread_init(&tid_can, "hal_can", create_hal_can_entry, NULL, thread_stack,
                   THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    rt_thread_startup(&tid_can);

    return 0;
}

INIT_APP_EXPORT(create_hal_can_init);

