#include "types.h"

extern s32 g_022A4790[];

u8 *func_0208245C(void);
void sub_02292ac0(u8 *);
s32 sub_0207A944(u16, s16, s32, u16, u16);
void sub_02067588(u8 *, s32, s32, s32, s32);
void sub_0207C034(s32, s16, s16);
void sub_0202EB88(s32);
s16 sub_0204B8E4(s32, s32);
s16 sub_0204B90C(s32, s32);
void sub_0204EDBC(s32, s32, s32);
void sub_0204EF08(s32, s32, s32);
void sub_022926F8(u8 *);
void sub_020677E0(void);
void sub_0204BFA4(s32);
void sub_02292c28(u8 *);
void sub_02292dd8();
void sub_022933d8();
void sub_02292078(u8 *);
void sub_02292a4c();
void sub_02292ab0();
void sub_02035a2c();
s32 sub_02035e48();
s32 sub_0229dc28();
void sub_0229de7c();
void sub_020823d8();
void sub_02293420(u8 *);

#define S16(p, off) (*(s16 *)((u8 *)(p) + (off)))
#define U16(p, off) (*(u16 *)((u8 *)(p) + (off)))
#define S32(p, off) (*(s32 *)((u8 *)(p) + (off)))

void func_ov07_0229224C(void) {
    u8 *st;
    s32 state;
    s32 v;

    st = func_0208245C();
    state = U16(st, 0x1c);
    switch (state) {
    case 0:
        sub_02292ac0(st);
        U16(st, 0x1c) = U16(st, 0x1c) + 1;
        break;
    case 1:
        S32(st, 0x28) = sub_0207A944(0x16d, 0x10, 0xa8, 0xf, 0);
        S32(st, 0x2c) = sub_0207A944(0x17f, 0xa4, 0xb0, 0xe, 0);
        sub_02067588(st + 0x1c, 0x384, 2, 0x708, 1);
        sub_0207C034(S32(st, 0x28), 1, -1);
        U16(st, 0x1c) = 0xa;
        break;
    case 0xa:
        break;
    case 0x2bc:
        sub_0202EB88(9);
        sub_0204B8E4(2, 0x80);
        S16(st, 0x4a) = sub_0204B8E4(2, 1);
        S16(st, 0x4c) = sub_0204B90C(2, 1);
        sub_0204EDBC(2, 0, 0xf);
        sub_0204EF08(2, 1, 0xf);
        sub_022926F8(st);
        sub_02292ac0(st);
        U16(st, 0x1c) = U16(st, 0x1c) + 1;
        break;
    case 0x2bd:
        S32(st, 0x28) = sub_0207A944(0x16d, 0x10, 0xa8, 0xf, 0);
        S32(st, 0x2c) = sub_0207A944(0x17f, 0xa4, 0xb0, 0xe, 0);
        sub_02067588(st + 0x1c, 0x384, 2, 0x708, 1);
        sub_0207C034(S32(st, 0x28), 1, -1);
        U16(st, 0x1c) = 0xa;
        break;
    case 0x708:
        sub_020677E0();
        sub_0204BFA4(1);
        switch (S16(st, 0x34)) {
        case 0:
            U16(st, 0x1c) = 0xed9;
            break;
        case 1:
            U16(st, 0x1c) = 0x12c1;
            break;
        case 2:
            U16(st, 0x1c) = 0xaf1;
            break;
        }
        break;
    case 0xed9:
        sub_02292c28(st);
        sub_02292dd8(st);
        sub_02067588(st + 0x1c, 0xedb, 2, 0, 0);
        sub_0207C034(S32(st, 0x28), 2, -1);
        U16(st, 0x1c) = U16(st, 0x1c) + 1;
        break;
    case 0xeda:
        break;
    case 0xedb:
        sub_0204BFA4(3);
        sub_02292ac0(st);
        sub_022933d8();
        sub_02067588(st + 0x1c, 0x384, 2, 0x708, 1);
        sub_0207C034(S32(st, 0x28), 1, -1);
        U16(st, 0x1c) = 0xa;
        break;
    case 0x12c1:
        sub_02292078(st);
        sub_02292a4c(st);
        sub_02292ab0();
        U16(st, 0x1c) = U16(st, 0x1c) + 1;
        break;
    case 0x12c2:
        U16(st, 0x1c) = state + 1;
        sub_02035a2c();
        break;
    case 0x12c3:
        if (sub_02035e48() == 0) {
            U16(st, 0x1c) = 0x2bc;
        }
        break;
    case 0xaf1:
        sub_02292078(st);
        sub_02292a4c(st);
        sub_02292ab0();
        U16(st, 0x1c) = U16(st, 0x1c) + 1;
        break;
    case 0xaf2:
        sub_0229de7c();
        U16(st, 0x1c) = U16(st, 0x1c) + 1;
        break;
    case 0xaf3:
        if (sub_0229dc28() == 1) {
            U16(st, 0x1c) = 0x2bc;
        }
        break;
    case 0x384:
        sub_0204BFA4(3);
        U16(st, 0x1c) = U16(st, 0x1c) + 1;
        break;
    case 0x385:
        sub_02292078(st);
        sub_02292a4c(st);
        sub_02292ab0();
        U16(st, 0x1c) = U16(st, 0x1c) + 1;
        break;
    case 0x386:
        sub_020823d8(st);
        g_022A4790[0] = 0;
        g_022A4790[1] = -1;
        return;
    default:
        break;
    }
    sub_02293420(st);
}
