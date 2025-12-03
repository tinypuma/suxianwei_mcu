TARGET_FMAC = libhgicf.a
TARGET_SMAC = libhgics.a
#TARGET_TEST = libhgictest.a
#TARGET_PORTING = libhgicporting.a 
TARGET_LIB  = libdrv_wifi_txw80x.a

PORTING=sxw_rtt

ifeq ($(PORTING), ak_rtt)
# AK_RTT
TARGET_FMAC = libdrv_hgicf.a
TARGET_SMAC = libdrv_hgics.a
TARGET_TEST = libdrv_hgictest.a

CROSS_PREFIX    ?= arm-anykav500-eabi-

TOPDIR = $(shell pwd)/..
INSTALL_DIR = $(TOPDIR)/os/driver
INCLUDE += -I$(TOPDIR)/os/kernel/bsp/anyka \
           -I$(TOPDIR)/os/kernel/include \
		   -I$(TOPDIR)/os/kernel/bsp/anyka/include \
		   -I$(TOPDIR)/os/kernel/components/finsh \
		   -I$(TOPDIR)/os/kernel/components/drivers/include \
   		   -I$(TOPDIR)/os/kernel/components/drivers/include/drivers \
		   -I$(TOPDIR)/os/kernel/components/drivers/wlan \
		   -I$(TOPDIR)/os/kernel/components/dfs/include \
		   -I$(TOPDIR)/os/driver/include_inner \
		   -I$(TOPDIR)/os/kernel/components/net/lwip-2.1.0/src \
		   -I$(TOPDIR)/os/kernel/components/net/lwip-2.1.0/src/include \
		   -I$(TOPDIR)/os/kernel/components/net/lwip-2.1.0/src/arch/include

CFLAGS 	+= -O2 -mcpu=arm926ej-s -std=c99 -mlittle-endian -fno-short-enums -fno-builtin -nostdlib -static -nostartfiles  -mlong-calls \
           -DHAVE_CCONFIG_H -D_POSIX_REALTIME_SIGNALS -DAK_RTOS -DRT_USING_NEWLIB

CFLAGS += -ffunction-sections -fdata-sections -DAK_RTT -fno-strict-aliasing

# FH_RTT
else ifeq ($(PORTING), fh_rtt)
#CROSS_PREFIX    ?= /opt/fullhan/toolchain/arm-fullhan-linux-uclibcgnueabi/bin/arm-fullhan-linux-uclibcgnueabi-
CROSS_PREFIX    ?= /opt/fullhan/toolchain/arm-2013.11/bin/arm-none-eabi-
#CROSS_PREFIX     ?= arm-none-eabi-
INSTALL_DIR = $(TOPDIR)/bsp/rt-thread/components/wifi/hugeic/build
TOPDIR = $(shell pwd)/../../../../..
INCLUDE += 
	   
CFLAGS += -mcpu=arm1176jzf-s -mfpu=vfp -mfloat-abi=soft -mno-unaligned-access \
	-Wall -Wno-error=sequence-point \
	-fno-strict-aliasing -Wno-address -O2 -D__RTOS__ -DCONFIG_HGIC_2G \
 
CFLAGS += -ffunction-sections -fdata-sections -DFH_RTT -DRT_USING_LIBC

else ifeq ($(PORTING), tds)
CROSS_PREFIX    ?= /mips-sde/bin/../bin/sde-
INSTALL_DIR = $(TOPDIR)/ddkt2
TOPDIR = $(shell pwd)/../../../../..
		   
CFLAGS += -membedded-data -ffunction-sections -g -EL -mips2 -O1 -msoft-float -fsigned-char -W -D_DEBUG_VERSION_ -D_H1512_ -D_HQ_TDS_ -D__RTOS__ -DCONFIG_HGIC_2G -DTDS -Dtds  -DCONFIG_HGIC_USB

