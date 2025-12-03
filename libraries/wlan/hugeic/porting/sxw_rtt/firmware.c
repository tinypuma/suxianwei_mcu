#include "../../hgic.h"
#include "os_porting.h"
#include "string.h"
#include "firmware.h"

int request_firmware(struct firmware **fw, const char *name, void *dev)
{
    struct firmware *firmware = NULL;
    int ret  = 0;

    firmware = MALLOC(sizeof(struct firmware));
    if (firmware == NULL) {
        rt_kprintf("%s:Malloc firmware failed!\n",__FUNCTION__);
        ret = -12;
        goto __failed;
    }
    memset(firmware, 0, sizeof(struct firmware));

    firmware->data = get_firmware_addr();
    firmware->size = get_firmware_size();
    rt_kprintf("Request firmware success,size:%d\n",firmware->size);
    *fw = firmware;
    return 0;

__failed:
    release_firmware(firmware);
    return ret;
}

void release_firmware(struct firmware *fw)
{
    rt_kprintf("Release firmware:0x%08X\n", fw);
    if(fw == NULL) {
        return;
    }
    FREE(fw);
}



