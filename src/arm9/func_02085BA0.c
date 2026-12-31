#include "types.h"

extern u32 g_arm9_021F3470;
extern u8 g_arm9_021F37BC[];

void func_02087658(void);
void func_020876FC(void);
void func_0208768C(s32 a, s32 b, u32 c);
u8 *func_02086380(u8 *p, s32 a, s32 b);
u8 *func_02086340(s32 a, s32 b, u8 *c, s32 d);
void func_02086B44(void *p, s32 n);
void func_02087638(void);

void func_arm9_02085BA0(void)
{
    u8 *p;
    u8 *q;
    u8 *e;
    u8 *r;

    func_02087658();
    func_020876FC();
    func_0208768C(0x44, 0x43, g_arm9_021F3470);
    p = g_arm9_021F37BC + 0x2A;
    q = func_02086380(p, 7, 0);
    *q = 0xff;
    e = q + 1;
    r = func_02086340(0, 0x12C, e, e - p);
    func_02086B44(p, r - p);
    func_02087638();
}
