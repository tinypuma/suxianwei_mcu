#ifndef _HGIC_OS_PORTING_H_
#define _HGIC_OS_PORTING_H_

#include <rtthread.h>
#include <rtdevice.h>
#include "FreeRTOS.h"
#include "task.h"
#include "os_defs.h"
#include "stdio.h"
#include "hgics_config.h"

extern long rt_hw_interrupt_disable(void);
extern void rt_hw_interrupt_enable(long level);

#define osWaitForever       (0xffffffffu)
#define HIGH_TASK_PROI      (RT_THREAD_PRIORITY_MAX/2)
#define NORMAL_TASK_PROI    (RT_THREAD_PRIORITY_MAX-2)

#ifndef HZ
#define HZ                  (1000L)
#endif
#define OS_TICKS_PER_SECOND RT_TICK_PER_SECOND

#ifndef NULL
#define NULL    0
#endif

//#ifndef TRUE
//#define TRUE    1
//#endif
//
//#ifndef FALSE
//#define FALSE   0
//#endif

#ifndef sys_memcpy
//extern void wifi_memory_copy(void *dst, void *src, unsigned long len);
static inline void sys_memcpy(void *dest, void *src, int len)
{
    rt_memcpy(dest, src, len);
}
#endif

static inline unsigned int os_disable_irq(void)
{
    return rt_hw_interrupt_disable();
}

static inline void os_enable_irq(unsigned int f)
{
    rt_hw_interrupt_enable(f);
}

static void hgic_assert(unsigned int arg, char *func, unsigned int line)
{
    if (!arg) {
        rt_kprintf("%s,%d:alios assert!ret:addr:%p\n", func, line, __builtin_return_address(0));
        while (1);
    }
}

#if 0

static inline void set_bit(int nr, volatile unsigned long *addr)
{
    unsigned int intr = os_disable_irq();
	unsigned long mask = BIT_MASK(nr);
	*addr  |= mask;
    os_enable_irq(intr);
}

/**
 * test_bit - Determine whether a bit is set
 * @nr: bit number to test
 * @addr: Address to start counting from
 */
static inline int test_bit(int nr, const volatile unsigned long *addr)
{
	return 1UL & (addr[BIT_WORD(nr)] >> (nr & (BITS_PER_LONG-1)));
}

/**
 * clear_bit - Clears a bit in memory
 * @nr: Bit to clear
 * @addr: Address to start counting from
 *
 * clear_bit() is atomic and may not be reordered.  However, it does
 * not contain a memory barrier, so if it is used for locking purposes,
 * you should call smp_mb__before_clear_bit() and/or smp_mb__after_clear_bit()
 * in order to ensure changes are visible on other processors.
 */
static inline void clear_bit(int nr, volatile unsigned long *addr)
{
    unsigned int intr = os_disable_irq();
	unsigned long mask = BIT_MASK(nr);
	*addr &= ~mask;
    os_enable_irq(intr);
}

#endif

#ifndef hgic_dbg
#define hgic_dbg(fmt, ...) rt_kprintf("%s:%d::"fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#endif

#ifndef hgic_err
#define hgic_err(fmt, ...) rt_kprintf("%s:%d::"fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#endif

#ifndef ASSERT
#define ASSERT(arg)                     RT_ASSERT(arg)//hgic_assert(arg,__FUNCTION__,__LINE__)
#endif

#ifndef MEMCPY
#define MEMCPY(dst,src,len)             rt_memcpy(dst,src,len)
#endif

#ifndef MEMSET
#define MEMSET(s,c,n)                   rt_memset(s, c, n)
#endif

#ifndef MALLOC
#define MALLOC(size)                    rt_malloc(size)
#endif

#ifndef FREE
#define FREE(ptr)                       rt_free(ptr)
#endif

#ifndef ZALLOC
extern void *osal_zalloc(unsigned long size);
#define ZALLOC(size)                    osal_zalloc(size)
#endif
    
#ifndef STRDUP
#define STRDUP(s)                       osal_strdup(s)
#endif
    
#ifndef REALLOC
#define REALLOC(p,s)                    osal_realloc(p,s)
#endif

#ifndef SDIO_DEVICE
#define SDIO_DEVICE(vend, dev) \
    .manufacturer = (vend), .product = (dev)
#endif

#ifndef USB_DEVICE
#define USB_DEVICE(vend, prod) \
    .idVendor = (vend), .idProduct = (prod)
#endif

typedef struct {
    unsigned int counter;
} os_atomic_t;

typedef struct {
    unsigned long long counter;
} os_atomic64_t;

#define os_atomic64_read(v)        ((v)->counter)
#define os_atomic_read(v)          ((v)->counter)

#define os_atomic_set(v,i)        ({ \
        int __mask__ = os_disable_irq();\
        ((v)->counter = i); \
        os_enable_irq(__mask__);\
    })
#define os_atomic_inc(v)           ({ \
        int __mask__ = os_disable_irq();\
        ((v)->counter++); \
        os_enable_irq(__mask__);\
    })
#define os_atomic_dec(v)           ({ \
        int __mask__ = os_disable_irq();\
        ((v)->counter--); \
        os_enable_irq(__mask__);\
    })
#endif
