/*******************************************************************************
 * @file     system_gc9005.h
 * @brief    NMSIS Nuclei N/NX Device Peripheral Access Layer Header File for
 *           Device <Device>
 * @version  V1.00
 * @date     17. Dec 2019
 ******************************************************************************/

#ifndef __SYSTEM_GC9005_H__   /* ToDo: replace '<Device>' with your device name */
#define __SYSTEM_GC9005_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

uint32_t GetSystemCoreClock(void); /*!< System Clock Frequency (Core Clock)  */

/**
 * \brief Setup the microcontroller system.
 * \details
 * Initialize the System and update the SystemCoreClock variable.
 */
void SystemInit(void);

/**
 * \brief Register an exception handler for exception code EXCn
 */
void Exception_Register_EXC(uint32_t EXCn, unsigned long exc_handler);

/**
 * \brief Get current exception handler for exception code EXCn
 */
unsigned long Exception_Get_EXC(uint32_t EXCn);

/**
 * \brief Initialize eclic config
 */
void ECLIC_Init(void);

#include "core_feature_eclic.h"
/**
 * \brief  Initialize a specific IRQ and register the handler
 * \details
 * This function set vector mode, trigger mode and polarity, interrupt level and priority,
 * assign handler for specific IRQn.
 */
extern int32_t ECLIC_Register_IRQ(IRQn_Type IRQn, uint8_t shv, ECLIC_TRIGGER_Type trig_mode, uint8_t lvl, uint8_t priority, void* handler);

#ifdef __cplusplus
}
#endif
#endif /* __SYSTEM_GC9005_H__ */
