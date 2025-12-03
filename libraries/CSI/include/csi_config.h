#ifndef __CSI_CONFIG_H__
#define __CSI_CONFIG_H__

#define CONFIG_CPU_GC9005               1U
#define CONFIG_SYSTEM_SECURE            1U
#define CONFIG_RTOS_ENABLE              0U

/* @note Please set it to 0
 * @mark E902M core not support none vector interrupt
 */
#define CONFIG_CSI_NON_VECTOR           1U

#ifndef CONFIG_SYSTICK_HZ
#define CONFIG_SYSTICK_HZ               1000   //1/CONFIG_SYSTICK_HZ s
#endif

#define CONFIG_QSPI_FLASH_FREQ          CSI_QSPI_FREQ_MAX

/* @note csi driver switch define
 * @mark none
 */
#define CONFIG_CSI_DRV_TICK_ENABLED
#define CONFIG_CSI_DRV_GPIO_ENABLED
#define CONFIG_CSI_DRV_GPIO_PIN_ENABLED
#define CONFIG_CSI_DRV_PIN_ENABLED
#define CONFIG_CSI_DRV_DMA_ENABLED
#define CONFIG_CSI_DRV_UART_ENABLED
#define CONFIG_CSI_DRV_TIMER_ENABLED
#define CONFIG_CSI_DRV_WDT_ENABLED
#define CONFIG_CSI_DRV_CRC_ENABLED
#define CONFIG_CSI_DRV_RTC_ENABLED
#define CONFIG_CSI_DRV_SPI_ENABLED
#define CONFIG_CSI_DRV_IIC_ENABLED
#define CONFIG_CSI_DRV_PWM_ENABLED
#define CONFIG_CSI_DRV_PORTING_ENABLED
#define CONFIG_CSI_DRV_QSPI_ENABLED
#define CONFIG_CSI_DRV_SPIFLASH_ENABLED
#define CONFIG_CSI_DRV_I2S_ENABLED
#define CONFIG_CSI_DRV_TRIANGLE_ENABLED
#define CONFIG_CSI_DRV_DRAM_CACHE_FLASH_ENABLED

#ifdef CONFIG_CSI_DRV_PWM_ENABLED
/* @note If you want use motor pwm channel, must set it to 1
 */
#define CONFIG_CSI_DRV_MOTOR_PWM        1U
#endif /* CONFIG_CSI_DRV_PWM_ENABLED */

/* @note AT client driver frame switch define
 * @mark none
 */
#define CONFIG_AT_CLIENT_ENABLE     0U
#define CONFIG_NETDEV_ENABLE        0U
#define CONFIG_SAL_ENABLE           0U


#endif /* __CSI_CONFIG_H__ */
