#! /bin/bash

set -eo pipefail
#####################################################
echo "已支持的平台列表："
echo "  ak_rtt: "
echo "  fh_rtt: "
echo "  tds: "
echo "  ecos: "
echo "  ak_alios: "
echo "  jl_rtos: "
echo "  sxw_rtt: "
echo "  hc_rtos: "
echo "  hxd_rtos: "

PORTING="" #不想执行build.sh时输入参数，就在这里填入默认值

[ $# > 0 ] && PORTING=$1

export PORTING

##########################################################################################
if [ p_$PORTING == "p_ak_rtt" ]; then
	export CROSS_PREFIX=arm-anykav500-eabi-
	export TOPDIR=$(pwd)/..
	export INSTALL_DIR=$TOPDIR/os/driver
	export INCLUDE=-I$TOPDIR/os/kernel/bsp/anyka \
					-I$TOPDIR/os/kernel/include \
					-I$TOPDIR/os/kernel/bsp/anyka/include \
					-I$TOPDIR/os/kernel/components/finsh \
					-I$TOPDIR/os/kernel/components/drivers/include \
					-I$TOPDIR/os/kernel/components/drivers/include/drivers \
					-I$TOPDIR/os/kernel/components/drivers/wlan \
					-I$TOPDIR/os/kernel/components/dfs/include \
					-I$TOPDIR/os/driver/include_inner \
					-I$TOPDIR/os/kernel/components/net/lwip-2.1.0/src \
					-I$TOPDIR/os/kernel/components/net/lwip-2.1.0/src/include \
					-I$TOPDIR/os/kernel/components/net/lwip-2.1.0/src/arch/include

	export CFLAGS="-O2 -mcpu=arm926ej-s -std=c99 -mlittle-endian -fno-short-enums -fno-builtin \
				  -nostdlib -static -nostartfiles  -mlong-calls 
				  -DHAVE_CCONFIG_H -D_POSIX_REALTIME_SIGNALS -DAK_RTOS -DRT_USING_NEWLIB 
				  -ffunction-sections -fdata-sections -DAK_RTT -fno-strict-aliasing"

##########################################################################################
elif [ p_$PORTING == "p_fh_rtt" ]; then
	export CROSS_PREFIX=/opt/fullhan/toolchain/arm-2013.11/bin/arm-none-eabi-
	export INSTALL_DIR=$TOPDIR/bsp/rt-thread/components/wifi/hugeic/build
	export TOPDIR=$(pwd)/../../../../..
	export CFLAGS="-mcpu=arm1176jzf-s -mfpu=vfp -mfloat-abi=soft -mno-unaligned-access 
				  -Wall -Wno-error=sequence-point 
				  -fno-strict-aliasing -Wno-address -O2 -D__RTOS__ -DCONFIG_HGIC_2G 
				  -ffunction-sections -fdata-sections -DFH_RTT -DRT_USING_LIBC"

##########################################################################################
elif [ p_$PORTING == "p_tds" ]; then
	export CROSS_PREFIX=/mips-sde/bin/../bin/sde-
	export INSTALL_DIR=$TOPDIR/ddkt2
	export TOPDIR=$(pwd)/../../../../..
	export CFLAGS="-membedded-data -ffunction-sections -g -EL -mips2 -O1 -msoft-float -fsigned-char 
				  -W -D_DEBUG_VERSION_ -D_H1512_ -D_HQ_TDS_ -D__RTOS__ -DCONFIG_HGIC_2G -DTDS -Dtds -DCONFIG_HGIC_USB"

##########################################################################################
elif [ p_$PORTING == "p_ecos" ]; then
	export CROSS_PREFIX=/usr/gcc_sphe1500/gnutools/bin/mipsel-sunplus-elf-
	export TOPDIR=$(pwd)/../..
	export INSTALL_DIR = $TOPDIR/lib
	export CFLAGS="-mips32r2 -mtune=mips32r2 -EL -msoft-float -Wall -Wpointer-arith 
				  -Wstrict-prototypes -Winline -Wundef  -O2 -ggdb -ffunction-sections -fdata-sections 
				  -fno-exceptions -mmemcpy -Winline -fno-common -D_KERNEL -DNET_APP_SUPPORT -DUSB_SUPPORT 
				  -DUSB_SUPPORT_GENERAL -DSUPPORT_USB_TEST -DSUPPORT_USERDATA_COMPRESS -DMEMORY_512Mb_WIFI_TEMP_REDUCE 
				  -DSUPPORT_ETHERNET -DNET_WIFI_SUPPORT -DNET_SUPPORT -DSUPPORT_INTERNALDEMOD_MEMPOOL 
				  -DCONFIG_MULTI_WIFI_SUPPORT -DNET_WIFI_NEW_READWRITE -DNET_WIFI_TXW801 -DSOFTWARE_STACK_SUNPLUS -DID_MODULE=ID_m_kernel 
				  -D__RTOS__ -DCONFIG_HGIC_2G -DECOS -Decos  -DCONFIG_HGIC_USB"

##########################################################################################
elif [ p_$PORTING == "p_ak_alios" ]; then
	export CROSS_PREFIX=/opt/arm-alios-eabi/bin/arm-none-eabi-
	export TOPDIR=$(pwd)/../../../..
	export INSTALL_DIR=$TOPDIR/os/driver
	export CFLAGS="-D__CHIP_AK39EV33X_SERIES -mlittle-endian -mcpu=arm926ej-s -mfpu=auto -mfloat-abi=soft 
			  -fno-delete-null-pointer-checks -mno-unaligned-access -fno-short-enums -fno-builtin-memcopy 
			  -fno-builtin-memmove -fno-builtin-memset -ggdb -O2 -fsigned-char -ffunction-sections -fdata-sections 
			  -fno-common -std=gnu11 -nostdlib -static -nostartfiles  -mlong-calls  -DCUSTOM_FEATURE_MAC  
			  -DCONFIG_RATE_TXPOWER -DRT_USING_NEWLIB -DHAVE_CCONFIG_H -D_POSIX_REALTIME_SIGNALS -DMACH_AK39EV330 
			  -DKERNEL_ALIOS -DCHIP_SERIES=AK37E -g 
			  -D__RTOS__ -DCONFIG_HGIC_2G -DALIOS -Dalios  -DCONFIG_HGIC_USB"

##########################################################################################
elif [ p_$PORTING == "p_jl_rtos" ]; then
	export CROSS_PREFIX=/opt/jieli/pi32v2/bin/
	export TOPDIR=$(pwd)/../../../
	export INSTALL_DIR=$TOPDIR/include_lib/liba/dv17
	export CFLAGS="-target pi32v2 -mcpu=r3 -integrated-as -flto -Wuninitialized -Wno-invalid-noreturn 
				  -fno-common -integrated-as -Oz -flto -fallow-pointer-null -fprefer-gnu-section 
				  -Wno-shift-negative-value -mllvm -pi32v2-large-program=true -fms-extensions -g 
				  -w -fno-exceptions -fno-rtti -fno-unwind-tables -ffunction-sections -fdata-sections 
				  -fmessage-length=0 -U__STRICT_ANSI__" 

##########################################################################################
elif [ p_$PORTING == "p_sxw_rtt" ]; then
	export CROSS_PREFIX=/opt/sxw/gcc/bin/riscv-nuclei-elf-
	export TOPDIR=$(pwd)
	export INSTALL_DIR=$TOPDIR
	export CFLAGS="-march=rv32imafc -mabi=ilp32f -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -O0 -ffunction-sections -fdata-sections -fno-common  -g -D__IDE_RV_CORE=n600f -DVECTOR_TABLE_REMAPPED -D__RTOS__ -DCONFIG_HGIC_2G -DSXW_RTT -Dsxw_rtt  -DCONFIG_HGIC_SDIO -DSDIO_DRIVER_EXT -DCONFIG_SDIO_REINIT"
				  
##########################################################################################
elif [ p_$PORTING == "p_hc_rtos" ]; then
	export CROSS_PREFIX=/opt/mips32-mti-elf/2019.09-03-2/bin/mips-mti-elf-
	export TOPDIR=$(pwd)
	export INSTALL_DIR=$TOPDIR/../components/prebuilts/sysroot/usr/lib
	export CFLAGS="-EL -mips2 -O0 -msoft-float -fsigned-char -W -ffunction-sections -Wformat=2 -D_FORTIFY_SOURCE=0 -fdata-sections -G0 -Wstrict-prototypes -fno-builtin-printf -Wstack-protector -MD -MP -D__DEBUG__ -D__HCRTOS__ -Wstrict-prototypes -fno-builtin-printf -Wstack-protector -MD -MP -D__DEBUG__ -D__HCRTOS__  -DNETWORK_SUPPORT -DWIFI_SUPPORT -DWIFI_RTL8188FU_SUPPORT -DWIFI_SUPPORT -DSOC_HC15XX -DMIRACAST_SUPPORT -DAIRCAST_SUPPORT -DNETWORK_SUPPORT -DWIFI_SUPPORT -DWIFI_SUPPORT -D__RTOS__ -DCONFIG_HGIC_2G -DHC_RTT -Dhc_rtt  -DCONFIG_HGIC_USB -DCONFIG_USB_ZERO_PACKET -DCONFIG_HGIC_RX_NOCPY"

##########################################################################################
elif [ p_$PORTING == "p_hxd_rtos" ]; then
	export CROSS_PREFIX=/cygdrive/E/Project/huixinda/BuildLib/buildEve/toolchain/bin/nds32le-elf-
	export TOPDIR=$(pwd)
	export INSTALL_DIR=$TOPDIR/..
	export CFLAGS="-mcmodel=large -O3 -g3 -Wall -c -fmessage-length=0 -ffunction-sections -fdata-sections  -D__RTOS__ -DCONFIG_HGIC_2G -DHXD_RTT -Dhxd_rtt  -DCONFIG_HGIC_SDIO "

##########################################################################################
else
    echo "**** porting [$PORTING] is not support ****"
    exit
fi


#########################################################################
#########################################################################
# 生成的Obj文件全部放在此目录
[ ! -d objs ] && mkdir objs
export OBJ_DIR=$(pwd)/objs

#在各个Makefile中引用上面export的变量
[ -f Makefile.hgics ] && make -f Makefile.hgics
#[ -f Makefile.mac80211 ] && make -f Makefile.mac80211
[ -f Makefile.app_apsta ] && make -f Makefile.app_apsta
[ -f Makefile.app_p2p ] && make -f Makefile.app_p2p
[ -f Makefile.app_wpa3 ] && make -f Makefile.app_wpa3
#[ -f Makefile.porting ] && make -f Makefile.porting
#可以继续拆分Makefile

#生成库文件
#libhgics.a
#libhgics-mac80211.a
#libhgics.a
if [ -f hgics.list ]; then
	objlist=$(cat hgics.list)
	${CROSS_PREFIX}ar -rsv libhgics.a $objlist
fi

#libhgics-mac80211.a
#if [ -f mac80211.list ]; then
#	objlist=$(cat mac80211.list)
#	${CROSS_PREFIX}ar -rsv libhgics-mac80211.a $objlist
#fi

[ -f app_apsta.list ] && objlist1=$(cat app_apsta.list)
[ -f app_p2p.list ] && objlist2=$(cat app_p2p.list)
[ -f app_wpa3.list ] && objlist3=$(cat app_wpa3.list)
objlist="$objlist1 $objlist2 $objlist3"
echo "${CROSS_PREFIX}ar -rsv libhgics-app.a $objlist"
${CROSS_PREFIX}ar -rsv libhgics-app.a $objlist

#libhgics-porting.a
if [ -f porting.list ]; then
	objlist=$(cat porting.list)
	#if [ -e porting/$(PORTING)/Makefile ]; then cd porting/$(PORTING);make clean;make fmac;cd -; fi
	${CROSS_PREFIX}ar -rsv libhgics-porting.a $objlist
fi

echo "${INSTALL_DIR}"
cp *.a ${INSTALL_DIR}

