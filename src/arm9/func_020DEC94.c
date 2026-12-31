#include "types.h"
#include "arm9_d.h"

/* The library's work object, declared aligned and read through a getter as in 0x020DE6F0 (same object). */
typedef struct {
    u8 a : 1;
    u8 b : 1;
    u8 c : 1;
    u8 d : 5;
} Fl;

extern void sub_020dc448(u8);
extern u8 *sub_020dbda0(s32, s32);
extern void sub_020df67c(void);
extern void sub_020db800(void);
extern void sub_02011498(u8 *);
extern void sub_020db438(s32);
extern void sub_020df518(s32);
extern void sub_02007528(void *, s32, s32);
extern void sub_020df0dc(s32, u8 *, u8);
extern s32 sub_020db458(void);
extern u16 sub_020db448(void);
extern u32 sub_0201926c(u16);
extern void sub_020df7f8(void);
extern void sub_020df7ec(void);
extern void sub_020dbc10(void);
extern u8 *sub_020de570(s32);
extern u8 *g_arm9_021FA888 __attribute__((aligned(4)));
extern u8 g_arm9_021FA838[];
extern u8 g_arm9_021FA820[];
extern u8 g_arm9_020DE610[];

static inline u8 *GetSys020DEC94(void)
{
    return g_arm9_021FA888;
}

s32 func_arm9_020DEC94(u8 *o, s32 kind, s32 idx)
{
    s32 ret = 1;
    u32 ok;

    switch (kind) {
    case 1:
        if (o[2] != 0) {
            ret = 0;
            break;
        }
        sub_020dc448(o[1]);
        g_arm9_021FA888 = sub_020dbda0(0x640, 0x20);
        sub_020df67c();
        GetSys020DEC94()[0x33] = o[1];
        sub_020db800();
        sub_02011498(g_arm9_020DE610);
        sub_020db438(0x400412);
        sub_020df518(-1);
        *(s32 *)(GetSys020DEC94() + 0x3c4) = -1; /* ROM fn+0x8c: the pointer is read before the -1 */
        sub_02007528(GetSys020DEC94() + 0x3e0, 0, 0x100);
        sub_02007528(GetSys020DEC94() + 0x4e0, 0, 0x100);
        *(s32 *)(g_arm9_021FA888 + 0x624) = *(s32 *)(o + 4); /* fn+0xcc: the value is read before the pointer */
        ((Fl *)o)->b = 0;
        ((Fl *)o)->c = 1;
        sub_020df0dc(0, g_arm9_021FA838, g_arm9_021FA820[0]);
        o[2] = 1;
        break;
    case 2:
        ((Fl *)o)->b = 1;
        o[2] = 2;
        break;
    case 3:
        ((Fl *)o)->b = 0;
        o[2] = 4;
        break;
    case 4:
        if (sub_020db458() == 0) {
            o[2] = 0;
            break;
        }
        if (sub_020db458() == 5) {
            if (o[2] == 9) break;
            if (o[2] == 8) {
                o[2] = 9;
                break;
            }
        }
        o[2] = 11;
        break;
    case 5:
        ok = ((Fl *)o)->b == 1;
        if (ok) {
            if (sub_0201926c(sub_020db448()) - 1 == 0) {
                sub_020df7f8();
                sub_020df7ec();
                sub_020dbc10();
                o[2] = 10;
            } else {
                if (sub_020de570(GetSys020DEC94()[0x32])[1] != 7) {
                    ret = 0;
                } else {
                    o[2] = 8;
                }
            }
        } else {
            if (o[2] == 5) {
                if (*(u8 *)(GetSys020DEC94() + idx * 0xd0 + 0x140) == 0) {
                    ret = 0;
                } else {
                    *(s32 *)(GetSys020DEC94() + 0x3c4) = idx;
                    o[2] = 6;
                }
            }
        }
        break;
    }
    return ret;
}
