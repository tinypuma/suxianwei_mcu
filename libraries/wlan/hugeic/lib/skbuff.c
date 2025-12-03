#include <linux/types.h>
#include <linux/string.h>
#include <linux/skbuff.h>

////////////////////////////////////////////////////////////////////////////////////////////////
static void free_heapskb(void *priv, struct sk_buff *skb)
{
    if (skb) {
        if(skb->clone) {            
            kfree_skb(skb->clone);                        
        }
        if (skb->head) {
            FREE(skb->head);
        }
        FREE(skb);
    }
}

#ifdef SKB_TRACE
static struct sk_buff *alloc_heapskb(unsigned int size, char *func, unsigned int line)
#else
static struct sk_buff *alloc_heapskb(unsigned int size)
#endif
{
    u8 *data;
    int skb_size = ALIGN(sizeof(struct sk_buff), 32);
    int alloc_size = ALIGN(size + 8, 32);
    struct sk_buff *skb = (struct sk_buff *)MALLOC(skb_size);
    if (!skb) {
        return NULL;
    }
    memset(skb, 0, skb_size);
    data = MALLOC(alloc_size + 32 + 32);
    if (!data) {
        FREE(skb);
        return NULL;
    }
    skb->head = data;
    skb->data = data;
    skb->tail = skb->data;
    skb->end  = skb->data + alloc_size + 32 + 32;
    skb_reset_tail_pointer(skb);
    skb_reset_network_header(skb);
    skb_reset_transport_header(skb);
    skb->free = free_heapskb;
#ifdef SKB_TRACE
    skb->alloc_func = func;
    skb->alloc_len  = size;
    skb->line       = line;
    skb->copyed     = 0;
    skb->copy_from  = NULL;
#endif
    atomic_set(&skb->users, 1);    
    return skb;
}

void _kfree_skb(struct sk_buff *skb)
{
    if (skb) {
        if (likely(!atomic_dec_and_test(&skb->users))) { 
            return;
        }
#ifdef SKB_POOL_ENABLE
        skb->queue_mapping = 0;
        skb->pkt_type = 0;
        skb->data_len = 0;
        skb->priority = 0;
        skb_reset_tail_pointer(skb);
        skb_reset_network_header(skb);
        skb_reset_transport_header(skb);
        memset(skb->cb, 0, sizeof(skb->cb));
#endif
#ifdef SKB_TRACE
        skb->alloc_func = NULL;
        skb->alloc_len  = 0;
        skb->line       = 0;
        skb->copyed     = 0;
        skb->copy_from  = NULL;
#endif
        skb->free(skb->free_priv, skb);
    }    
}

struct sk_buff *_alloc_tx_skb(uint32 size, char *func, unsigned int line)
{
#ifdef SKB_POOL_ENABLE
    return skb_txpool_alloc(size);
#else
    return alloc_heapskb(size, func, line);
#endif
}

struct sk_buff *_alloc_skb(unsigned int size, char *func, unsigned int line)
{
#ifdef SKB_POOL_ENABLE
    return skb_rxpool_alloc(size);
#else
    return alloc_heapskb(size, func, line);
#endif
}

int _skb_free_count(void)
{
#ifdef SKB_POOL_ENABLE
    return skbpool_free_count();
#else
    return 128;
#endif
}

void kfree_skb_list(struct sk_buff *segs)
{
    while (segs) {
        struct sk_buff *next = segs->next;

        kfree_skb(segs);
        segs = next;
    }
}

