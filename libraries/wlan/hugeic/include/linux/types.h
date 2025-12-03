#ifndef _HGIC_LINUX_TYPES_
#define _HGIC_LINUX_TYPES_

#if defined(__MBED__) || defined(__CSKY__)
#include "typesdef.h"
#else
//#include "porting/types.h"
#endif

#define RET_OK    (0)
#define RET_ERR   (-1)

#ifndef __always_inline
#define __always_inline inline
#endif

#ifndef __IO
#define __IO volatile
#endif

#ifndef __I
#define __I volatile
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif

#define __packed __attribute__((__packed__))

#ifndef __aligned
#define __aligned(n) __attribute__ ((aligned (n)))
#endif

#ifndef RETURN_ADDR
#define RETURN_ADDR() __builtin_return_address(0)
#endif

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned long uint32_t;
typedef unsigned long long uint64_t;

typedef unsigned char uint8;
typedef unsigned short uint16;
//typedef unsigned long uint32;
typedef unsigned long long uint64;

typedef char  int8_t;
typedef short int16_t;
typedef long   int32_t;
typedef long long int64_t;

typedef char int8;
typedef short int16;
//typedef long int32;
typedef long long int64;

typedef void FILE;
typedef unsigned long		    uintptr_t;
typedef unsigned int    uint;
typedef unsigned short	ushort;
typedef unsigned int size_t;
typedef long ssize_t; 
typedef int  time_t;

typedef uint8_t  bool;
typedef int64_t  loff_t;

typedef int32_t    s32;
typedef int16_t  s16;
typedef int8_t   s8;

typedef const int32_t sc32;  /*!< Read Only */
typedef const int16_t sc16;  /*!< Read Only */
typedef const int8_t  sc8;   /*!< Read Only */

typedef __IO int32_t  vs32;
typedef __IO int16_t  vs16;
typedef __IO int8_t   vs8;

typedef __I int32_t   vsc32;  /*!< Read Only */
typedef __I int16_t   vsc16;  /*!< Read Only */
typedef __I int8_t    vsc8;   /*!< Read Only */

typedef uint64_t   u64;
typedef uint32_t   u32;
typedef uint16_t   u16;
typedef uint8_t    u8;

typedef const uint32_t  uc32;  /*!< Read Only */
typedef const uint16_t uc16;  /*!< Read Only */
typedef const uint8_t  uc8;   /*!< Read Only */

typedef __IO uint32_t    vu32;
typedef __IO uint16_t  vu16;
typedef __IO uint8_t   vu8;

typedef __I uint32_t   vuc32;  /*!< Read Only */
typedef __I uint16_t vuc16;  /*!< Read Only */
typedef __I uint8_t  vuc8;   /*!< Read Only */

typedef uint8_t    __le8;
typedef uint8_t    __be8;
typedef uint16_t   __le16;
typedef uint16_t   __be16;
typedef uint32_t   __le32;
typedef uint32_t   __be32;
typedef uint64_t   __le64;
typedef uint64_t   __be64;

typedef uint8_t    __u8;
typedef uint16_t   __u16;
typedef uint32_t   __u32;
typedef uint64_t   __u64;

typedef int8_t  __s8;
typedef int16_t __s16;
typedef int32_t   __s32;
typedef int64_t   __s64;

typedef int64_t    s64;
//typedef uint32_t size_t;
//typedef int32_t   ssize_t;
typedef uint32_t uint32;
typedef int32_t   int32;
typedef int32_t   gfp_t;

typedef int       intptr_t;

typedef uint16_t __sum16;
typedef unsigned long		ulong;
//typedef unsigned long size_t;

#ifndef UINT32_MAX
#define UINT32_MAX (0xffffffff)
#endif

#ifndef U32_MAX
#define U32_MAX (0xffffffff)
#endif

#ifndef S32_MIN
#define S32_MIN (-2147483648)
#endif

#ifndef S32_MAX
#define S32_MAX (2147483648)
#endif

#ifndef U8_MAX
#define U8_MAX (0xff)
#endif

#define ATOMIC_INIT(i) { (i) }
#define READ_ONCE(x) (x)
#define WRITE_ONCE(x, val)	(x) = (val)

#define ALIGN(s,a) (((s)+(a)-1) & ~((a)-1))

