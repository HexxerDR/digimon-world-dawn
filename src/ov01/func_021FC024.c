#include "types.h"
#include "ov01_w.h"

extern u8 DAT_0220A788[];
extern u32 DAT_02200040[];

typedef struct {
    u8 b0;
    u8 p1;
    u16 h2;
    u16 h4;
    s16 h6;
    s16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    u16 h10;
    u32 w14;
    u16 h18;
    u16 h1a;
} Ov01WBuf38;

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    u16 h14;
    u16 h16;
} Ov01WBuf24;

void sub_021fbc38(s32);
void *sub_021fbdb4(u8 *);
void sub_021fbd20(u32);
void sub_02002860(u32 a, s32 b, s32 c, s32 d, s32 e);
void sub_0204a3d0(void *buf);
void sub_02049f5c(void *buf);

void func_ov01_021FC024(void)
{
    s32 iVar5;
    u8 *r2;
    u8 *iVar3;
    u8 *puVar6;
    u8 *q;
    u8 *e;
    Ov01WBuf24 b24;
    Ov01WBuf38 buf;

    iVar5 = 0;
    __clear(&b24, sizeof(b24));
    puVar6 = DAT_0220A788;
    do {
        if ((*(u32 *)(puVar6 + 8) & 1) != 0) {
            if ((*(u32 *)(puVar6 + 8) & 0x10000000) != 0) {
                sub_021fbc38(*(u32 *)(puVar6 + 0x10));
            } else {
                iVar3 = ((u8 *(*)(void))DAT_02200040[*(u16 *)(puVar6 + 0x1e)])();
                *(s16 *)(puVar6 + 0x18) = *(s16 *)(puVar6 + 0x18) + 1;
                r2 = sub_021fbdb4(puVar6);
                if (r2 == 0) {
                    *(s16 *)(puVar6 + 0x1c) = *(s16 *)(puVar6 + 0x1c) + 1;
                    *(s16 *)(puVar6 + 0x18) = 0;
                    r2 = sub_021fbdb4(puVar6);
                    if (*(s16 *)(puVar6 + 0x1a) != 0xFFFF && *(s16 *)(puVar6 + 0x1a) == *(s16 *)(puVar6 + 0x1c)) {
                        sub_021fbd20(*(u32 *)(puVar6 + 0x10));
                        goto next;
                    }
                }
                *(u16 *)(puVar6 + 0x14) = *(u16 *)(r2 + 2);
                if (*(s16 *)(puVar6 + 0x14) != *(s16 *)(puVar6 + 0x16)) {
                    sub_02002860(0x4001050, 1, 0x3e, *(u16 *)(r2 + 4), *(u16 *)(r2 + 6));
                    q = *(u8 **)(puVar6 + 0xe4);
                    switch (*(u16 *)(q + 2)) {
                    case 0:
                        buf.h2 = *(s16 *)(puVar6 + 0x20);
                        buf.h4 = *(u16 *)(puVar6 + 0x22);
                        buf.b0 = 0;
                        buf.h6 = *(s16 *)(puVar6 + 0);
                        buf.h8 = *(s16 *)(puVar6 + 2);
                        buf.ha = 0;
                        buf.hc = 0;
                        buf.he = *(u16 *)(q + 0xa);
                        buf.h10 = *(u16 *)(q + 0xc);
                        buf.w14 = *(u32 *)(puVar6 + *(s16 *)(puVar6 + 0x14) * 4 + 0x64) + 0xc;
                        buf.h18 = 0x20;
                        buf.h1a = 0x20;
                        sub_0204a3d0(&buf);
                        break;
                    case 1:
                        e = *(u8 **)(puVar6 + *(s16 *)(puVar6 + 0x14) * 4 + 0x24);
                        b24.w4 = *(u32 *)(e + 0x14);
                        b24.w8 = (u32)(iVar3 + *(s16 *)(puVar6 + 0x20) * 32);
                        b24.h14 = *(u32 *)(e + 0x10);
                        sub_02049f5c(&b24);
                        break;
                    }
                }
                *(s16 *)(puVar6 + 0x16) = *(s16 *)(puVar6 + 0x14);
            }
        }
    next:
        iVar5 = iVar5 + 1;
        puVar6 = puVar6 + 0xf0;
    } while (iVar5 < 16);
}
