#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    u8 pad14[8];
    u8 *w1c;
    u16 h20;
    u8 pad22[2];
    s32 w24;
} O_0207FC20;

extern void sub_0207fa24(void);
extern char g_arm9_cb_0207FD7C[];
extern void g_arm9_cb_0207FCD8(void);
extern s32 g_arm9_cb_0218A480[];
extern s32 g_arm9_cb_0218EA0C[];
extern u32 g_arm9_cb_0218EA10[];
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);

void func_arm9_0207FC20(s32 arg)
{
    O_0207FC20 *o;
    u8 *buf;
    u32 v;
    sub_0207fa24();
    o = (O_0207FC20 *)sub_02082320(g_arm9_cb_0207FD7C, 0x11e);
    g_arm9_cb_0218A480[2] = sub_020824b8((u8 *)o);
    g_arm9_cb_0218A480[1] = (s32)o;
    o->f10 = g_arm9_cb_0207FCD8;
    o->w24 = arg;
    o->h20 = 0;
    buf = (u8 *)sub_020c6d68(g_arm9_cb_0218EA0C[0], 0x30, 4);
    if (buf != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_arm9_cb_0218EA10[0]) {
            v = g_arm9_cb_0218EA10[0];
        }
        g_arm9_cb_0218EA10[0] = v;
    }
    o->w1c = buf;
    sub_0201A154(buf, 0, 0x30);
}
