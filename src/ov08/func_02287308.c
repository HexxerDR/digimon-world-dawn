#include "types.h"
#include "ov08_x.h"

void func_02287528(s32, s32, s32);
void func_020CC730(void);
void func_022859B0(void *);
void func_0207AC0C(void);
void func_0207AC30(void);
void func_02061C68(void);
void func_02061C88(void);
void func_0204F2B0(s32);
void func_0204F2BC(s32);
void func_0204BF00(void);
void func_0208245C(void);
void func_020823D8(void);
void func_02049BC8(s32);
void func_02049C0C(s32);
extern u8 g_021F7C24;

void func_ov08_02287308(u8 *p)
{
    switch (p[0xD6]) {
    case 0:
        func_02287528(0, 2, 0);
        func_02287528(1, 2, 0);
        *(u16 *)(p + 0xC4) = 0x20;
        p[0xD6] = p[0xD6] + 1;
        break;
    case 1:
        if (*(u16 *)(p + 0xC4) != 0) {
            *(u16 *)(p + 0xC4) = *(u16 *)(p + 0xC4) - 1;
            return;
        }
        func_020CC730();
        func_022859B0(p);
        func_0207AC0C();
        func_0207AC30();
        func_02061C68();
        func_02061C88();
        func_0204F2B0(((s8 *)p)[0x9B]);
        func_0204F2B0(((s8 *)p)[0x9A]);
        func_0204F2B0(((s8 *)p)[0x9D]);
        func_0204F2B0(((s8 *)p)[0x9C]);
        func_0204F2B0(((s8 *)p)[0x99]);
        func_0204F2BC(((s8 *)p)[0x96]);
        func_0204F2BC(((s8 *)p)[0x95]);
        func_0204F2BC(((s8 *)p)[0x98]);
        func_0204F2BC(((s8 *)p)[0x97]);
        func_0204F2BC(((s8 *)p)[0x94]);
        if (p[0xE3] == 0) {
            func_0204BF00();
            p[0xD8] = 3;
            g_021F7C24 = 0x40;
            func_0208245C();
            func_020823D8();
            func_02049BC8(0x1F);
            func_02049C0C(0x1F);
            return;
        }
        if (p[0xE3] == 1) {
            p[0xD8] = 4;
            p[0xD6] = 0;
            return;
        }
        if (p[0xE3] == 2) {
            p[0xD8] = 5;
            p[0xD6] = 0;
        }
        break;
    }
}
