#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s16 state;
    s16 timer;
    u8 pad20[8];
    s8 f28;
    s8 f29;
    s8 f2a;
    u8 pad2b[5];
    s32 res;
    u8 pad34[0xe];
    s16 f42;
    s16 f44;
    u8 pad46[2];
    s32 f48;
    s16 f4c;
} MenuState;

extern MenuState *sub_0208245c(void);
extern void sub_0204ef08(s32, s32, s32);
extern void sub_020603f0(void);
extern void sub_0204e848(s32, s32);
extern s32 sub_0203e908(s32);
extern s32 sub_0202eafc(s32);
extern void func_022A710C(s32, s32, s32);
extern void sub_0204c98c(s32, s32, s32);
extern void sub_0204c214(void);
extern void func_022A7B14(s32, s32, s32, s32);
extern s32 func_022A7AE0(void);
extern void sub_0204bfa4(s32);
extern s32 sub_0203d714(s32, s32);
extern void sub_0203e8ec(s32, s32);
extern void sub_0202e748(void);
extern void sub_020339e4(s32);
extern void func_022A7BA4(void);
extern void sub_02058898(s32, s32, s32, s32);
extern void sub_02058854(void);
extern void sub_020588d4(s32, s32);
extern void sub_020586dc(void);
extern s32 sub_02058700(void);
extern s32 sub_0208023c(void);
extern s32 sub_0202e574(s32);
extern void func_022A7B5C(s32, s32, s32);
extern void sub_02049a70(void);
extern void sub_02049acc(void);
extern void sub_020d3598(s32, s32, s32, s32);
extern s32 sub_020d3618(void);
extern void sub_02049a58(void);
extern void sub_02049ab4(void);
extern s32 sub_0208117c(void);
extern u32 sub_02080abc(void);
extern void sub_0204cd5c(s32, s32, s32, s32, s32);
extern void sub_0204cdb4(s32, s32, s32, s32, s32);
extern s32 sub_0204cf78(s32);
extern s32 sub_0204cf8c(s32);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void func_022A7098(void);
extern u8 g_ov17_02101110[];
extern u8 g_ov17_02135A00[];

