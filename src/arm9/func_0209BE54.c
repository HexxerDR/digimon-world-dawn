#include "types.h"

/* DWC dwc_connectinet.c (libref ntrtwl): DWC_ConnectInetAsync */
typedef struct {
    volatile s32 ac_state;
    u16 state;
    u16 online;
    u16 dmaNo;
    u16 powerMode;
} DWCInetControl;

typedef struct {
    void *alloc;
    void *free;
    u8 dmaNo;
    u8 powerMode;
    u8 option[2];
} DWCACConfig;

extern DWCInetControl *g_arm9_021F50BC;

void func_02007528(void *p, u8 v, s32 n);
s32 func_0209BAF8(s32 a, s32 b);
void func_0209BAB8(s32 a, s32 b, s32 c);
s32 func_02093FE8(void *cfg, s32 mode);
void func_0209B864(s32 a, u32 b);

void func_arm9_0209BE54(void)
{
    DWCACConfig inp;

    if (g_arm9_021F50BC != NULL) {
        if (g_arm9_021F50BC->state != 1) {
            return;
        }
        func_02007528(&inp, 0, sizeof(inp));
        inp.dmaNo = (u8)g_arm9_021F50BC->dmaNo;
        inp.powerMode = (u8)g_arm9_021F50BC->powerMode;
        inp.alloc = (void *)func_0209BAF8;
        inp.free = (void *)func_0209BAB8;
        g_arm9_021F50BC->state = 2;
        if (func_02093FE8(&inp, 2) == 0) {
            func_0209B864(9, -6);
        }
    } else {
        func_0209B864(9, -4);
    }
}
