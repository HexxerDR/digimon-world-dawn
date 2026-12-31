#include "types.h"


/* APC_Init/UtilAcWcm_Start (pokebw2 dwcutil apc.c APC_Init shape, atermset.c offsets) */
typedef struct WCMConfig {
    s32 dmano;
    void *pbdbuffer;
    s32 nbdbuffer;
    s32 nbdmode;
} WCMConfig;

u32 func_02006B84(void);
void func_02006B98(u32 a);
s32 func_020848FC(void *work, u32 size);
s32 func_02084650(WCMConfig *config, void *cb);
void func_0222AF10(void);
extern void *data_02252484;
extern WCMConfig *data_02252468;
extern void *data_02252460;
extern void *data_02252480;
extern s32 data_02252478;
extern void *data_0225247C;

s32 func_ov03_0222AA98(void *callback, void *work, u32 size)
{
    u32 irq = func_02006B84();
    u8 *buf = work;

    data_02252484 = buf;
    data_02252468 = (WCMConfig *)(((u32)buf + 0x53) & ~3);
    data_02252460 = (void *)(((u32)data_02252468 + 0x2f) & ~0x1f);
    data_02252480 = (void *)(((u32)data_02252460 + 0x2300 + 0x1f) & ~0x1f);
    data_02252468->pbdbuffer = (void *)(((u32)data_02252480 + 0xdf) & ~0x1f);
    data_02252468->nbdbuffer = (s32)(buf + size) - (s32)data_02252468->pbdbuffer;
    data_02252468->nbdmode = 0;
    data_02252468->dmano = 3;
    data_0225247C = callback;
    if (data_02252478 == 0) {
        if (func_020848FC(data_02252460, 0x2300) != 0) {
            func_02006B98(irq);
            return 0;
        }
        data_02252478 = 1;
    }
    if (data_02252478 == 1) {
        if (func_02084650(data_02252468, (void *)func_0222AF10) != 3) {
            func_02006B98(irq);
            return 0;
        }
        data_02252478 = 4;
        func_02006B98(irq);
        return 1;
    }
    func_02006B98(irq);
    return 0;
}
