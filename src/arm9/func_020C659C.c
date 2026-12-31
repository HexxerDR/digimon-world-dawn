#include "types.h"

typedef struct {
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 rest : 28;
} Hc1Flags;

typedef struct {
    u8 pad0[0xe8];
    u8 sub[0x28];
    Hc1Flags flags;
    s32 f114;
    s32 f118;
    u8 pad1[0x38];
    s32 f154;
    s32 f158;
    u8 pad2[0x14];
} Hc1Ent;

extern Hc1Ent data_021F764C[];
extern s16 g_arm9_020EE560[];

void sub_020c64bc(void *);
void sub_020c3818(void *);
void sub_020c68ec(void *);
s32 sub_020c6904(void *);
void sub_020c3774(void *, s32);
s32 sub_020c68d4(void *);

void func_arm9_020C659C(void)
{
    s32 v;
    s32 i;
    s32 t;
    Hc1Ent *p;

    p = data_021F764C;
    for (i = 0; i < 4; i++) {
        if (p->flags.b0) {
            if (p->f114 == 0) {
                sub_020c64bc(p);
            } else {
                if (p->flags.b2 && p->f118 != 0) {
                    sub_020c3818(p);
                    p->flags.b1 = 1;
                    p->flags.b2 = 0;
                }
                if (p->flags.b1) {
                    sub_020c68ec(p->sub);
                    t = g_arm9_020EE560[p->f154];
                    v = g_arm9_020EE560[sub_020c6904(p->sub) >> 8];
                    v = v + t;
                    if (v != p->f158) {
                        sub_020c3774(p, v);
                        p->f158 = v;
                    }
                    if (p->flags.b3) {
                        if (sub_020c68d4(p->sub) != 0) {
                            sub_020c64bc(p);
                        }
                    }
                }
            }
        }
        p++;
    }
}

