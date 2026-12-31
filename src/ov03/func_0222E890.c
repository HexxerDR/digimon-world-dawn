#include "types.h"


/* UtilAcWcm_Start (pokebw2 dwcutil atermset.c) */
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
void func_0222ECBC(void);
extern void *data_022524D8;
extern WCMConfig *data_022524B8;
extern void *data_022524EC;
extern void *data_022524FC;
extern s32 data_022524DC;
extern void *data_02252530;

s32 func_ov03_0222E890(void *callback, void *work, u32 size)
{
    u32 irq = func_02006B84();
    u8 *buf = work;

    data_022524D8 = buf;
    data_022524B8 = (WCMConfig *)(((u32)buf + 0x63) & ~3);
    data_022524EC = (void *)(((u32)data_022524B8 + 0x2f) & ~0x1f);
    data_022524FC = (void *)(((u32)data_022524EC + 0x2300 + 0x1f) & ~0x1f);
    data_022524B8->pbdbuffer = (void *)(((u32)data_022524FC + 0xdf) & ~0x1f);
    data_022524B8->nbdbuffer = (s32)(buf + size) - (s32)data_022524B8->pbdbuffer;
    data_022524B8->nbdmode = 0;
    data_022524B8->dmano = 3;
    data_02252530 = callback;
    if (data_022524DC == 0) {
        if (func_020848FC(data_022524EC, 0x2300) != 0) {
            func_02006B98(irq);
            return 0;
        }
        data_022524DC = 1;
    }
    if (data_022524DC == 1) {
        if (func_02084650(data_022524B8, (void *)func_0222ECBC) != 3) {
            func_02006B98(irq);
            return 0;
        }
        data_022524DC = 4;
        func_02006B98(irq);
        return 1;
    }
    func_02006B98(irq);
    return 0;
}
