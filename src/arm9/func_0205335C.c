#include "types.h"
#include "arm9_ca.h"

void func_arm9_0205335C(u8 *p)
{
    u8 f;
    u8 t;
    f = p[0x9c];
    if ((f & 1) == 0) {
        return;
    }
    t = p[1];
    if ((f & 2) != 0) {
        if (t < 4) {
            sub_0204b99c(t, *(u16 *)(p + 2));
        } else {
            sub_0204bb80(t, *(u16 *)(p + 2));
        }
    } else {
        if (t < 4) {
            sub_0204b934(t, *(u16 *)(p + 2));
        } else {
            sub_0204bb18(t, *(u16 *)(p + 2));
        }
    }
}
