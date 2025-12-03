#include <rtthread.h>
#include <rtdevice.h>
#include "board.h"
#include "fifo.h"
#include <rtthread.h>
#include <rtdevice.h>
#include "user_uart.h"

#if USER_UART_COMPILE_SWITCH

void UserUart_vMainTask(void* pvParameters);
void UserUart_IRQTxHandler(UART_HandleTypeDef *huart);

UserUart_stWorkbuf UserUart_Workbuf;

struct rt_event EvtHandler;
ALIGN(RT_ALIGN_SIZE)
static rt_uint8_t UserUart_thread_stack[UserUart_THREAD_STACK_SIZE];
static struct rt_thread UserUart_tid;
__attribute__((aligned(64))) uint8_t DMARxBuf[CONFIG_USER_UART_DMA_RECV_BUF_SIZE_MAX];
static uint8_t COM_Uart_u8TxActive;

void UsrUart_StartDMARx(void)
{
    uint32_t ret = 0;

    ret = HAL_UART_Receive_DMA(&UserUart_Workbuf.huart_user, &DMARxBuf[0], CONFIG_USER_UART_DMA_RECV_BUF_SIZE_MAX);
}

#if(defined CONFIG_CSI_NON_VECTOR && CONFIG_CSI_NON_VECTOR == 1U)
static void USER_UART_IRQHandler(void)
#else
static ATTRIBUTE_ISR void USER_UART_IRQHandler(void)
#endif
{
    rt_interrupt_enter();

    uint32_t isrflags   = READ_REG(UserUart_Workbuf.huart_user.Instance->SR);
    uint32_t cr1its     = READ_REG(UserUart_Workbuf.huart_user.Instance->CR1);
    uint32_t errorflags = 0x00U;

    /* If no error occurs */
    errorflags = (isrflags & (uint32_t)(UART_SR_PE | UART_SR_FE | UART_SR_ORE | UART_SR_NE));

    if (errorflags==RESET && ((isrflags & UART_SR_TXE) != RESET) && ((cr1its & UART_CR1_TXEIE) != RESET))
    {
        UserUart_IRQTxHandler(&UserUart_Workbuf.huart_user);
    }
    else
    {
         HAL_UART_IRQHandler(&UserUart_Workbuf.huart_user);
    }

    rt_interrupt_leave();
}

