#include "types.h"
#include "ov07_oc.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 pad18[0x18 - 0xc];
    s32 w18;
    s32 w1c;
    s32 w20;
    u8 pad30[0x30 - 0x24];
    s32 w30;
    s32 w34;
    s32 w38;
    u8 pad48[0x48 - 0x3c];
    s32 w48;
    s32 w4c;
    s32 w50;
} In02295E18;

typedef struct {
    u8 pad0[0x24];
    In02295E18 *p24;
    u8 pad1[0x88 - 0x28];
    s32 w88;
    s32 w8c;
} Obj02295E18;

extern s32 g_0218EA0C;
void func_020807CC(void);
void func_020C6D28(s32, s32);
void func_0204D444(s32);
void func_0204D430(s32);

void func_ov07_02295E18(Obj02295E18 *o)
{
    s32 h;

    func_0204D444(o->w88);
    func_0204D430(o->w8c);
    h = o->p24->w0;
    if (h != 0) {
        if (h != 0) {
            func_020807CC();
        }
        func_020C6D28(g_0218EA0C, h);
        o->p24->w0 = 0;
    }
    h = o->p24->w4;
    if (h != 0) {
        if (h != 0) {
            func_020807CC();
        }
        func_020C6D28(g_0218EA0C, h);
        o->p24->w4 = 0;
    }
    h = o->p24->w8;
    if (h != 0) {
        if (h != 0) {
            func_020807CC();
        }
        func_020C6D28(g_0218EA0C, h);
        o->p24->w8 = 0;
    }
    h = o->p24->w18;
    if (h != 0) {
        if (h != 0) {
            func_020807CC();
        }
        func_020C6D28(g_0218EA0C, h);
        o->p24->w18 = 0;
    }
    h = o->p24->w1c;
    if (h != 0) {
        if (h != 0) {
            func_020807CC();
        }
        func_020C6D28(g_0218EA0C, h);
        o->p24->w1c = 0;
    }
    h = o->p24->w20;
    if (h != 0) {
        if (h != 0) {
            func_020807CC();
        }
        func_020C6D28(g_0218EA0C, h);
        o->p24->w20 = 0;
    }
    h = o->p24->w30;
    if (h != 0) {
        if (h != 0) {
            func_020807CC();
        }
        func_020C6D28(g_0218EA0C, h);
        o->p24->w30 = 0;
    }
    h = o->p24->w34;
    if (h != 0) {
        if (h != 0) {
            func_020807CC();
        }
        func_020C6D28(g_0218EA0C, h);
        o->p24->w34 = 0;
    }
    h = o->p24->w38;
    if (h != 0) {
        if (h != 0) {
            func_020807CC();
        }
        func_020C6D28(g_0218EA0C, h);
        o->p24->w38 = 0;
    }
    h = o->p24->w48;
    if (h != 0) {
        if (h != 0) {
            func_020807CC();
        }
        func_020C6D28(g_0218EA0C, h);
        o->p24->w48 = 0;
    }
    h = o->p24->w4c;
    if (h != 0) {
        if (h != 0) {
            func_020807CC();
        }
        func_020C6D28(g_0218EA0C, h);
        o->p24->w4c = 0;
    }
    h = o->p24->w50;
    if (h != 0) {
        if (h != 0) {
            func_020807CC();
        }
        func_020C6D28(g_0218EA0C, h);
        o->p24->w50 = 0;
    }
}

