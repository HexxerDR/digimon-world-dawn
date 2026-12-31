#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x24]; u32 f24; u8 f28; u8 pad29; s8 f2a; u8 pad2b[9]; u8 f34[0x18]; s32 f4c; } Obj0228BDA8;
typedef enum { E_A, E_B } Fo155E; /* fo155 */
extern u16 g_02298248[];
extern u8 g_02298248b[];
extern u8 g_022982a8[];
extern void sub_020d13f8(s32, void *, s32, s32, u16);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern void sub_020cf668(s32, void *);
extern void sub_020cf7c0(s32, s32);

void func_ov06_0228BDA8(Obj0228BDA8 *o)
{
    Fo155E v; /* fo155 */
    sub_020d13f8((o->f24 & 1) != 0, o->f34, 0x97, o->f2a, o->f28 + 8);
    o->f4c = -1;
    g_02298248[0] = 0x16e;
    if (o->f24 & 0x20) {
        g_02298248[0] = 0x170;
    }
    if (o->f24 & 1) {
        v = E_A;
    } else {
        v = E_B;
    }
    o->f4c = sub_020cf314((void*)g_02298248b, 6, o->f28, v);
    sub_020cf668(o->f4c, g_022982a8);
    if (!(o->f24 & 2)) {
        sub_020cf7c0(o->f4c, 1);
    }
    if (!(o->f24 & 4)) {
        sub_020cf7c0(o->f4c, 2);
    }
    if (!(o->f24 & 8)) {
        sub_020cf7c0(o->f4c, 0);
    }
    if (o->f24 & 0x10) {
        return;
    }
    sub_020cf7c0(o->f4c, 3);
}
