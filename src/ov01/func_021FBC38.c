#include "types.h"
#include "ov01_w.h"

extern u8 DAT_0220A788[];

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

void sub_0204a3d0(void *buf);
void sub_0201a154(void *obj, s32 c, s32 n);
void sub_02002860(u32 a, s32 b, s32 c, s32 d, s32 e);

void func_ov01_021FBC38(u32 param_1)
{
    u8 *puVar1;
    Ov01WBuf38 buf;
    u8 *p2;

    if (param_1 >= 0x10) {
        return;
    }
    puVar1 = DAT_0220A788 + param_1 * 0xf0;
    if ((*(u32 *)(puVar1 + 8) & 1) != 0) {
        buf.h6 = *(s16 *)(puVar1 + 0);
        buf.h8 = *(s16 *)(puVar1 + 2);
        buf.b0 = 0;
        buf.h2 = 0;
        buf.h4 = 0;
        buf.ha = 0;
        buf.hc = 0;
        p2 = (u8 *)*(u32 *)(puVar1 + 0xe4);
        buf.he = *(u16 *)(p2 + 0xa);
        buf.h10 = *(u16 *)(p2 + 0xc);
        buf.w14 = 0;
        buf.h18 = 0x20;
        buf.h1a = 0x20;
        sub_0204a3d0(&buf);
        sub_0201a154(puVar1, 0, 0xf0);
    }
    sub_02002860(0x4001050, 1, 0x3e, 0x10, 0);
}
