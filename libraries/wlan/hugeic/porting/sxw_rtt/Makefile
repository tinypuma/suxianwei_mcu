PORTING=sxw_rtt
CROSS_PREFIX    ?= /opt/sxw/gcc/bin/riscv64-unknown-elf-
TOPDIR = $(shell pwd)/../../../gc9005-lib/GC9005LIB
TARGET_PORTING = libhgicporting.a 
SYS_INC_DIR := /opt/sxw/gcc/riscv64-unknown-elf/include

#CFLAGS += -D__IDE_RV_CORE=n600f -DCHIP_GC9005 -DUSE_HAL_DRIVER -DRT_USING_NEWLIB  -DVECTOR_TABLE_REMAPPED -ffunction-sections -fdata-sections -fno-common -O2 -Os -std=gnu11 -ffunction-sections -fdata-sections -fno-common -g -D__IDE_RV_CORE=n600f -DCHIP_GC9005 -DUSE_HAL_DRIVER -DVECTOR_TABLE_REMAPPED  -std=gnu11 -MMD -MP -MF

#CFLAGS += -D__IDE_RV_CORE=n600f -DCHIP_GC9005 -DUSE_HAL_DRIVER -DRT_USING_NEWLIB  -DVECTOR_TABLE_REMAPPED -ffunction-sections -fdata-sections -fno-common -O2 -Os -std=gnu11 #-fno-common -g -D__IDE_RV_CORE=n600f -DCHIP_GC9005 -DUSE_HAL_DRIVER -DVECTOR_TABLE_REMAPPED -std=gnu11 -MMD -MP
CFLAGS += -D__IDE_RV_CORE=n600f -DCHIP_GC9005 -DUSE_HAL_DRIVER -DRT_USING_NEWLIB  -DVECTOR_TABLE_REMAPPED -ffunction-sections -fdata-sections -fno-common -O2 -Os -std=gnu11 -fno-common -g -D__IDE_RV_CORE=n600f -DCHIP_GC9005 -DUSE_HAL_DRIVER -DVECTOR_TABLE_REMAPPED -std=gnu11 -MMD -MP
-mabi=ilp32e -mtune=e902 -march=rv32emcxtheadse   -DUSE_HAL_DRIVER  -DCHIP_GC9002   -O0  -g3  -Wall -ffunction-sections -fdata-sections -Wall -Wno-unused-function -Wno-unused-but-set-variable -Wno-comment -Wno-unused-variable -Wno-maybe-uninitialized -march=rv32imafc -mabi=ilp32f -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -O0 -ffunction-sections -fdata-sections -fno-common  -g -D__IDE_RV_CORE=n600f -DCHIP_GC9005 -DUSE_HAL_DRIVER -DVECTOR_TABLE_REMAPPED 
CFLAGS += -D__RTOS__ -DCONFIG_HGIC_2G -DSXW_RTT -Dsxw_rtt  -DCONFIG_HGIC_SDIO -DSDIO_DRIVER_EXT -DCONFIG_SDIO_REINIT $(INCLUDE)

CC           = $(CROSS_PREFIX)gcc
AR           = $(CROSS_PREFIX)ar
STRIP	     = $(CROSS_PREFIX)strip

INCLUDE += -I$(TOPDIR)/rt-thread/include \
			-I$(TOPDIR) \
			-I$(TOPDIR)/rt-thread/components/cplusplus \
			-I$(TOPDIR)/rt-thread/components/dfs/filesystems/devfs \
			-I$(TOPDIR)/rt-thread/components/dfs/filesystems/elmfat \
			-I$(TOPDIR)/rt-thread/components/dfs/include \
			-I$(TOPDIR)/rt-thread/components/drivers/audio \
			-I$(TOPDIR)/rt-thread/components/drivers/include \
			-I$(TOPDIR)/rt-thread/components/drivers/spi/sfud/inc \
			-I$(TOPDIR)/rt-thread/components/drivers/spi \
			-I$(TOPDIR)/rt-thread/components/finsh \
			-I$(TOPDIR)/rt-thread/components/libc/compilers/newlib \
			-I$(TOPDIR)/rt-thread/components/libc/pthreads \
			-I$(TOPDIR)/rt-thread/components/libc/time \
			-I$(TOPDIR)/rt-thread/components/net/at/at_socket \
			-I$(TOPDIR)/rt-thread/components/net/at/include \
			-I$(TOPDIR)/rt-thread/components/net/lwip-2.0.2/src/arch/include \
			-I$(TOPDIR)/rt-thread/components/net/lwip-2.0.2/src/include/netif \
			-I$(TOPDIR)/rt-thread/components/net/lwip-2.0.2/src/include \
			-I$(TOPDIR)/rt-thread/components/net/lwip-2.0.2/src \
			-I$(TOPDIR)/rt-thread/components/net/netdev/include \
			-I$(TOPDIR)/rt-thread/components/net/sal_socket/impl \
			-I$(TOPDIR)/rt-thread/components/net/sal_socket/include/dfs_net \
			-I$(TOPDIR)/rt-thread/components/net/sal_socket/include/socket/sys_socket \
			-I$(TOPDIR)/rt-thread/components/net/sal_socket/include/socket \
			-I$(TOPDIR)/rt-thread/components/net/sal_socket/include \
			-I$(TOPDIR)/rt-thread/include \
			-I$(TOPDIR)/rt-thread/libcpu/risc-v/nuclei \
			-I$(TOPDIR)/rt-thread/components/net/sal_socket/include \
			-Include$(TOPDIR)/rtconfig_preinc.h -std=gnu11 \
			-I$(SYS_INC_DIR) \

_src = msg_queue.c \
        mutex.c \
        semaphore.c \
        timer.c \
        workqueue.c \
	    wifi_dev.c \
	    common.c \
        firmware.c \
		sdio.c \
		hgics_test.c \


_objs = $(patsubst %.c, %.o, $(_src))

#build rule

fmac: $(_objs)
	cp $(_objs) $(TOPDIR)/../../hugeic/build/fmac/porting/sxw_rtt

smac: $(_objs)
	cp $(_objs) $(TOPDIR)/../../hugeic/build/smac/porting/sxw_rtt
#	$(AR) -rsv $(TARGET_PORTING) $(_objs) 

%.o:%.c
	$(CC) -c $(CFLAGS) -o $@ $<

clean:
	rm -rf $(_objs)
	rm -rf *.a
