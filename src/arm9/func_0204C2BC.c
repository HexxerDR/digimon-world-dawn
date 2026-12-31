#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 kind;
    s8 b1;
    s8 b2;
    u8 pad3;
    s32 w4;
    s16 h8;
    u8 padA[8];
    s16 h12;
    s16 h14;
    u8 pad16[2];
} Ent0204C2BC;

extern s32 sub_0204c584(s32, Ent0204C2BC *);
extern void sub_0204cc5c(s16, s32);
extern void sub_0204d760(s32, Ent0204C2BC *);
extern void sub_0204d2a0(s32, Ent0204C2BC *);
extern void sub_0204d36c(s32, Ent0204C2BC *);

void func_arm9_0204C2BC(s32 a, Ent0204C2BC *p)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        if (p->kind != 0) {
        p->b2--;
        if (p->b2 < 0) {
        p->b2 = p->b1;
        switch (p->kind) {
        case 1:
            if (sub_0204c584(a, p) == 0) {
                p->kind = 0;
            } else {
                sub_0204cc5c(p->h8, a);
            }
            break;
        case 12:
            if (sub_0204c584(a, p) != 0) {
                sub_0204cc5c(p->h8, a);
            } else {
                sub_0204d760(a, p);
                p->w4--;
                if (p->w4 < 1) {
                    p->kind = 0;
                }
            }
            break;
        case 13:
            if (sub_0204c584(a, p) != 0) {
                sub_0204cc5c(p->h8, a);
            } else {
                sub_0204d760(a, p);
            }
            break;
        case 2:
            sub_0204d2a0(a, p);
            p->w4--;
            if (p->w4 < 1) {
                p->kind = 0;
            }
            break;
        case 4:
            sub_0204d36c(a, p);
            p->w4--;
            if (p->w4 < 1) {
                p->kind = 0;
            }
            break;
        case 3:
            sub_0204d2a0(a, p);
            break;
        case 5:
            sub_0204d36c(a, p);
            break;
        case 8:
            sub_0204d2a0(a, p);
            p->h12++;
            if (p->h12 >= p->h14) {
                p->kind = 10;
                p->h12 = 0;
                p->w4--;
                if (p->w4 < 1) {
                    p->kind = 0;
                }
            }
            break;
        case 10:
            sub_0204d36c(a, p);
            p->h12++;
            if (p->h12 >= p->h14) {
                p->kind = 8;
                p->h12 = 0;
                p->w4--;
                if (p->w4 < 1) {
                    p->kind = 0;
                }
            }
            break;
        case 9:
            sub_0204d2a0(a, p);
            p->h12++;
            if (p->h12 >= p->h14) {
                p->kind = 11;
                p->h12 = 0;
            }
            break;
        case 11:
            sub_0204d36c(a, p);
            p->h12++;
            if (p->h12 >= p->h14) {
                p->kind = 9;
                p->h12 = 0;
            }
            break;
        }
        }
        }
        p++;
    }
}
