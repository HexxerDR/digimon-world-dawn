#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    void *f10;
    u8 pad14[8];
    s32 f1c;
    u8 pad20[4];
    s32 f24;
    s8 a[6];
    u8 pad2e[2];
    s8 f30;
    u8 f31;
    u8 f32;
    u8 f33;
    s8 b[2];
} Obj;

extern char g_arm9_020EDE7C[];
extern s32 g_arm9_021FA8EC;
void func_arm9_020EDE20(u8 *p);
void func_arm9_020EDE48(void);

void func_arm9_020EDB6C(s32 a)
{
    Obj *o = (Obj *)sub_02082320(g_arm9_020EDE7C, 0x110);
    s32 i;

    o->f10 = (void *)func_arm9_020EDE48;
    o->f1c = a;
    o->f30 = -1;
    o->f31 = 0xff;
    o->f32 = 0xff;
    o->f33 = 0xff;
    o->f24 = -1;
    for (i = 0; i < 6; i++) {
        o->a[i] = -1;
    }
    for (i = 0; i < 2; i++) {
        o->b[i] = -1;
    }
    func_arm9_020EDE20((u8 *)o);
    g_arm9_021FA8EC = sub_020824b8((u8 *)o);
}