else ifeq ($(PORTING), ecos)
CROSS_PREFIX    ?= /usr/gcc_sphe1500/gnutools/bin/mipsel-sunplus-elf-
TOPDIR = $(shell pwd)/../..
INCLUDE +=
INSTALL_DIR = $(TOPDIR)/lib
CFLAGS += -mips32r2 -mtune=mips32r2 -EL -msoft-float -Wall -Wpointer-arith -Wstrict-prototypes -Winline -Wundef  -O2 -ggdb -ffunction-sections -fdata-sections  -fno-exceptions -mmemcpy -Winline -fno-common -D_KERNEL -DNET_APP_SUPPORT -DUSB_SUPPORT -DUSB_SUPPORT_GENERAL -DSUPPORT_USB_TEST -DSUPPORT_USERDATA_COMPRESS -DMEMORY_512Mb_WIFI_TEMP_REDUCE -DSUPPORT_ETHERNET -DNET_WIFI_SUPPORT -DNET_SUPPORT -DSUPPORT_INTERNALDEMOD_MEMPOOL -DCONFIG_MULTI_WIFI_SUPPORT -DNET_WIFI_NEW_READWRITE -DNET_WIFI_TXW801 -DSOFTWARE_STACK_SUNPLUS -DID_MODULE=ID_m_kernel

CFLAGS += -D__RTOS__ -DCONFIG_HGIC_2G -DECOS -Decos  -DCONFIG_HGIC_USB 

else ifeq ($(PORTING), ak_alios)
CROSS_PREFIX    ?= /opt/arm-alios-eabi/bin/arm-none-eabi-
TOPDIR = $(shell pwd)/../../../..
INCLUDE +=
INSTALL_DIR = $(TOPDIR)/os/driver
CFLAGS += -D__CHIP_AK39EV33X_SERIES -mlittle-endian -mcpu=arm926ej-s -mfpu=auto -mfloat-abi=soft -fno-delete-null-pointer-checks -mno-unaligned-access -fno-short-enums -fno-builtin-memcopy -fno-builtin-memmove -fno-builtin-memset -ggdb -O2 -fsigned-char -ffunction-sections -fdata-sections -fno-common -std=gnu11 -nostdlib -static -nostartfiles  -mlong-calls  -DCUSTOM_FEATURE_MAC  -DCONFIG_RATE_TXPOWER -DRT_USING_NEWLIB -DHAVE_CCONFIG_H -D_POSIX_REALTIME_SIGNALS -DMACH_AK39EV330 -DKERNEL_ALIOS -DCHIP_SERIES=AK37E -g

CFLAGS += -D__RTOS__ -DCONFIG_HGIC_2G -DALIOS -Dalios  -DCONFIG_HGIC_USB 

else ifeq ($(PORTING), jl_rtos)
CROSS_PREFIX    ?= /opt/jieli/pi32v2/bin/
#SYS_INC_DIR 	:= $(CROSS_PREFIX)/../include
#add jl_rtos cross compiler path
TOPDIR = $(shell pwd)/../../../
INCLUDE += 
#do nothing
INSTALL_DIR = $(TOPDIR)/include_lib/liba/dv17
CFLAGS += -target pi32v2 -mcpu=r3 -integrated-as -flto -Wuninitialized -Wno-invalid-noreturn -fno-common -integrated-as -Oz -flto -fallow-pointer-null -fprefer-gnu-section -Wno-shift-negative-value -mllvm -pi32v2-large-program=true -fms-extensions -g -w -fno-exceptions -fno-rtti -fno-unwind-tables -ffunction-sections -fdata-sections 
-fmessage-length=0 -U__STRICT_ANSI__ 

