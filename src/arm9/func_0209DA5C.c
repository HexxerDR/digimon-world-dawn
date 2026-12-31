#include "types.h"

extern u8 *data_021F50D8;
void sub_020a66b4(void);
void sub_0209c6b4(void);
void sub_0209c338(void);
void sub_0209c32c(void);
void sub_0209ca58(void);
extern u8 g_arm9_021F5CC4[];
extern u8 g_arm9_021F5DC4[];

void sub_0209b8a4(void);
void sub_0209ce20(void);
void sub_0209e75c(void *, void *, void *, s32, s32, void *, s32, s32);
void sub_0209fa50(void *, void *, void *, s32, s32);
void sub_020a7ce0(s32, s32, s32, s32, s32, s32, s32, s32);
void sub_020a8900(void *);
u32 sub_0201db5c(s32);
void sub_020075bc(s32, void *, s32);

void func_arm9_0209DA5C(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 s4, s32 s5, s32 s6, s32 s7, s32 s8)
{
    s32 r5;
    s32 r4;

    r4 = a3;
    data_021F50D8 = a0;
    sub_0209b8a4();
    *(s32 *)(data_021F50D8 + 0) = 0;
    *(s32 *)(data_021F50D8 + 4) = (s32)sub_020a66b4;
    *(s32 *)(data_021F50D8 + 8) = (s32)sub_0209c6b4;
    *(s32 *)(data_021F50D8 + 0xc) = (s32)sub_0209c338;
    *(s32 *)(data_021F50D8 + 0x10) = (s32)sub_0209c32c;
    *(s32 *)(data_021F50D8 + 0x14) = s5 == 0 ? 0x2000 : s5;
    *(s32 *)(data_021F50D8 + 0x18) = s6 == 0 ? 0x2000 : s6;
    *(s32 *)(data_021F50D8 + 0x1c) = 0;
    *(s32 *)(data_021F50D8 + 0x20) = (s32)a1;
    *(s32 *)(data_021F50D8 + 0x24) = 0;
    *(s32 *)(data_021F50D8 + 0x28) = 0;
    *(u8 *)(data_021F50D8 + 0x2c) = 0;
    *(u8 *)(data_021F50D8 + 0x2d) = 0;
    *(s32 *)(data_021F50D8 + 0x64) = 0;
    *(u8 **)(data_021F50D8 + 0x68) = g_arm9_021F5CC4;
    *(u8 **)(data_021F50D8 + 0x6c) = g_arm9_021F5DC4;
    *(s32 *)(data_021F50D8 + 0x70) = 0;
    *(s32 *)(data_021F50D8 + 0x74) = 0;
    *(s32 *)(data_021F50D8 + 0x78) = 0;
    *(s32 *)(data_021F50D8 + 0x7c) = 0;
    *(s32 *)(data_021F50D8 + 0x80) = 0;
    *(s32 *)(data_021F50D8 + 0x84) = 0;
    *(s32 *)(data_021F50D8 + 0x88) = 0;
    *(s32 *)(data_021F50D8 + 0x8c) = 0;
    *(s32 *)(data_021F50D8 + 0x90) = 0;
    *(s32 *)(data_021F50D8 + 0x94) = 0;
    sub_0209ce20();
    r5 = a2;
    sub_0209e75c(data_021F50D8 + 0x98, a1, data_021F50D8 + 0x1c, r5,
                 (s32)*(u32 *)(a1 + 0x24), data_021F50D8 + 0x2e, (s32)sub_0209ca58, 0);
    sub_0209fa50(data_021F50D8 + 0x2f8, data_021F50D8 + 0x1c, data_021F50D8 + 0x2e, s7, s8);
    sub_020a7ce0((s32)(data_021F50D8 + 0x354), (s32)(data_021F50D8 + 0x1c), (s32)data_021F50D8,
                 (s32)(data_021F50D8 + 4), (s32)g_arm9_021F5CC4, (s32)g_arm9_021F5DC4, s7, s8);
    sub_020a8900(data_021F50D8 + 0x7d8);
    if (sub_0201db5c(r4) >= 0x100) {
        r5 = 0xff;
    } else {
        r5 = sub_0201db5c(r4);
    }
    sub_020075bc(r4, g_arm9_021F5CC4, r5);
    g_arm9_021F5CC4[r5] = 0;
    if (sub_0201db5c(s4) >= 0x100) {
        r4 = 0xff;
    } else {
        r4 = sub_0201db5c(s4);
    }
    sub_020075bc(s4, g_arm9_021F5DC4, r4);
    g_arm9_021F5DC4[r4] = 0;
}
