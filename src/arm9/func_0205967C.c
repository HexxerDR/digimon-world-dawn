#include "types.h"

typedef struct {
    u8 b0;
    u8 pad[0x5b];
    s32 w5c;
    s16 h60;
    s16 h62;
    u8 pad64[2];
    u16 h66;
    s16 h68;
    u8 pad6a[4];
    s16 h6e;
    s16 h70;
    u8 pad72[6];
    s32 w78;
    s32 w7c;
    s16 h80;
    s16 h82;
    u8 pad84[0x220 - 0x84];
} E0205967C;

extern u8 *sub_0204f2c8(s32);
extern void sub_02051330(void *);
extern s8 g_0216FB6C[];
extern E0205967C g_arm9_0216FD60[];

void func_arm9_0205967C(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        u8 *t;
        g_0216FB6C[i] = -1;
        g_arm9_0216FD60[i].b0 = 0;
        t = sub_0204f2c8(5);
        g_arm9_0216FD60[i].h60 = 4;
        g_arm9_0216FD60[i].h62 = 0;
        g_arm9_0216FD60[i].h66 = 0xffff;
        g_arm9_0216FD60[i].h68 = 5;
        g_arm9_0216FD60[i].h6e = (*(u16 *)(t + 0xe) * 2 + 8) / 8;
        g_arm9_0216FD60[i].h70 = 1;
        g_arm9_0216FD60[i].w78 = 0;
        g_arm9_0216FD60[i].w7c = 0;
        g_arm9_0216FD60[i].h80 = 0;
        g_arm9_0216FD60[i].h82 = 0;
        g_arm9_0216FD60[i].w5c = 2;
        sub_02051330(&g_arm9_0216FD60[i].w5c);
    }
}
