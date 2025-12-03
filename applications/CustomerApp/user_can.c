#include <rtthread.h>
#include <rtdevice.h>
#include "board.h"
#include "fifo.h"
#include <rtthread.h>
#include <rtdevice.h>
#include "user_can.h"
#include <rtconfig_preinc.h>
#if USER_CAN_COMPILE_SWITCH

static int g_i32RxErrCnt = 0;
static bool g_bCanInited = FALSE;

ALIGN(RT_ALIGN_SIZE)
static rt_uint8_t UserCan_thread_stack[UserCan_THREAD_STACK_SIZE];
static struct rt_thread UserCan_tid;



static CANFD_HandleTypeDef hcanfd;



void UserCan_vMainTask(void* pvParameters);
//void UserCan_vRxMessageRoute(CanFrameType* pRxMessage);
void HAL_CANFD_RxMsgCallback(CANFD_HandleTypeDef *hcanfd);

#if(defined CONFIG_CSI_NON_VECTOR && CONFIG_CSI_NON_VECTOR == 1U)
static void UsrCan_vCanFdIRQHandler(void)
#else
static  void UsrCan_vCanFdIRQHandler(void)
#endif
{
    rt_interrupt_enter();
    //HAL_CANFD_IRQHandler(&hcanfd);
    HAL_CANFD_RxMsgCallback(&hcanfd);
    rt_interrupt_leave();
}

void UserCan_vTaskInit(void)
{
    rt_thread_init(&UserCan_tid, "UserCan", UserCan_vMainTask, NULL, UserCan_thread_stack,
            UserCan_THREAD_STACK_SIZE, UserCan_THREAD_PRIORITY, UserCan_THREAD_STACK_SIZE);
    rt_thread_startup(&UserCan_tid);

}


void HAL_CANFD_RxMsgCallback(CANFD_HandleTypeDef *hcanfd)
{
    HAL_StatusTypeDef retStatus;
    uint32_t canId = 0;
    CANFD_MsgTypeDef rx_msg;

    HAL_CANFD_ClearITFlag(hcanfd, CANFD_FLAG_RIF);
    
    while((hcanfd->Instance->RCTRL_TCTRL_TCMD_CFGSTAT.value & CANFD_RSTAT) != RESET)
    {
        retStatus = HAL_CANFD_GetRxMessage_IT(hcanfd, &rx_msg);
        if(HAL_OK == retStatus)
        {
            if (rx_msg.IDE == 0)
            {
                canId = rx_msg.StdId;
            }
            else
            {
                canId = rx_msg.ExtId;
            }

            CUSTOM_CAN_PARSE_FUNC(canId, rx_msg.Data, 8);
        }
        else
        {
            /* Record error */
        }
    }

}



void HAL_CANFD_MspInit(CANFD_HandleTypeDef *hcanfd)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    uint32_t rxPin, txPin;
    GPIO_TypeDef* rxPort;
    GPIO_TypeDef* txPort;
        
    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    rxPort = SYN_GET_CAN_RX_PORT;
    rxPin = SYN_GET_CAN_RX_PIN;
    txPort = SYN_GET_CAN_TX_PORT;
    txPin = SYN_GET_CAN_TX_PIN;
    
    if(hcanfd->Instance == CANFD0)
    {
        /* Peripheral clock enable
        PA0      ------> CANFD0_RX
        PA1      ------> CANFD0_TX
        PA2      ------> CANFD1_RX
        PA3      ------> CANFD1_TX
        */
        __HAL_RCC_CANFD0_SET_PRES(hcanfd->Init.Prescaler << 1);
        __HAL_RCC_CANFD0_FD_ENABLE();
        __HAL_RCC_CANFD0_CLK_ENABLE();
        if((GPIO_PIN_0 == rxPin) && (GPIO_PIN_1 == txPin) && (GPIOA == rxPort) && (GPIOA == txPort))
        {
            GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
            GPIO_InitStruct.Pin = rxPin | txPin;
            HAL_GPIO_Init(rxPort, &GPIO_InitStruct);
        }
        else
        {
            /* Depend on FAE request, initialization failing will hold on here */
            while(1);
        }
        
    }
    else if(hcanfd->Instance == CANFD1)
    {
        __HAL_RCC_CANFD1_SET_PRES(hcanfd->Init.Prescaler << 1);
        __HAL_RCC_CANFD1_FD_ENABLE();
        __HAL_RCC_CANFD1_CLK_ENABLE();
        if((GPIO_PIN_2 == rxPin) && (GPIO_PIN_3 == txPin) && (GPIOA == rxPort) && (GPIOA == txPort))
        {
            GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
            GPIO_InitStruct.Pin = rxPin | txPin;
            HAL_GPIO_Init(rxPort, &GPIO_InitStruct);
        }
        else
        {
            /* Depend on FAE request, initialization failing will hold on here */
            while(1);
        }
    }
    /* Peripheral clock enable */
}


void UsrCan_vCanTransceiverInit(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    uint32_t ctrlPin;
    GPIO_TypeDef* ctrlPort;

    if(SYN_GET_CAN_IF_TRANSCEIVER_CTRL)
    {
        ctrlPin = SYN_GET_CAN_TRANSCEIVER_PIN;
        ctrlPort = SYN_GET_CAN_TRANSCEIVER_PORT;
            
        HAL_GPIO_StructInit(&GPIO_InitStruct);
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Pull = GPIO_PULLUP;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        GPIO_InitStruct.Pin = ctrlPin;
        HAL_GPIO_Init(ctrlPort, &GPIO_InitStruct);

        HAL_GPIO_WritePin(ctrlPort, ctrlPin, GPIO_PIN_RESET);
    }
    
}


