#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad[0x10];
    void (*f10)(void);
    u8 pad2[8];
    s32 w1c;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2c;
    u8 pad3[8];
    s32 w38;
    s32 w3c;
    s32 w40;
    s32 w44;
    s32 w48;
    u8 b4c;
    u8 b4d;
    u8 pad4[10];
    s32 w58;
} O020D76B4;

extern void sub_020d7a34(void *);
extern void sub_020d7a50(void);
extern u8 g_arm9_020D7A74[];
extern u8 g_arm9_021387C8[];
extern s32 g_arm9_021F8184;

void func_arm9_020D76B4(s32 a, s32 b, s32 c)
{
    O020D76B4 *o = (O020D76B4 *)sub_02082320((char *)g_arm9_020D7A74, 0x110);
    o->f10 = sub_020d7a50;
    o->w1c = 0;
    o->w20 = 0;
    o->w24 = 0;
    o->w28 = 0;
    o->w2c = 0;
    o->w40 = a;
    o->w44 = c;
    o->w48 = -1;
    o->b4c = 0xff;
    o->b4d = 0xff;
    o->w38 = a;
    o->w3c = b;
    o->w58 = *(s32 *)(g_arm9_021387C8 + 0xa2c);
    sub_020d7a34(o);
    g_arm9_021F8184 = sub_020824b8((u8 *)o);
}
