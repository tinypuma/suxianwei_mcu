/* Customer Application Enterance File */
#include "board.h"
#include <rtthread.h>
#include <rtdevice.h>
#include "fifo.h"
#include "user_uart.h"
#include "user_can.h"
#include "gc90x_shmemmanage.h"
#include "gc90x_shmemtransport.h"
#include "UserInterface.h"
#include "CustomerAppMain.h"

extern int shared_mem_init(void);

rt_align(RT_ALIGN_SIZE)
static rt_uint8_t CustApp_thread_stack[CustApp_THREAD_STACK_SIZE];
static struct rt_thread CustApp_tid;

int shared_mem_init(void)
{
    InitQueues();
    HAL_SharedRAM_InterruptENABLE();
}

void User_vInit(void)
{
    UserInterface_register();

    pUserInterface->reg_transmit_control_init();

    pUserInterface->display_logic_setup();

    shared_mem_init();
}

void User_vMainTask(void* pvParameters)
{
    uint8_t result = SEND_NULL;

	User_vInit();
    
	for(;;)
	{
	    pUserInterface->display_logic_loop();

	    result = pUserInterface->reg_transmit_control();
		if(result > SEND_SUCCESS)
		{
		    pUserInterface->reg_transmit_err_callback(result);
		}

		SHMEM_Function();

		rt_thread_mdelay(10);
	}
}


int32_t User_i32CreateTask(void)
{
    rt_thread_init(&CustApp_tid, "UserTask", User_vMainTask, NULL, CustApp_thread_stack,
            CustApp_THREAD_STACK_SIZE, CustApp_THREAD_PRIORITY, CustApp_THREAD_TIMESLICE);
    rt_thread_startup(&CustApp_tid);
}

void CustApp_vInitEnterance(void)
{
	User_i32CreateTask();
#if USER_UART_COMPILE_SWITCH
	UserUart_vTaskInit();
#endif
	int hal_uart_dma_impl();
#if USER_CAN_COMPILE_SWITCH
	UsrCan_vInit();
#endif
}




