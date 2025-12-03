#ifndef DIAGPLATFORM_H
#define DIAGPLATFORM_H

#include <rtthread.h>
#include <rtdevice.h>



#ifdef __cplusplus 
extern "C" {
#endif

#define USER_CAN_COMPILE_SWITCH                                      (0)



/* Synchronization with CFG, if interface changed, only need to redefine macro in .h file */
#define SYN_GET_CAN_RECV_ADDR                   0x123//(CFG_Get_can_recv_addr())
#define SYN_GET_CAN_SEND_ADDR                   0x123//(CFG_Get_can_send_addr())
#define SYN_GET_CAN_FILTER_ID0                  0x123
#define SYN_GET_CAN_FILTER_MASK0                0xFFFFFFFF
#define SYN_GET_CAN_FILTER_ID1                  0x123
#define SYN_GET_CAN_FILTER_MASK1                0xFFFFFFFF


#define SYN_GET_CAN_CHANEL                      CANFD1
#define SYN_GET_CAN_BAUD_SLOW                   CANFD_BAUDRATE_250kbps
#define SYN_GET_CAN_BAUD_FAST                   CANFD_BAUDRATE_500kbps
#define SYN_GET_CAN_TX_PORT                     GPIOA
#define SYN_GET_CAN_TX_PIN                      GPIO_PIN_3
#define SYN_GET_CAN_RX_PORT                     GPIOA
#define SYN_GET_CAN_RX_PIN                      GPIO_PIN_2

#define SYN_GET_CAN_IF_TRANSCEIVER_CTRL         0
#define SYN_GET_CAN_TRANSCEIVER_PORT            GPIOB
#define SYN_GET_CAN_TRANSCEIVER_PIN             GPIO_PIN_23

#define UserCan_THREAD_PRIORITY    4
#define UserCan_THREAD_STACK_SIZE  2048
#define UserCan_THREAD_TIMESLICE   5

//#define UserCanFrame_TYPE_IS_STD

/* Note: custmoer need to define own parse function format like ParseFunc(id, pbuf, count) */
#define CUSTOM_CAN_PARSE_FUNC(id, pbuf, count)


void UsrCan_vInit(void);
uint32_t UsrCan_SendMessage(uint32_t id, uint8_t* pdata, uint8_t dlc);


#ifdef __cplusplus 
}
#endif

#endif  //end of DIAGPLATFORM_H

