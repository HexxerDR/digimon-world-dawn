#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad[0x18];
    u8 *p;
} O02041C54;

extern s32 sub_020497b0(u8 *, s16);
extern s32 sub_0205ef5c(u16);

void func_arm9_02041C54(O02041C54 *o)
{
    u16 a = sub_020497b0((u8 *)o, ((s16 *)o->p)[1]);
    u16 b = sub_020497b0((u8 *)o, ((s16 *)o->p)[2]);
    if (b == 0) {
        if (sub_0205ef5c(a) == 0) {
            o->p += 6;
        } else {
            o->p = o->p + *(u16 *)o->p * 2;
        }
    } else {
        if (sub_0205ef5c(a) != 0) {
            o->p += 6;
        } else {
            o->p = o->p + *(u16 *)o->p * 2;
        }
    }
}
