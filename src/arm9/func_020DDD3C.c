#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u16 f0 : 1;
    u16 f1 : 1;
    u16 f2 : 1;
    u16 f3 : 2;
    u16 f5 : 1;
    u16 f6 : 1;
    u16 f7 : 1;
    u16 f8 : 1;
    u16 f9 : 7;
} Flg;

typedef struct {
    s32 w0;
    Flg fl;
} Obj_DD3C;

extern Obj_DD3C *g_arm9_021FA884;
extern u8 g_arm9_021FA828[];
extern u8 g_arm9_021FA82A[];
extern void sub_02007528(void *, s32, s32);
extern void sub_02006d84(void *);
extern void sub_020075bc(u8 *, void *, s32);
extern void sub_020dd0f8(void *, void *);
extern void sub_020ddef8(void);
extern void sub_020ddf1c(void);

void func_arm9_020DDD3C(void)
{
    Obj_DD3C *o;
    u8 buf[0x50];

    o = g_arm9_021FA884;
    o->w0 = 0;
    o->fl.f0 = 0;
    o->fl.f1 = 0;
    o->fl.f2 = 0;
    o->fl.f3 = 0;
    o->fl.f5 = 0;
    o->fl.f6 = 0;
    o->fl.f7 = 0;
    o->fl.f9 = 0;
    sub_02007528((u8 *)o + 0x20, 0, 0x200);
    sub_02007528((u8 *)o + 0x220, 0, 0x200);
    sub_02007528((u8 *)o + 0x420, 0, 0x10);
    if (g_arm9_021FA828[1] == 0) {
        sub_02006d84(buf);
        sub_02007528(g_arm9_021FA828, 0, 0x10);
        g_arm9_021FA828[1] = *(u16 *)(buf + 0x18);
        if ((u32)(*(u16 *)(buf + 0x18) & 0xff) > 7) {
            g_arm9_021FA828[1] = 7;
        }
        sub_020075bc(buf + 4, g_arm9_021FA82A, g_arm9_021FA828[1] << 1);
    }
    sub_020dd0f8(g_arm9_021FA828, (u8 *)o + 0x420);
    *(s32 *)((u8 *)o + 0x1228) = 0;
    *(s32 *)((u8 *)o + 0x122c) = 0;
    *(s32 *)((u8 *)o + 0x1230) = 0;
    *(s32 *)((u8 *)o + 0x1234) = 0;
    *((u8 *)o + 0x1238) = 0xff;
    *((u8 *)o + 0x1239) = 0xff;
    sub_020ddef8();
    sub_020ddf1c();
}