else ifeq ($(PORTING), sxw_rtt)
CROSS_PREFIX    ?= /opt/sxw/gcc/bin/riscv64-unknown-elf-
TOPDIR = $(shell pwd)
INCLUDE += 
#do nothing
INSTALL_DIR = $(TOPDIR)
CFLAGS += -D__IDE_RV_CORE=n600f -DCHIP_GC9005 -DUSE_HAL_DRIVER -DRT_USING_NEWLIB  -DVECTOR_TABLE_REMAPPED -ffunction-sections -fdata-sections -fno-common -O2 -Os -std=gnu11 -fno-common -g -D__IDE_RV_CORE=n600f -DCHIP_GC9005 -DUSE_HAL_DRIVER -DVECTOR_TABLE_REMAPPED -std=gnu11 -MMD -MP
-mabi=ilp32e -mtune=e902 -march=rv32emcxtheadse   -DUSE_HAL_DRIVER  -DCHIP_GC9002   -O0  -g3  -Wall -ffunction-sections -fdata-sections -Wall -Wno-unused-function -Wno-unused-but-set-variable -Wno-comment -Wno-unused-variable -Wno-maybe-uninitialized -march=rv32imafc -mabi=ilp32f -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -O0 -ffunction-sections -fdata-sections -fno-common  -g -D__IDE_RV_CORE=n600f -DCHIP_GC9005 -DUSE_HAL_DRIVER -DVECTOR_TABLE_REMAPPED 

CFLAGS += -D__RTOS__ -DCONFIG_HGIC_2G -DSXW_RTT -Dsxw_rtt  -DCONFIG_HGIC_SDIO -DSDIO_DRIVER_EXT -DCONFIG_SDIO_REINIT

#RTOS EXTRA CFLAGS

else ifeq ($(PORTING), xxxxxxxx)

endif

##############################################################################################
##############################################################################################
# Tools
CC           = $(CROSS_PREFIX)gcc
AR           = $(CROSS_PREFIX)ar
STRIP	     = $(CROSS_PREFIX)strip

INC_PATH_FMAC = $(INCLUDE)
INC_PATH_SMAC = $(INCLUDE)

INC_PATH_FMAC += -I$(shell pwd) \
		         -I$(shell pwd)/include \
		         -I$(shell pwd)/lib \
				 -I$(shell pwd)/hgic_fmac 
			
INC_PATH_SMAC += -I$(shell pwd) \
		         -I$(shell pwd)/include \
		         -I$(shell pwd)/lib \
		         -I$(shell pwd)/hgic_smac/umac \
		         -I$(shell pwd)/hgic_smac/umac/app/src \
				 -I$(shell pwd)/hgic_smac/umac/app/src/utils \
			     -I$(shell pwd)/hgic_smac/umac/app/wpa_supplicant \
		         -I$(shell pwd)/hgic_smac/umac/hgloop

CFLAGS_FMAC = $(CFLAGS) $(INC_PATH_FMAC) -DHGIC_FMAC
CFLAGS_SMAC = $(CFLAGS) $(INC_PATH_SMAC) -DHGIC_SMAC -DCONFIG_HGIC_UMAC

SUBDIRS := $(shell find . -maxdepth 10 -type d)

fmac_src = lib/bitmap.c \
		lib/crc32.c \
		lib/find_bit.c \
		lib/hrtimer.c \
		lib/hweight.c \
		lib/jiffies.c \
        lib/netdevice.c \
		lib/random.c \
		lib/rbtree.c \
		lib/skb_list.c \
		lib/skbuff.c \
		lib/skbuff_i.c \
		lib/workqueue.c\
		utils/if_usb.c \
		utils/ota.c \
		utils/fwdl.c \
		utils/fwctrl.c \
		utils/utils.c \
		utils/fwinfo.c \
		utils/ioctl.c \
		hgic_fmac/core.c \
		hgic_fmac/event.c \

