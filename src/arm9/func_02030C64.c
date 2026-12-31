#include "types.h"

extern void sub_02007528(void *, u8, s32);
extern s32 sub_0202e9d0(void);
extern void sub_02030d44(s32, void *);
extern s32 sub_02055848(s32, s32);
extern void sub_020330b8(s32);
extern void func_arm9_020341A4(s32);
extern void sub_02033d74(void);

typedef struct {
    s32 id;
    u8 pad0[0x56 - 4];
    u16 a, b, c;
    u8 pad1[0x76 - 0x5c];
    s16 d;
    u8 pad2[0x9c - 0x78];
    s32 e;
    u8 pad3[0x12c - 0xa0];
    u8 sub[0x164 - 0x12c];
} Ent;

extern Ent g_arm9_02135A50[];

s32 func_arm9_02030C64(s32 a)
{
    s32 i;
    Ent *o;
    Ent *tbl = g_arm9_02135A50;

    for (i = 0; i < 0x28; i++) {
        if (tbl[i].id == 0) {
            o = &tbl[i];
            sub_02007528(o, 0, 0x164);
            tbl[i].id = sub_0202e9d0();
            sub_02030d44(a, o);
            tbl[i].a = 0xffff;
            tbl[i].b = 0xffff;
            tbl[i].c = 0xffff;
            tbl[i].e = sub_02055848(tbl[i].id, tbl[i].d);
            sub_020330b8(a);
            func_arm9_020341A4((s32)o->sub);
            sub_02033d74();
            return i;
        }
    }
    return -1;
}