#if(defined CONFIG_CSI_NON_VECTOR && CONFIG_CSI_NON_VECTOR == 1U)
static void USER_DMA_IRQHandler(void)
#else
static ATTRIBUTE_ISR void USER_DMA_IRQHandler(void)
#endif
{
    rt_interrupt_enter();
    HAL_DMA_IRQHandler(UserUart_Workbuf.huart_user.hdmarx);
    rt_interrupt_leave();
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{

}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{

}

void HAL_UART_ErrorCpltCallback(UART_HandleTypeDef *huart)
{
    __HAL_UART_CLEAR_OREFLAG(huart);
    UsrUart_StartDMARx();
}

void HAL_UART_IDLECallback(UART_HandleTypeDef *huart)
{
    int8_t ret;
    uint8_t fifoFull = 0;
    uint32_t count=0;

    count = huart->hdmarx->Instance->CH[huart->hdmarx->Init.mChannel].DAR - huart->hdmarx->Init.mD_Address;
    if (count == 0)
    {
        return;
    }
    HAL_UART_DMAStop(huart);

    ret = fifo_write_batch(&UserUart_Workbuf.Recvfifo, DMARxBuf, count);
    if (ret == 0)
    {
        fifoFull = 1;
    }

    UsrUart_xEventGroupSetBitsFromISR(EVENT_ISR_UART_RECEIVE_IDLE);

    UsrUart_StartDMARx();
}

void HAL_DMA_TxCpltCallback(DMA_HandleTypeDef * hdma)
{

}

void USER_vUartHwInit(void)
{
    IRQn_Type iqr = CONFIG_UART_IRQ;;

    GPIO_InitTypeDef GPIO_InitStruct;

    HAL_GPIO_StructInit(&GPIO_InitStruct);

    /* tx pin initialize */
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = (uint32_t)CONFIG_UART_AFX;
    GPIO_InitStruct.Pin = CONFIG_UART_TX_GPIO_PIN;
    HAL_GPIO_Init(CONFIG_UART_GPIOX, &GPIO_InitStruct);

    /* rx pin initialize */
    GPIO_InitStruct.Pin = CONFIG_UART_RX_GPIO_PIN;
    HAL_GPIO_Init(CONFIG_UART_GPIOX, &GPIO_InitStruct);
    
    /* config the UART */
    UserUart_Workbuf.huart_user.Instance = CONFIG_USER_UARTX;
    UserUart_Workbuf.huart_user.Init.BaudRate = CONFIG_USER_UART_BAUD;
    UserUart_Workbuf.huart_user.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    UserUart_Workbuf.huart_user.Init.Mode = UART_MODE_TX_RX;
    UserUart_Workbuf.huart_user.Init.Parity = UART_PARITY_NONE;
    UserUart_Workbuf.huart_user.Init.StopBits = UART_STOPBITS_1;
    UserUart_Workbuf.huart_user.Init.WordLength = UART_WORDLENGTH_8B;
    UserUart_Workbuf.huart_user.hdmarx = &UserUart_Workbuf.hdmarx_user;
    UserUart_Workbuf.huart_user.hdmarx->Instance = DMA;
    UserUart_Workbuf.huart_user.hdmarx->Parent = &UserUart_Workbuf.huart_user;
    HAL_UART_Init(&UserUart_Workbuf.huart_user);

    CLEAR_BIT(UserUart_Workbuf.huart_user.Instance->CR3, UART_CR3_EIE);
    __HAL_UART_CLEAR_IDLEFLAG(&UserUart_Workbuf.huart_user);
    __HAL_UART_ENABLE_IT(&UserUart_Workbuf.huart_user, UART_IT_IDLE);

    HAL_UART_RegisterCallback(&UserUart_Workbuf.huart_user, HAL_UART_ERROR_CB_ID, HAL_UART_ErrorCpltCallback);

	ECLIC_Register_IRQ(iqr, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 10, 0, USER_UART_IRQHandler);
}

void USERUart_DMA_Init(void)
{
    HAL_DMA_StructInit(&(UserUart_Workbuf.huart_user.hdmarx->Init));
    UserUart_Workbuf.huart_user.hdmarx->Init.mChannel = CONFIG_UART_RX_DMA_CHANNEL;
    UserUart_Workbuf.huart_user.hdmarx->Init.mS_Address = ((uint32_t)&(CONFIG_USER_UARTX->DR));/*!< Specifies Destination Address.        */
    UserUart_Workbuf.huart_user.hdmarx->Init.mD_Address = 0;/*!< Specifies Source Address.             */
    UserUart_Workbuf.huart_user.hdmarx->Init.mBlockSize = 8;/*!<[1 ~ 1024]                             */
    UserUart_Workbuf.huart_user.hdmarx->Init.mS_TransferWidth = DMA_TR_WIDTH_8bits;
    UserUart_Workbuf.huart_user.hdmarx->Init.mD_TransferWidth = DMA_TR_WIDTH_8bits;
    UserUart_Workbuf.huart_user.hdmarx->Init.mS_BurstTransactionLen = DMA_DATA_ITEM_1;
    UserUart_Workbuf.huart_user.hdmarx->Init.mD_BurstTransactionLen = DMA_DATA_ITEM_1;
    UserUart_Workbuf.huart_user.hdmarx->Init.mSBurstLength = 0;
    UserUart_Workbuf.huart_user.hdmarx->Init.mDBurstLength = 0;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
    UserUart_Workbuf.huart_user.hdmarx->Init.mSBurstLength_EN = DMA_ENABLE;
    UserUart_Workbuf.huart_user.hdmarx->Init.mDBurstLength_EN = DMA_ENABLE;
    UserUart_Workbuf.huart_user.hdmarx->Init.mS_AddrInc = DMA_FIXED;
    UserUart_Workbuf.huart_user.hdmarx->Init.mD_AddrInc = DMA_INCREMENTAL;
    UserUart_Workbuf.huart_user.hdmarx->Init.mNonPostedLastWrite_EN = DMA_DISABLE;
    UserUart_Workbuf.huart_user.hdmarx->Init.mChannelPriority = DMA_MIN_CHANNEL_PRIORITY;
    UserUart_Workbuf.huart_user.hdmarx->Init.mTransferType_FlowControl = DMA_TT_PER_TO_MEM_DMAC;
    UserUart_Workbuf.huart_user.hdmarx->Init.mS_Peripheral = CONFIG_DMA_HS_UART_RX;
    UserUart_Workbuf.huart_user.hdmarx->Init.mD_Peripheral = DMA_HS_MEMORY;
    UserUart_Workbuf.huart_user.hdmarx->Init.mS_OutstandingRequestLimit = 4;
    UserUart_Workbuf.huart_user.hdmarx->Init.mD_OutstandingRequestLimit = 4;
    UserUart_Workbuf.huart_user.hdmarx->Init.mEnable = DMA_DISABLE;
    HAL_DMA_Init(UserUart_Workbuf.huart_user.hdmarx);

    /* Clear the Overrun flag just before enabling the DMA Rx request: can be mandatory for the second transfer */
    __HAL_UART_CLEAR_OREFLAG(&UserUart_Workbuf.huart_user);

    /* Process Unlocked */
    __HAL_UNLOCK(UserUart_Workbuf.huart_user.hdmarx);

    /* Enable the UART Parity Error Interrupt */
    SET_BIT(UserUart_Workbuf.huart_user.Instance->CR1, UART_CR1_PEIE);

    /* Enable the UART Error Interrupt: (Frame error, noise error, overrun error) */
    SET_BIT(UserUart_Workbuf.huart_user.Instance->CR3, UART_CR3_EIE);

    /* Enable the DMA transfer for the receiver request by setting the DMAR bit
    in the UART CR3 register */
    SET_BIT(UserUart_Workbuf.huart_user.Instance->CR3, UART_CR3_DMAR);

    __HAL_DMA_CHX_DISABLE_IT(UserUart_Workbuf.huart_user.hdmarx, DMA_CH_INT_ALL);
    __HAL_DMA_CHX_ENABLE_IT(UserUart_Workbuf.huart_user.hdmarx, DMA_CH_INT_DMA_TFR_DONE);

    //HAL_DMA_RegisterCallback(UserUart_Workbuf.huart_user.hdmarx, HAL_DMA_XFER_CPLT_CB_ID, HAL_DMA_TxCpltCallback);

    ECLIC_Register_IRQ(DMA_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 10, 0, USER_DMA_IRQHandler);
}

void UserUart_vInit(void)
{
    USER_vUartHwInit();
    USERUart_DMA_Init();

    fifo_init(&UserUart_Workbuf.Sendfifo, UserUart_Workbuf.SendBuf, CONFIG_USER_UART_SEND_BUF_SIZE_MAX, 1);
    fifo_init(&UserUart_Workbuf.Recvfifo, UserUart_Workbuf.RecvBuf, CONFIG_USER_UART_RECV_BUF_SIZE_MAX, 1);

    COM_Uart_u8TxActive = 0;

    UsrUart_StartDMARx();
}

void UserUart_vTaskInit(void)
{
    rt_thread_init(&UserUart_tid, "UserUart", UserUart_vMainTask, NULL, UserUart_thread_stack,
            UserUart_THREAD_STACK_SIZE, UserUart_THREAD_PRIORITY, UserUart_THREAD_TIMESLICE);
    rt_thread_startup(&UserUart_tid);

}

void UserUart_vMainTask(void* pvParameters)
{
    rt_uint32_t r_event;
    rt_event_init(&EvtHandler, "event", RT_IPC_FLAG_FIFO);

    UserUart_vInit();
    AHCOM_vInit();

    for(;;)
    {
        rt_event_recv(&EvtHandler, /*Event handler */
                            EVENT_ISR_UART_RECEIVE_IDLE,    /* interesting event */
                            RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR,
                            RT_WAITING_FOREVER,
                            (&r_event));      /* wait time */

        uint16_t len;
        #if CONFIG_UART_TEST_ROLLBACK
        static uint32_t rec_cnt = 0;
        #endif

        while(1)
        {
            len = fifo_readable_item_count(&UserUart_Workbuf.Recvfifo);
            if (len >= CUSTOM_UART_PARSE_ONCE_SIZE)
            {
                len = CUSTOM_UART_PARSE_ONCE_SIZE;
            }
            else if (len == 0)
            {
                break;
            }

            fifo_read_batch(&UserUart_Workbuf.Recvfifo, UserUart_Workbuf.customer_parse_buf, len);

            #if CONFIG_UART_TEST_ROLLBACK
            rec_cnt += len;
            UserUart_InsertDataToSendFifoAndStartSend(UserUart_Workbuf.customer_parse_buf, len);
            #else
            CUSTOM_UART_PARSE_FUNC(UserUart_Workbuf.customer_parse_buf, len);
            #endif
        }
    }
}

void UserUart_InsertDataToSendFifoAndStartSend(uint8_t *pData, uint16_t dataLen)
{
	int8_t ret;
	
	ret = fifo_write_batch(&UserUart_Workbuf.Sendfifo, pData, dataLen);
	
	if (ret == 1)
	{
	    if (COM_Uart_u8TxActive == 0)
	    {
	        COM_Uart_u8TxActive = 1;
            /* Enable the UART Transmit data register empty Interrupt */
            __HAL_UART_ENABLE_IT(&UserUart_Workbuf.huart_user, UART_IT_TXE);
	    }
		return ;
	}
	
	return ;
}

void UserUart_IRQTxHandler(UART_HandleTypeDef *huart)
{
    uint8_t temp = 0;
    uint8_t res = 0;

    res = fifo_read(&UserUart_Workbuf.Sendfifo, &temp);

    if (res)
    {
        huart->Instance->DR = temp;
    }
    else
    {
        COM_Uart_u8TxActive = 0;
        /* Disable the UART Transmit Complete Interrupt */
        __HAL_UART_DISABLE_IT(huart, UART_IT_TXE);
    }
}

#endif