smac_src = lib/bitmap.c \
		lib/crc32.c \
		lib/find_bit.c \
		lib/hrtimer.c \
		lib/hweight.c \
		lib/jiffies.c \
		lib/netdevice.c \
		lib/random.c \
		lib/rbtree.c \
		lib/skbuff.c \
		lib/skbuff_i.c \
		lib/string.c \
		lib/workqueue.c \
		lib/gcd.c \
		lib/os.c \
		utils/if_sdio.c \
		utils/ota.c \
		utils/fwdl.c \
		utils/fwctrl.c \
		utils/utils.c \
		utils/fwinfo.c \
		utils/ioctl.c \
		utils/iwpriv.c \
		utils/wpas_hapd.c \
		utils/hgics.c \
		utils/blenc.c \
		utils/hgics_blenc.c \
		hgic_smac/11bgn.c \
		hgic_smac/ap.c \
		hgic_smac/core.c \
		hgic_smac/event.c \
		hgic_smac/rx.c \
		hgic_smac/xmit.c \
		hgic_smac/hw.c \
		hgic_smac/util.c \
		hgic_smac/umac/cfg80211/core.c \
		hgic_smac/umac/cfg80211/ap.c \
		hgic_smac/umac/cfg80211/chan.c \
		hgic_smac/umac/cfg80211/ibss.c \
		hgic_smac/umac/cfg80211/mesh.c \
		hgic_smac/umac/cfg80211/mlme.c \
		hgic_smac/umac/cfg80211/nl80211.c \
		hgic_smac/umac/cfg80211/scan.c \
		hgic_smac/umac/cfg80211/util.c \
		hgic_smac/umac/cfg80211/reg.c \
		hgic_smac/umac/cfg80211/pmsr.c \
		hgic_smac/umac/hglink/hglink.c \
		hgic_smac/umac/hglink/nlattr.c \
		hgic_smac/umac/hgloop/hgloop.c \
		hgic_smac/umac/mac80211/cfg.c \
		hgic_smac/umac/mac80211/chan.c \
		hgic_smac/umac/mac80211/he.c \
		hgic_smac/umac/mac80211/ht.c \
		hgic_smac/umac/mac80211/iface.c \
		hgic_smac/umac/mac80211/main.c \
		hgic_smac/umac/mac80211/mlme.c \
		hgic_smac/umac/mac80211/rx.c \
		hgic_smac/umac/mac80211/sta_info.c \
		hgic_smac/umac/mac80211/status.c \
		hgic_smac/umac/mac80211/tx.c \
		hgic_smac/umac/mac80211/util.c \
		hgic_smac/umac/mac80211/vht.c \
		hgic_smac/umac/mac80211/wme.c \
		hgic_smac/umac/mac80211/scan.c \
		hgic_smac/umac/mac80211/driver-ops.c \
		hgic_smac/umac/mac80211/key.c \
		hgic_smac/umac/mac80211/offchannel.c \
		hgic_smac/umac/mac80211/tdls.c \
		hgic_smac/umac/mac80211/agg-rx.c \
		hgic_smac/umac/mac80211/agg-tx.c \
		hgic_smac/umac/mac80211/ibss.c \
		hgic_smac/umac/mac80211/ocb.c \
		hgic_smac/umac/mac80211/spectmgmt.c \
		hgic_smac/umac/mac80211/s1g.c \
		hgic_smac/umac/mac80211/wbnat.c \
		hgic_smac/umac/mac80211/wbnat_arp.c \
		hgic_smac/umac/mac80211/wbnat_ip.c \
		hgic_smac/umac/app/hostapd/hapd.c \
		hgic_smac/umac/app/hostapd/eap_register.c \
		hgic_smac/umac/app/hostapd/config_file.c \
		hgic_smac/umac/app/hostapd/ctrl_iface.c \
		hgic_smac/umac/app/src/ap/ap_config.c \
		hgic_smac/umac/app/src/ap/ap_drv_ops.c \
		hgic_smac/umac/app/src/ap/ap_list.c \
		hgic_smac/umac/app/src/ap/ap_mlme.c \
		hgic_smac/umac/app/src/ap/authsrv.c \
		hgic_smac/umac/app/src/ap/beacon.c \
		hgic_smac/umac/app/src/ap/bss_load.c \
		hgic_smac/umac/app/src/ap/ctrl_iface_ap.c \
		hgic_smac/umac/app/src/ap/dfs.c \
		hgic_smac/umac/app/src/ap/drv_callbacks.c \
		hgic_smac/umac/app/src/ap/eap_user_db.c \
		hgic_smac/umac/app/src/ap/hostapd.c \
		hgic_smac/umac/app/src/ap/hw_features.c \
		hgic_smac/umac/app/src/ap/ieee802_11.c \
		hgic_smac/umac/app/src/ap/ieee802_11_auth.c \
		hgic_smac/umac/app/src/ap/ieee802_11_ht.c \
		hgic_smac/umac/app/src/ap/ieee802_11_shared.c \
		hgic_smac/umac/app/src/ap/ieee802_11_vht.c \
		hgic_smac/umac/app/src/ap/ieee802_1x.c \
		hgic_smac/umac/app/src/ap/neighbor_db.c \
		hgic_smac/umac/app/src/ap/pmksa_cache_auth.c \
		hgic_smac/umac/app/src/ap/rrm.c \
		hgic_smac/umac/app/src/ap/sta_info.c \
		hgic_smac/umac/app/src/ap/tkip_countermeasures.c \
		hgic_smac/umac/app/src/ap/utils.c \
		hgic_smac/umac/app/src/ap/wmm.c \
		hgic_smac/umac/app/src/ap/wpa_auth.c \
		hgic_smac/umac/app/src/ap/wpa_auth_ft.c \
		hgic_smac/umac/app/src/ap/wpa_auth_glue.c \
		hgic_smac/umac/app/src/ap/wpa_auth_ie.c \
		hgic_smac/umac/app/src/common/hw_features_common.c \
		hgic_smac/umac/app/src/common/ieee802_11_common.c \
		hgic_smac/umac/app/src/common/wpa_common.c \
		hgic_smac/umac/app/src/crypto/aes-internal.c \
		hgic_smac/umac/app/src/crypto/aes-internal-dec.c \
		hgic_smac/umac/app/src/crypto/aes-internal-enc.c \
		hgic_smac/umac/app/src/crypto/aes-unwrap.c \
		hgic_smac/umac/app/src/crypto/aes-wrap.c \
		hgic_smac/umac/app/src/crypto/aes-omac1.c \
		hgic_smac/umac/app/src/crypto/md5.c \
		hgic_smac/umac/app/src/crypto/md5-internal.c \
		hgic_smac/umac/app/src/crypto/sha1.c \
		hgic_smac/umac/app/src/crypto/sha1-internal.c \
		hgic_smac/umac/app/src/crypto/sha1-pbkdf2.c \
		hgic_smac/umac/app/src/crypto/sha1-prf.c \
		hgic_smac/umac/app/src/crypto/sha256.c \
		hgic_smac/umac/app/src/crypto/sha256-internal.c \
		hgic_smac/umac/app/src/crypto/sha256-prf.c \
		hgic_smac/umac/app/src/crypto/rc4.c \
		hgic_smac/umac/app/src/drivers/driver_common.c \
		hgic_smac/umac/app/src/drivers/driver_nl80211.c \
		hgic_smac/umac/app/src/drivers/driver_nl80211_capa.c \
		hgic_smac/umac/app/src/drivers/driver_nl80211_event.c \
		hgic_smac/umac/app/src/drivers/driver_nl80211_scan.c \
		hgic_smac/umac/app/src/drivers/drivers.c \
		hgic_smac/umac/app/src/drivers/rfkill.c \
		hgic_smac/umac/app/src/eapol_auth/eapol_auth_dump.c \
		hgic_smac/umac/app/src/eapol_auth/eapol_auth_sm.c \
		hgic_smac/umac/app/src/eap_common/eap_common.c \
		hgic_smac/umac/app/src/eap_server/eap_server.c \
		hgic_smac/umac/app/src/eap_server/eap_server_methods.c \
		hgic_smac/umac/app/src/l2_packet/l2_packet_hgic.c \
		hgic_smac/umac/app/src/rsn_supp/wpa.c \
		hgic_smac/umac/app/src/rsn_supp/wpa_ie.c \
		hgic_smac/umac/app/src/utils/common.c \
		hgic_smac/umac/app/src/utils/os_hgic.c \
		hgic_smac/umac/app/src/utils/wpabuf.c \
		hgic_smac/umac/app/src/utils/crc32.c \
		hgic_smac/umac/app/src/utils/bitfield.c \
		hgic_smac/umac/app/wpa_supplicant/bss.c \
		hgic_smac/umac/app/wpa_supplicant/bssid_ignore.c \
		hgic_smac/umac/app/wpa_supplicant/ctrl_iface.c \
		hgic_smac/umac/app/wpa_supplicant/ctrl_iface_hgic.c \
		hgic_smac/umac/app/wpa_supplicant/events.c \
		hgic_smac/umac/app/wpa_supplicant/notify_hgic.c \
		hgic_smac/umac/app/wpa_supplicant/scan.c \
		hgic_smac/umac/app/wpa_supplicant/sme.c \
		hgic_smac/umac/app/wpa_supplicant/wpa_supplicant.c \
		hgic_smac/umac/app/wpa_supplicant/wpas.c \
		hgic_smac/umac/app/wpa_supplicant/config.c \
		hgic_smac/umac/app/wpa_supplicant/config_file.c \
		hgic_smac/umac/app/wpa_supplicant/robust_av.c \
		hgic_smac/umac/app/wpa_supplicant/wmm_ac.c \
		hgic_smac/umac/app/wpa_supplicant/rrm.c \
		hgic_smac/umac/app/wpa_supplicant/wpas_glue.c \
		hgic_smac/umac/app/wpa_supplicant/op_classes.c \
		hgic_smac/umac/app/wpa_supplicant/eap_register.c \

		
