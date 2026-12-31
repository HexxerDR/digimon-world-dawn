#include "types.h"
#include "ov02_b.h"

typedef struct State02250EDC {
    u8 unk0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x3C - 0x30];
    s32 unk3C;
    s32 unk40;
    s32 unk44;
} State02250EDC;

typedef struct Pair02250EDC {
    s32 a;
    s32 b;
    s32 unk8;
    s32 unkC;
} Pair02250EDC;

extern State02250EDC data_ov02_0226003C;
extern Pair02250EDC data_ov02_0218A98C[8];
extern Pair02250EDC data_ov02_0218A90C[8];
extern void *data_0218EA0C;
void func_020807CC(void);
void func_020C6D28(void *heap, s32 p);

/* free a block and clear its slot (same macro shape as ov07 0x022896C4; the second test is in the ROM) */
#define FREE_SLOT(slot) do { \
    s32 h = (slot); \
    if (h != 0) { \
        if (h != 0) func_020807CC(); \
        func_020C6D28(data_0218EA0C, h); \
        (slot) = 0; \
    } \
} while (0)

/* 0x02250EDC: free every resource block loaded by 0x0225079C */
void func_ov02_02250EDC(void) {
    s32 i;

    GetCurrentTaskWork();
    FREE_SLOT(data_ov02_0226003C.unk3C);
    FREE_SLOT(data_ov02_0226003C.unk40);
    FREE_SLOT(data_ov02_0226003C.unk44);
    FREE_SLOT(data_ov02_0226003C.unk24);
    FREE_SLOT(data_ov02_0226003C.unk28);
    FREE_SLOT(data_ov02_0226003C.unk2C);
    for (i = 0; i < 8; i++) {
        FREE_SLOT(data_ov02_0218A98C[i].b);
        FREE_SLOT(data_ov02_0218A98C[i].a);
        FREE_SLOT(data_ov02_0218A90C[i].b);
        FREE_SLOT(data_ov02_0218A90C[i].a);
    }
    func_ov02_02250650();
}
