#include "types.h"

/* Creates the task and its work block: one 0xA84-byte graphics block, nine cleared 14-byte objects, all
   handles set to "none", then loads the screen graphics. */

typedef struct {
    u8 pad0[0x308];
    s32 id308;
    s32 id30C;
    s32 id310;
    u8 pad314[0xA6C - 0x314];
    s32 unkA6C[6];
} Gfx02293848;

typedef struct {
    u8 b[14];
} Small02293848;

typedef struct {
    u8 pad0[0x10];
    u8 *unk10;
    u8 pad14[8];
    u16 state;
    u8 pad1E[2];
    u8 *save;
    Gfx02293848 *gfx;
    Small02293848 *small[9];
    s32 unk4C[6];
    u8 pad64[8];
    s32 unk6C[4];
    u8 pad7C[2];
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 unk83;
    u8 unk84;
    u8 unk85;
    u8 unk86;
    u8 pad87[0xD];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
} Work02293848;

typedef struct {
    s32 id;
    Work02293848 *work;
} Task022A4828;

extern Task022A4828 g_022A4828;
extern void *g_0218EA0C;
extern u32 g_0218EA10;
extern u8 g_021357C8[];
extern u8 g_0229409C[];

void sub_0229420C(void);
void sub_02054FA4(void);
void sub_0202A610(s32);
void sub_0202EB88(s32);
Work02293848 *sub_02082320(void (*)(void), s32);
s32 sub_020824B8(Work02293848 *);
void *sub_020C6D68(void *heap, u32 size, s32 align);
void sub_020807B4(void);
s32 sub_0202A5F4(void);
u32 sub_020807F4(void);
void sub_0201A154(void *, s32, u32);
void sub_021FC63C(s32, s32);
void sub_02295CBC(Work02293848 *);
void sub_022960A8(Work02293848 *);
void sub_0229644C(void);
void sub_0204E82C(u8, u8);
void sub_0204E848(u8, u8);
void sub_020686C8(s32, s32);
void sub_0206871C(s32, s32);
u8 sub_020687D0(s32, s32, s32, s32);
s32 sub_0207AAA8(s32, s16, s16, s32, u16);
s32 sub_0207A944(s32, s16, s16, s32, u16);
void sub_0207C034(s32, s32, s32);
void sub_022292B0(void);
void sub_02229298(void);

static inline void *Alloc(u32 size)
{
    void *p = sub_020C6D68(g_0218EA0C, size, 4);

    if (p) {
        sub_020807B4();
    }
    if (sub_0202A5F4()) {
        u32 used = sub_020807F4();

        g_0218EA10 = (used > g_0218EA10) ? used : g_0218EA10;
    }
    return p;
}
void func_ov07_02293848(void)
{
    Work02293848 *work;
    Gfx02293848 *gfx;
    Small02293848 *p;
    s32 i;

    sub_02054FA4();
    sub_0202A610(0);
    sub_0202A610(2);
    sub_0202EB88(9);
    work = sub_02082320(sub_0229420C, 0x11d);
    g_022A4828.id = sub_020824B8(work);
    g_022A4828.work = work;
    work->unk10 = g_0229409C;
    work->save = g_021357C8;

    gfx = Alloc(sizeof(Gfx02293848));
    work->gfx = gfx;
    sub_0201A154(gfx, 0, sizeof(Gfx02293848));
    for (i = 0; i < 6; i++) {
        work->gfx->unkA6C[i] = -1;
    }

    p = Alloc(sizeof(Small02293848));
    work->small[0] = p;
    __builtin__clear(p, sizeof(Small02293848));
    p = Alloc(sizeof(Small02293848));
    work->small[1] = p;
    __builtin__clear(p, sizeof(Small02293848));
    p = Alloc(sizeof(Small02293848));
    work->small[2] = p;
    __builtin__clear(p, sizeof(Small02293848));
    p = Alloc(sizeof(Small02293848));
    work->small[3] = p;
    __builtin__clear(p, sizeof(Small02293848));
    p = Alloc(sizeof(Small02293848));
    work->small[4] = p;
    __builtin__clear(p, sizeof(Small02293848));
    p = Alloc(sizeof(Small02293848));
    work->small[5] = p;
    __builtin__clear(p, sizeof(Small02293848));
    p = Alloc(sizeof(Small02293848));
    work->small[6] = p;
    __builtin__clear(p, sizeof(Small02293848));
    p = Alloc(sizeof(Small02293848));
    work->small[7] = p;
    __builtin__clear(p, sizeof(Small02293848));
    p = Alloc(sizeof(Small02293848));
    work->small[8] = p;
    __builtin__clear(p, sizeof(Small02293848));

    sub_021FC63C(0x100, -1);
    sub_021FC63C(-1, 0x100);
    work->state = 0;
    /* rs2 draft b: the handles one by one (no copy of the -1 may become ready with it, else it is issued before the
       zero store of state); the two zero bytes 0x85/0x86 chained instead */
    work->unk4C[0] = -1;
    work->unk4C[1] = -1;
    work->unk4C[2] = -1;
    work->unk4C[3] = -1;
    work->unk4C[4] = -1;
    work->unk4C[5] = -1;
    work->unk6C[0] = -1;
    work->unk6C[1] = -1;
    work->unk6C[2] = -1;
    work->unk6C[3] = -1;
    work->unk7E = 0xff;
    work->unk7F = 0xff;
    work->unk80 = 0xff;
    work->unk81 = 0xff;
    work->unk82 = 0xff;
    work->unk83 = 0xff;
    work->unk84 = 0xff;
    work->unk86 = work->unk85 = 0;
    work->unk94 = -1;
    work->unk98 = -1;
    work->unk9C = -1;
    sub_02295CBC(work);
    sub_022960A8(work);
    sub_0204E82C(2, 1);
    sub_0204E848(2, 1);
    sub_0229644C();
    sub_020686C8(1, 2);
    sub_0206871C(0, 2);
    work->unk7E = sub_020687D0(0xa, 1, 0, 0);
    work->gfx->id30C = sub_0207AAA8(0x1e5, 0, 0, 0xf, 0);
    work->gfx->id308 = sub_0207A944(0x16d, 0x10, 0xa8, 0xf, 0);
    sub_0207C034(work->gfx->id308, 1, -1);
    work->gfx->id310 = sub_0207A944(0x17d, 0xa4, 0xb0, 0xe, 0);
    sub_022292B0();
    sub_02229298();
}