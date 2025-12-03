/* See LICENSE of license details. */
#include <stdint.h>
#include <errno.h>
#include <gc9005_sdk_hal.h>
#include <gc9005.h>
#include <unistd.h>
#include <sys/types.h>
// #define UART_AUTO_ECHO

extern uint16_t HAL_UART_ReceiveData(UART_TypeDef* UARTx);
__WEAK ssize_t _read(int fd, void* ptr, size_t len)
{
    if (fd != STDIN_FILENO) {
        return -1;
    }

    uint8_t* readbuf = (uint8_t*)ptr;
    readbuf[0] = HAL_UART_ReceiveData(SOC_DEBUG_UART);
#ifdef UART_AUTO_ECHO
    HAL_UART_SendData(SOC_DEBUG_UART, readbuf[0]);
#endif
    return 1;
}
