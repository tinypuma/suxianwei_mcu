#ifndef __GC90XX_CPU_CORE_H__
#define __GC90XX_CPU_CORE_H__

#ifdef __cplusplus
 extern "C" {
#endif

#define EMBEDDED_GC9005                     //for Embedded GC9005

//#define SYSTEM_FREERTOS                   //for Embedded GC9005 FreeRTOS
#define SYSTEM_RTTHREAD                     //for Embedded GC9005 RTThread
#ifdef SYSTEM_RTTHREAD
#include <rtconfig.h>
#endif

#define CORE_0
//#define CORE_1

#ifdef CORE_0
    #define CPU_CORE_0    0
#else
    #define CPU_CORE_1    1
#endif

#if(defined SOC_GC9005_DDR_08MB)
#define SRAM_SIZE_8M       1
#elif(defined SOC_GC9005_DDR_16MB)
#define SRAM_SIZE_16M       1
#elif(defined SOC_GC9005_DDR_32MB)
#define SRAM_SIZE_32M       1
#elif(defined SOC_GC9005_DDR_64MB)
#define SRAM_SIZE_64M       1
#elif(defined SOC_GC9005_DEBUG)
#define SRAM_SIZE_64M       1
#endif

#ifdef SYSTEM_RTTHREAD
#define PRINTF rt_kprintf
#else
#define PRINTF printf
#endif


#ifdef __cplusplus
}
#endif
#endif /* __GC90XX_CPU_CORE_H__ */