porting_src = porting/$(PORTING)/msg_queue.c \
        porting/$(PORTING)/mutex.c \
        porting/$(PORTING)/semaphore.c \
        porting/$(PORTING)/timer.c \
        porting/$(PORTING)/workqueue.c \
	    porting/$(PORTING)/wifi_dev.c \
	    porting/$(PORTING)/common.c \
		porting/$(PORTING)/firmware.c \
	    porting/$(PORTING)/hgics_test.c \
	    porting/$(PORTING)/sdio.c \
	
fmac_objs = $(patsubst %.c, %.o, $(fmac_src))
smac_objs = $(patsubst %.c, %.o, $(smac_src))
porting_objs = $(patsubst %.c, %.o, $(porting_src))
#test_objs = hgics_test.o firmware.o 

#build rule
.PHONY: all prepare_fmac fmac prepare_smac smac clean

all: fmac smac

prepare_fmac:
	rm -rf build
	@for i in $(SUBDIRS); \
	do mkdir -p build/fmac/$$i; \
	done	
	if [ -e porting/$(PORTING)/Makefile ]; then cd porting/$(PORTING);make clean;make fmac;cd -; fi
	
prepare_smac:
	@for i in $(SUBDIRS); \
	do mkdir -p build/smac/$$i; \
	echo $$i; \
	done
	if [ -e porting/$(PORTING)/Makefile ]; then cd porting/$(PORTING);make clean;make smac;cd -; fi