void func_ov17_022A6694(void)
{
    MenuState *s = sub_0208245c();

    if (s->timer != 0) {
        s->timer = s->timer - 1;
        return;
    }

    switch (s->state) {
    case 0:
        sub_0204ef08(2, -1, 15);
        sub_020603f0();
        sub_0204e848(0, 1);
        s->f44 = sub_0203e908(-32736);
        s->f28 = (sub_0202eafc(0xc3b) != 0) ? 1 : 0;
        s->f29 = 0;
        s->f2a = 0;
        s->f4c = 0;
        func_022A710C(9, 14, 1);
        s->state = s->state + 1;
        return;
    case 1:
        s->f4c = s->f4c - 1;
        if (s->f4c <= -15) {
            s->timer = 20;
            s->state = 0x1f4;
        }
        sub_0204c98c(0, 0x90, s->f4c);
        sub_0204c214();
        return;
    case 0x1f4:
        func_022A7B14(0x2355, s->f28, 1, 14);
        s->state = s->state + 1;
        return;
    case 0x1f5:
        s->res = func_022A7AE0();
        s->f28 = s->res;
        switch (s->res) {
        case -1:
            break;
        case 0:
            sub_0204bfa4(1);
            if (s->f44 == 0) {
                s->state = 0x258;
                return;
            }
            s->f48 = sub_0203d714((s32)g_ov17_02101110, 0x17);
            s->f42 = 0x258;
            s->state = 0x258 + 0x1f4;
            return;
        case 1:
            sub_0204bfa4(1);
            if (s->f44 != 0) {
                sub_0203e8ec(-32734, 1);
                s->state = 0x2710;
                return;
            }
            s->f42 = 0x1f4;
            s->f48 = sub_0203d714((s32)g_ov17_02101110, 0x16);
            s->state = 0x44c;
            return;
        case 2:
            sub_0204bfa4(1);
            s->f29 = 0;
            s->state = 0x320;
            return;
        case 3:
        case 0x270f:
            sub_0204bfa4(3);
            sub_0203e8ec(-32734, -1);
            s->res = 0x270f;
            s->state = 0x270f + 1;
            return;
        }
        break;
    case 0x258:
        func_022A7B14(0x2358, 0, 8, 14);
        s->state = s->state + 1;
        return;
    case 0x259:
        s->res = func_022A7AE0();
        switch (s->res) {
        case -1:
            return;
        case 0:
        case 1:
            sub_0202e748();
            sub_020339e4(s->res);
            s->timer = 0x1e;
            s->state = s->state + 1;
            return;
        case 0x270f:
            s->f28 = 0;
            s->state = 0x1f4;
            return;
        }
        return;
    case 0x25a:
        func_022A7BA4();
        sub_02058898(0, 1, 5, (s32)g_ov17_02135A00);
        sub_02058854();
        sub_020588d4(9, 0);
        sub_020586dc();
        s->state = s->state + 1;
        return;
    case 0x25b:
        if (sub_02058700() == 0) {
            return;
        }
        sub_0203e8ec(-32734, 0);
        s->timer = 0x10;
        s->state = 0x10 + 0x2700;
        return;
    case 0x320:
        func_022A7B14(0x2356, s->f29, 5, 14);
        s->state = s->state + 1;
        return;
    case 0x321:
        s->res = func_022A7AE0();
        s->f29 = s->res;
        switch (s->res) {
        case 0:
            sub_0203e8ec(-32734, 0x64);
            s->state = 0x2710;
            break;
        case 1:
            if (s->f44 != 0) {
                sub_0204bfa4(1);
                sub_0203e8ec(-32734, 0x66);
                s->state = 0x2710;
            } else {
                s->state = s->state + 1;
            }
            break;
        case 2:
            if (s->f44 != 0) {
                sub_0204bfa4(1);
                sub_0203e8ec(-32734, 0x65);
                s->state = 0x2710;
            } else {
                s->state = s->state + 1;
            }
            break;
        case 3:
            if (s->f44 != 0) {
                if (sub_0208023c() < 0x10) {
                    s->state = 0x3e8;
                } else {
                    s->f42 = 0x320;
                    s->f48 = sub_0202e574(0xc7);
                    s->state = 0x44c;
                }
            } else {
                s->state = s->state + 1;
            }
            break;
        case 4:
            if (s->f44 != 0) {
                func_022A7BA4();
                s->state = 0x32a;
            } else {
                s->state = s->state + 1;
            }
            break;
        case 5:
        case 0x270f:
            sub_0204bfa4(3);
            s->f28 = 2;
            s->state = 0x1f4;
            break;
        }
        s->timer = 2;
        return;
    case 0x322:
        s->f42 = 0x320;
        s->f48 = sub_0203d714((s32)g_ov17_02101110, 0x16);
        s->state = 0x44c;
        return;
    case 0x32a:
        sub_02058898(0, 1, 5, (s32)g_ov17_02135A00);
        sub_02058854();
        sub_020588d4(9, 0);
        sub_020586dc();
        s->state = s->state + 1;
        return;
    case 0x32b:
        if (sub_02058700() == 0) {
            return;
        }
        sub_02049a70();
        sub_02049acc();
        sub_020d3598(1, 4, 10, -1);
        s->state = s->state + 1;
        return;
    case 0x32c:
        if (sub_020d3618() != 1) {
            return;
        }
        sub_02049a58();
        sub_02049ab4();
        func_022A710C(9, 14, 1);
        s->state = 0x1f4;
        return;
    case 0x3e8:
        func_022A7B14(0x2357, s->f2a, 1, 14);
        s->state = s->state + 1;
        return;
    case 0x3e9:
        s->res = func_022A7AE0();
        switch (s->res) {
        case -1:
            break;
        case 0:
            sub_0204bfa4(1);
            sub_0203e8ec(-32734, 0x67);
            s->state = 0x2710;
            return;
        case 1:
            sub_0204bfa4(1);
            sub_0203e8ec(-32734, 0x68);
            s->state = 0x2710;
            return;
        case 2:
        case 0x270f:
            sub_0204bfa4(3);
            s->state = 0x320;
            return;
        }
        break;
    case 0x44c:
        func_022A7B5C(s->f48, 2, 4);
        s->state = s->state + 1;
        return;
    case 0x44d:
        if (sub_0208117c() == 0) {
            if ((sub_02080abc() & 1) == 0) {
                return;
            }
        }
        sub_0204bfa4(1);
        s->timer = 0x1e;
        s->state = s->f42;
        return;
    case 0x2710:
        s->f4c = s->f4c + 1;
        if (s->f4c >= 0) {
            func_022A7BA4();
            if (s->res != 0x270f) {
                sub_0204cd5c(0, 0x100, 0, 1, 1);
                sub_0204cd5c(0x900, 0x100, 0, 1, 1);
                sub_0204cd5c(0xa00, 0x800, 0, 1, 1);
                sub_0204cdb4(0, 0x100, 0, 1, 1);
                sub_0204cdb4(0x900, 0x100, 0, 1, 1);
                sub_0204cdb4(0xa00, 0x800, 0, 1, 1);
            }
            s->state = s->state + 1;
            return;
        }
        sub_0204c98c(0, 0x90, s->f4c);
        sub_0204c214();
        return;
    case 0x2711:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        if (s->res != 0x270f) {
            sub_0202de40();
            sub_0202de5c();
        }
        func_022A7098();
        return;
    }
}
