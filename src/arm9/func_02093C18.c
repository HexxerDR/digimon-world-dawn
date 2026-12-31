#include "types.h"

// DWCi_AC_FreeAll-like (NitroDWC ac): frees every allocated work block, the control block last.
typedef struct AcHold {
    u32 f0;
    void (*free)(s32, void *, s32);
    u8 allocState;
} AcHold;

extern void *sub_02093BB0(s32 a);

void func_arm9_02093C18(void) {
    AcHold *main = sub_02093BB0(1);

    if (main->allocState & 0x10) {
        void *block = sub_02093BB0(0x10);
        main->allocState &= ~0x10;
        main->free(0x10, block, 0xd18);
    }
    if (main->allocState & 8) {
        void *block = sub_02093BB0(8);
        main->allocState &= ~8;
        main->free(8, block, 0xc);
    }
    if (main->allocState & 4) {
        void *block = sub_02093BB0(4);
        main->allocState &= ~4;
        main->free(4, block, 0x58);
    }
    if (main->allocState & 2) {
        void *block = sub_02093BB0(2);
        main->allocState &= ~2;
        main->free(2, block, 0x2300);
    }
    if (main->allocState & 1) {
        main->allocState &= ~1;
        main->free(1, main, 0x18);
    }
}