#define aes_encrypt     os_aes_encrypt
#define aes_decrypt     os_aes_decrypt
#define fputs           os_fputs
#define strdup          _os_strdup
#define schedule_work   os_schdule_work
#define inet_aton             os_inet_aton
#define find_next_zero_bit os_find_next_zero_bit
#define get_random_bytes    os_get_random_bytes
#define if_nametoindex      os_if_nametoindex
#define ieee802_1d_to_ac    os_ieee802_1d_to_ac
#define buf_shift_right     os_buf_shift_right
#define forced_memzero      os_forced_memzero
#define dup_binstr          os_dup_binstr
#define merge_byte_arrays   os_merge_byte_arrays
#define bin_clear_free      os_bin_clear_free
#define hostapd_get_aid     os_hostapd_get_aid
#define ap_get_sta          os_ap_get_sta
#define wpa_auth_sta_no_wpa os_wpa_auth_sta_no_wpa
#define ieee802_1x_receive  os_ieee802_1x_receive
#define ap_sta_add          os_ap_sta_add
#define wpa_auth_sta_init   os_wpa_auth_sta_init
#define __wpa_send_eapol    __os_wpa_send_eapol
#define wpa_receive         os_wpa_receive
#define wpa_add_kde         os_wpa_add_kde
#define wpa_validate_wpa_ie os_wpa_validate_wpa_ie
#define wpa_write_rsn_ie    os_wpa_write_rsn_ie
#define wpa_cipher_to_suite os_wpa_cipher_to_suite
#define rsn_cipher_put_suites   os_rsn_cipher_put_suites
#define wpa_cipher_put_suites   os_wpa_cipher_put_suites
#define wpa_parse_kde_ies       os_wpa_parse_kde_ies
#define rcons                   os_rcons
#define Te0                     os_Te0
#define Td0                     os_Td0
#define Td4s                    os_Td4s
#define hex2byte                os_hex2byte
#define wpa_supplicant_mark_disassoc    os_wpa_supplicant_mark_disassoc
#define wpa_parse_wpa_ie_wpa    os_wpa_parse_wpa_ie_wpa
#define wpa_compare_rsn_ie      os_wpa_compare_rsn_ie
#define wpa_pmk_to_ptk          os_wpa_pmk_to_ptk
#define wpa_eapol_key_mic       os_wpa_eapol_key_mic
#define SHA1Init                os_SHA1Init
#define SHA1Transform           os_SHA1Transform
#define SHA1Update              os_SHA1Update
#define SHA1Final               os_SHA1Final
#define wpa_eapol_key_send      os_wpa_eapol_key_send
#define wpa_supplicant_send_4_of_4  os_wpa_supplicant_send_4_of_4
#define wpa_supplicant_send_2_of_4  os_wpa_supplicant_send_2_of_4
#define wpa_gen_wpa_ie          os_wpa_gen_wpa_ie
#define wpa_bss_get_vendor_ie   os_wpa_bss_get_vendor_ie
#define wpa_bss_get_ie          os_wpa_bss_get_ie
#define tasklet_init            os_tasklet_init
#define tasklet_schedule        os_tasklet_schedule
#define tasklet_kill            os_tasklet_kill
#define wpa_hexdump_key         os_wpa_hexdump_key
#define wpa_hexdump             os_wpa_hexdump
#define crc32                   os_crc32
#define skb_dequeue             os_skb_dequeue
#define skb_queue_tail          os_skb_queue_tail
#define hex_to_bin              os_hex_to_bin
#define register_netdevice_notifier     os_register_netdevice_notifier
#define _skb_copy               _os_skb_copy
#define __bitmap_full           os___bitmap_full
#define bitmap_clear            os_bitmap_clear
//#define find_next_bit           os_find_next_bit
#define register_netdev         os_register_netdev
#define dev_alloc_name          os_dev_alloc_name
#define netif_receive_skb       os_netif_receive_skb
#define eth_mac_addr            os_eth_mac_addr
#define unregister_netdev       os_unregister_netdev
#define skb_clone               os_skb_clone
#define skb_trim                os_skb_trim
#define skb_copy_bits           os_skb_copy_bits
#define cancel_work_sync        os_cancel_work_sync
#define cancel_delayed_work_sync    os_cancel_delayed_work_sync
#define flush_work              os_flush_work
#define flush_delayed_work      os_flush_delayed_work
#define flush_workqueue         os_flush_workqueue
#define destroy_workqueue       os_destroy_workqueue
#define __nlmsg_put             os___nlmsg_put
#define nla_reserve             os_nla_reserve
#define nla_put                 os_nla_put
#define __bitmap_equal          os___bitmap_equal
#define __bitmap_subset         os___bitmap_subset

#define isblank(c)           (c == ' ' || c == '\t')

#define in_range(c, lo, up)  ((unsigned char)c >= lo && (unsigned char)c <= up)
#define islower(c)           in_range(c, 'a', 'z')

struct timeval
{
    long tv_sec;         /* seconds */
    long tv_usec;        /* and microseconds */
};

static inline unsigned char toupper(unsigned char c)
{
	if (islower(c))
		c -= 'a'-'A';
	return c;
}

#define sockaddr_in porting_sockaddr_in
struct porting_in_addr {
  unsigned int s_addr;
};

struct porting_sockaddr_in {
  unsigned char sin_len;
  unsigned char sin_family;
  unsigned short sin_port;
  struct porting_in_addr sin_addr;
  char sin_zero[8];
};

#define AF_INET         2      /* Internet IP Protocol */

#ifndef INET_ADDRSTRLEN
#define INET_ADDRSTRLEN 16
#endif

#define BITS_PER_LONG      32
#define BITS_PER_LONG_LONG 64

#if defined(HGIC_SMAC) || defined(CONFIG_UMAC)
#include <umac_defs.h>
#endif

#include <linux/defs.h>
#include <linux/errno.h>
#include <linux/gfp.h>
#include <byteorder/little_endian.h>
#include <linux/string.h>
#include <linux/unaligned.h>

#endif