void UsrCan_vCanFdHwInit(void)
{
    CANFD_FilterTypeDef filter;

    hcanfd.Instance = SYN_GET_CAN_CHANEL;
    
    /* Instead of calling HAL_CANFD_StructInit(&hcanfd) */
    hcanfd.Init.Mode = CANFD_Mode_Normal;
    hcanfd.Init.ISO_En = CANFD_DISABLE;
#if(defined CHIP_GC9005)
    hcanfd.Init.Prescaler = CANFD_PRESCALER_3;
#elif(defined CHIP_GC9002)
    hcanfd.Init.Prescaler = CANFD_PRESCALER_12;
#endif
    hcanfd.Init.Baudrate_slow = SYN_GET_CAN_BAUD_SLOW;
    hcanfd.Init.Baudrate_fast = SYN_GET_CAN_BAUD_FAST;

    /* Self-defined CanFd_MspInit callback function */
    hcanfd.MspInitCallback = HAL_CANFD_MspInit;
    HAL_CANFD_Init(&hcanfd);
    
    /* CAN Filter Init */
    filter.FilterId = SYN_GET_CAN_FILTER_ID0;   //ID
    filter.FilterMaskId = SYN_GET_CAN_FILTER_MASK0;
    filter.FilterBank = CANFD_ACRAMR_0;         //Filter Bank0
    filter.FilterMode = CANFD_Filter_STD_EXT;   //accept both standard and extend frame
    HAL_CANFD_ConfigFilter(&hcanfd, &filter);

    filter.FilterId = SYN_GET_CAN_FILTER_ID1;   //ID
    filter.FilterMaskId = SYN_GET_CAN_FILTER_MASK1;
    filter.FilterBank = CANFD_ACRAMR_1;         //Filter Bank1
    filter.FilterMode = CANFD_Filter_STD_EXT;   //accept both standard and extend frame
    HAL_CANFD_ConfigFilter(&hcanfd, &filter);


//#if(defined CONFIG_CSI_NON_VECTOR && CONFIG_CSI_NON_VECTOR == 1U)
//    csi_clic_register_irq(CANFD_IRQn, CLIC_NON_VECTOR_INTERRUPT, CLIC_LEVEL_TRIGGER, 2, 3, CANDIAG_vCanFdIRQHandler);
//#else
//    csi_clic_register_irq(CANFD_IRQn, CLIC_VECTOR_INTERRUPT, CLIC_LEVEL_TRIGGER, 2, 3, CANDIAG_vCanFdIRQHandler);
//#endif
    ECLIC_Register_IRQ(CANFD1_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 3, UsrCan_vCanFdIRQHandler);

    HAL_CANFD_AutoReTxCtrl(&hcanfd, CANFD_TBSEL_STB, false);
    HAL_CANFD_AutoReTxCtrl(&hcanfd, CANFD_TBSEL_PTB, false);

    HAL_CANFD_IT_Enable(&hcanfd, CANFD_FLAG_RIF);
    
    /* CAN Transceiver initialization here */
    UsrCan_vCanTransceiverInit();

    g_bCanInited = TRUE;
}


void UsrCan_vCanFdHwDeInit(void)
{
    if (g_bCanInited)
    {
        HAL_CANFD_DeInit(&hcanfd);
        g_bCanInited = FALSE;
    }
}


uint32_t UsrCan_SendMessage(uint32_t id, uint8_t* pdata, uint8_t dlc)
{
    static CANFD_MsgTypeDef tx_msg;

    if (id > 0x7FF)
    {
        tx_msg.ExtId = id;      //extended ID
        tx_msg.IDE = CANFD_ID_EXT;              //CAN Frame Type
    }
    else
    {
        tx_msg.StdId = id;       //Standand ID
        tx_msg.IDE = CANFD_ID_STD;              //CAN Frame Type
    }

    tx_msg.DLC = dlc;                       //data length
    tx_msg.BRS = CANFD_BRS_Disable;         //if need switch Band rate
    tx_msg.FDF = CANFD_Frame_CAN20;         //Frame Type
    tx_msg.RTR = CANFD_RTR_DATA;            //RTR Type

    tx_msg.Data[0] = pdata[0];
    tx_msg.Data[1] = pdata[1];
    tx_msg.Data[2] = pdata[2];
    tx_msg.Data[3] = pdata[3];
    tx_msg.Data[4] = pdata[4];
    tx_msg.Data[5] = pdata[5];
    tx_msg.Data[6] = pdata[6];
    tx_msg.Data[7] = pdata[7];
    memset(&tx_msg.Data[8], 0x3C, 56);
    tx_msg.Timestamp = 0;

    return HAL_CANFD_AddTxMessage(&hcanfd, &tx_msg);
}


void UsrCan_vInit(void)
{
    UserCan_vTaskInit();
}


void UserCan_vMainTask(void* pvParameters)
{
    UsrCan_vCanFdHwInit();

    //MallocCanMsgValues();
   // MallocCanIfValues();
   // CANIf_Init();

    for(;;)
    {
       // CANReceiveTask();
      //  CANProcess();

        rt_thread_mdelay(10);
    }
}

#endif