fmac: prepare_fmac $(fmac_objs)
	$(AR) -rsv $(TARGET_FMAC) $(fmac_objs)
	$(AR) -rsv $(TARGET_LIB) $(fmac_objs) $(porting_objs)
#	$(AR) -x $(TARGET_FMAC) $(test_objs);$(AR) -d $(TARGET_FMAC) $(test_objs);$(AR) -rsv $(TARGET_TEST) *.o;rm -f *.o
#	$(STRIP) -g $(TARGET_FMAC)
#	cp *.a $(INSTALL_DIR)
	cp $(TARGET_LIB) $(INSTALL_DIR)

smac: prepare_smac $(smac_objs)	
	$(AR) -rsv $(TARGET_SMAC) $(smac_objs)
	$(AR) -rsv $(TARGET_LIB) $(smac_objs) $(porting_objs)
	cp $(TARGET_LIB) $(INSTALL_DIR)

build/fmac/%.o:%.c
	$(CC) -c -g $(CFLAGS_FMAC)  -o $@ $<

%.o:%.c
	$(CC) -c -g $(CFLAGS_SMAC)  -o $@ $<

clean: 
	rm -rf build
	rm -rf $(TARGET_FMAC) $(TARGET_SMAC) $(TARGET_TEST) $(TARGET_PORTING) $(TARGET_LIB)
	rm -rf $(smac_objs)
	rm -rf $(fmac_objs)
	rm -rf $(test_objs)
	rm -rf $(porting_objs)
	rm -rf *.a
	if [ -e porting/$(PORTING)/Makefile ]; then cd porting/$(PORTING);make clean;cd -;fi
