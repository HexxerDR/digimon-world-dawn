#include "types.h"
#include "arm9_d.h"

typedef struct {
    s32 w0;
    u8 pad4[0x6e];
    u16 h72;
    u8 pad74[2];
    s16 h76;
    u8 pad78[0x28];
    u16 ha0[8];
    u8 padb0[0x11c - 0xb0];
    u32 w11c;
    u8 pad120[0x164 - 0x120];
} P020CE5BC;

typedef struct {
    u8 pad0[0x50];
    s32 w50[8];
} E020CE5BC;

typedef struct {
    u8 pad0[0x1a];
    u8 b1a;
} X020CE5BC;

extern P020CE5BC g_arm9_02135A50[0x28];
extern u8 g_arm9_021393DC[];
extern void sub_020075bc(void *, void *, s32);
extern s32 sub_020cd124(void);
extern E020CE5BC *sub_020cd158(s32);
extern s32 sub_020cd5f4(E020CE5BC *);
extern void sub_020ce180(E020CE5BC *, void *, void *, s32 *);
extern void sub_020ce3c0(E020CE5BC *, void *, s32 *);
extern X020CE5BC *sub_02032ae4(s32);
extern void sub_020cf284(s32, X020CE5BC *, s32);
extern u32 sub_02030c20(P020CE5BC *);
extern s32 sub_02055bd0(P020CE5BC *, u32 *);
extern void sub_02055c90(s16, s16);
extern void sub_0202e5f0(s32, s32);
extern void sub_020cef34(s32, P020CE5BC *, s32, s32, s32, s32);
extern void sub_02033d10(void);

void func_arm9_020CE5BC(void *src)
{
    s32 a2[8];
    s32 a1[8];
    u32 tmp[8];
    s32 n;
    s32 i;
    s32 j;
    E020CE5BC *e;
    s32 k;
    X020CE5BC *x;
    s32 cnt;
    P020CE5BC *p;
    s32 lv;
    s32 old;

    if (src != 0) {
        sub_020075bc(g_arm9_02135A50, src, sizeof(g_arm9_02135A50));
    }
    n = sub_020cd124();
    for (i = 0; i < n; i++) {
        e = sub_020cd158(i);
        cnt = sub_020cd5f4(e);
        sub_020ce180(e, g_arm9_02135A50, g_arm9_021393DC, a1);
        sub_020ce3c0(e, g_arm9_021393DC, a2);
        for (k = 0; k < cnt; k++) {
            if (e->w50[k] == 0) {
                break;
            }
            x = sub_02032ae4(e->w50[k]);
            if (x != 0 && x->b1a < 8) {
                for (j = 0; j < 8; j++) {
                    sub_020cf284(j, x, a2[j] * a1[x->b1a] / 100);
                }
            }
        }
    }
    p = g_arm9_02135A50;
    for (i = 0; i < 0x28; i++, p++) {
        if (p->w0 != 0 && (sub_02030c20(p) & 4) == 0) {
            old = p->h76;
            for (j = 0; j < 8; j++) {
                tmp[j] = p->ha0[j];
            }
            lv = sub_02055bd0(p, tmp);
            p->h76 += lv;
            if (lv > 0) {
                sub_02055c90(old, p->h76);
            }
            if (p->w11c & 0xc00) {
                sub_0202e5f0(p->w0, 0xc000);
            } else {
                p->w11c += 0x4000;
                if ((p->w11c & 0xc000) == 0xc000) {
                    sub_020cef34(5, p, 2, -1, 0, 0);
                    sub_0202e5f0(p->w0, 0xc000);
                }
            }
            sub_0202e5f0(p->w0, 0xc00);
            p->h72 = 0;
            for (j = 0; j < 8; j++) {
                p->ha0[j] = 0;
            }
        }
    }
    sub_02033d10();
}

