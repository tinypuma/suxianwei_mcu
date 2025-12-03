#ifndef USERUART_H
#define USERUART_H

/* Note: only set the switch to 1 when COM module will be compiled in system */
#define USER_UART_COMPILE_SWITCH                                      (0)


#define USER_UART_OK	  0
#define USER_UART_ERR     1


#define CONFIG_UART_TEST_ROLLBACK       (0)



/* Note: custmoer need to define own parse function format like ParseFunc(pbuf, count) */
#define CUSTOM_UART_PARSE_FUNC(pbuf, count)



#define CUSTOM_UART_PARSE_ONCE_SIZE     500

#define UserUart_THREAD_PRIORITY    4
#define UserUart_THREAD_STACK_SIZE  2048
#define UserUart_THREAD_TIMESLICE   5

#define CONFIG_USER_UARTX               UART0
#define CONFIG_UART_GPIOX               GPIOA
#define CONFIG_UART_TX_GPIO_PIN         GPIO_PIN_0
#define CONFIG_UART_RX_GPIO_PIN         GPIO_PIN_1
#define CONFIG_UART_AFX                 GPIO_AF4
#define CONFIG_USER_UART_BAUD           115200
#define CONFIG_UART_IRQ                 UART0_IRQn

#define CONFIG_DMA_HS_UART_RX           DMA_HS_UART0_RX
#define CONFIG_UART_RX_DMA_CHANNEL      DMA_CHANNEL2

#define CONFIG_USER_UART_DMA_RECV_BUF_SIZE_MAX  (1024)/*max 1024*/
#define CONFIG_USER_UART_SEND_BUF_SIZE_MAX	(1024)
#define CONFIG_USER_UART_RECV_BUF_SIZE_MAX	(1024)

/* Set Event Mask Bit */
#define EVENT_ISR_UART_RECEIVE_IDLE                      (0x01 << 0)

/* Define a micro function to hide interal variable to other module */
#define UsrUart_xEventGroupSetBits(uxBitsToSet)  rt_event_send(&EvtHandler, uxBitsToSet)

#define UsrUart_xEventGroupSetBitsFromISR(uxBitsToSet)    rt_event_send(&EvtHandler, uxBitsToSet)



typedef struct
{
    uint8_t SendBuf[CONFIG_USER_UART_SEND_BUF_SIZE_MAX];
    uint8_t RecvBuf[CONFIG_USER_UART_RECV_BUF_SIZE_MAX];
    uint8_t customer_parse_buf[CUSTOM_UART_PARSE_ONCE_SIZE];

	UART_HandleTypeDef huart_user;
	DMA_HandleTypeDef  hdmarx_user;
	
	Fifo_t Sendfifo;
	Fifo_t Recvfifo;
}UserUart_stWorkbuf;

void UserUart_InsertDataToSendFifoAndStartSend(uint8_t *pData, uint16_t dataLen);
void UserUart_vTaskInit(void);
int create_hal_uart_dma_tid(void);
int hal_uart_dma_impl(void);


#endif
