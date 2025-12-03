#include <rtthread.h>
#include <rtdevice.h>

//测试管脚为 PB10 测试开发板为B200
#define ADC_DEV_NAME        "adc1"      /* ADC 设备名称 */
#define ADC_DEV_CHANNEL     5           /* ADC 通道 */

static void adc_vol_thread_entry(void* para)
{
    rt_adc_device_t adc_dev;
    rt_uint32_t value, vol;
    rt_err_t ret = RT_EOK;

    /* 查找设备 */
    adc_dev = (rt_adc_device_t)rt_device_find(ADC_DEV_NAME);
    if (adc_dev == RT_NULL)
    {
        rt_kprintf("adc sample run failed! can't find %s device!\n", ADC_DEV_NAME);
    }

    /* 使能设备 */
    ret = rt_adc_enable(adc_dev, ADC_DEV_CHANNEL);

    while(1)
    {
        /* 读取采样值 */
        value = rt_adc_read(adc_dev, ADC_DEV_CHANNEL);
        rt_kprintf("the value is :%d \n", value);

        rt_thread_delay(50);
    }
}

#define THREAD_PRIORITY    20
#define THREAD_STACK_SIZE  2048
#define THREAD_TIMESLICE   5

static struct rt_thread tid_adc_vol;
rt_align(4)
static rt_uint8_t thread_stack[THREAD_STACK_SIZE];
int create_adc_vol_sample_thread(void)
{
    rt_thread_init(&tid_adc_vol, "adc_vol", adc_vol_thread_entry, NULL, thread_stack,
                   THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    rt_thread_startup(&tid_adc_vol);

    return 0;
}

int adc_vol_sample(void)
{
    create_adc_vol_sample_thread();
}

INIT_APP_EXPORT(adc_vol_sample);
