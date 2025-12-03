#ifndef _HGIC_PORTING_DEFS_H_
#define _HGIC_PORTING_DEFS_H_

#ifndef typeof
#define typeof __typeof__
#endif

//#define HGIC_DEVICE_PRODUCT_4001    0
//#define HGIC_DEVICE_PRODUCT_4002    1
//#define HGIC_DEVICE_PRODUCT_4102    2
//#define HGIC_DEVICE_PRODUCT_4103    3
//#define HGIC_DEVICE_PRODUCT_4104    4
//#define HGIC_DEVICE_PRODUCT_8400    5
//#define HGIC_DEVICE_PRODUCT_8410    6
//#define HGIC_DEVICE_PRODUCT_8000    7

#define HGIC_VENDOR_ID  (0xA012)
#define HGIC_WLAN_4001  (0x4001)
#define HGIC_WLAN_4002  (0x4002)
#define HGIC_WLAN_4102  (0x4102)
#define HGIC_WLAN_4103  (0x4103)
#define HGIC_WLAN_4104  (0x4104)
#define HGIC_WLAN_8400  (0x8400)
#define HGIC_WLAN_8410  (0x8410)
#define HGIC_WLAN_8000  (0x8000)

enum{
#ifdef HGIC_WLAN_4001
    HGIC_DEVICE_PRODUCT_4001,
#endif
#ifdef HGIC_WLAN_4002
    HGIC_DEVICE_PRODUCT_4002,
#endif
#ifdef HGIC_WLAN_4102
    HGIC_DEVICE_PRODUCT_4102,
#endif
#ifdef HGIC_WLAN_4103
    HGIC_DEVICE_PRODUCT_4103,
#endif
#ifdef HGIC_WLAN_4104
    HGIC_DEVICE_PRODUCT_4104,
#endif
#ifdef HGIC_WLAN_8400
    HGIC_DEVICE_PRODUCT_8400,
#endif
#ifdef HGIC_WLAN_8410
    HGIC_DEVICE_PRODUCT_8410,
#endif
#ifdef HGIC_WLAN_8000
    HGIC_DEVICE_PRODUCT_8000,
#endif
    HGIC_DEVICE_PRODUCT_MAX,
};

#ifndef MALLOC
#define MALLOC(size)    rt_malloc(size)
#endif

#ifndef FREE
#define FREE(ptr)       rt_free(ptr)
#endif

#ifndef MALLOC_ALIGN
#define MALLOC_ALIGN(size, align)    rt_malloc_align(size, align)
#endif

#ifndef FREE_ALIGN
#define FREE_ALIGN(ptr)       rt_free_align(ptr)
#endif

#ifndef ASSERT
extern void os_assert(unsigned int arg, char *func, unsigned int line, char *caller);
#define ASSERT(arg)     os_assert(arg, (char *)__FUNCTION__, __LINE__, __builtin_return_address(0))
#endif


#define HZ              (1000L)
#define MSEC_PER_SEC	1000L
#define USEC_PER_MSEC	1000L
#define NSEC_PER_USEC	1000L
#define NSEC_PER_MSEC	1000000L
#define USEC_PER_SEC	1000000L
#define NSEC_PER_SEC	1000000000L
#define FSEC_PER_SEC	1000000000000000LL


#define jiffies             ((unsigned long)rt_tick_get())
#define jiffies_to_msecs(j) sys_jiffies_to_msecs((j))
#define msecs_to_jiffies(m) rt_tick_from_millisecond((m))
extern long rt_thread_sleep(unsigned int tick);
#define os_sleep_ms(ms) rt_thread_sleep((rt_tick_from_millisecond((ms))))

extern unsigned int sys_disable_irq(void);
extern void sys_enable_irq(unsigned int f);

char *strdup(const char *s);
#define print_lock()
#define print_unlock()

#define PRINTF rt_kprintf
#define printk rt_kprintf   

#ifndef simple_strtol
#define simple_strtol   strtol
#endif

#endif
