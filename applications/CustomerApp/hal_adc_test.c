#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"

/* ADC1_IN5 ---------- PB10 */
#define TEST_ADC            ADC1
#define TEST_ADC_CHANNEL    ADC_CHANNEL_5   /* ADC 通道 */

static ADC_HandleTypeDef handle_adc = {0};

static void hal_adc_thread_entry(void *parameter)
{
    uint16_t value = 0;
    uint16_t vol = 0;

    handle_adc.Instance = TEST_ADC;
    HAL_ADC_StructInit(&handle_adc);
    handle_adc.Init.Channel = TEST_ADC_CHANNEL;
    HAL_ADC_Init(&handle_adc);

    while(1)
    {
        HAL_ADC_SetChannel(&handle_adc, TEST_ADC_CHANNEL);
        HAL_ADC_Start(&handle_adc);

        /* Wait for the ADC to convert */
        while(!__HAL_ADC_GET_DONE(&handle_adc))
        {
            rt_thread_delay(1);
        }

        HAL_ADC_GetValue(&handle_adc, &value, 1);
        rt_kprintf("the value is :%d \n", value);

        rt_thread_delay(50);
    }
}

/*线程创建 ---start for*/
#define THREAD_PRIORITY    20
#define THREAD_STACK_SIZE  2048
#define THREAD_TIMESLICE   5

static struct rt_thread tid_adc_gpio;
rt_align(4)
static rt_uint8_t thread_stack[THREAD_STACK_SIZE];
int create_hal_adc_thread(void)
{
    rt_thread_init(&tid_adc_gpio, "hal_adc", hal_adc_thread_entry, NULL, thread_stack,
                   THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    rt_thread_startup(&tid_adc_gpio);

    return 0;
}

int hal_adc_impl(void)
{
    create_hal_adc_thread();
}
INIT_APP_EXPORT(hal_adc_impl);

