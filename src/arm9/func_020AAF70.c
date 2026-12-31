#include "types.h"

/* no template: parse three length-prefixed fields (0xff and 0 mean empty) out of a byte cursor, then hand them on */
void func_020AB034(u8 *a, void *b, u8 l1, u8 *pa, u8 l2, u8 *pb, u8 l3, u8 *pc);

void func_arm9_020AAF70(u8 *a, void *b, u8 *p, s32 rem)
{
    u8 l1;
    u8 l2;
    u8 l3;
    u8 *pa;
    u8 *pb;
    u8 *pc;

    pa = NULL;
    pb = NULL;
    pc = NULL;
    if (rem < 3) {
        return;
    }
    l1 = *p++;
    rem--;
    if (l1 != 0 && l1 != 0xff) {
        pa = p;
        p += l1;
        rem -= l1;
    }
    if (rem < 2) {
        return;
    }
    l2 = *p++;
    rem--;
    if (l2 != 0 && l2 != 0xff) {
        pb = p;
        p += l2;
        rem -= l2;
    }
    if (rem < 1) {
        return;
    }
    l3 = *p;
    rem--;
    if (l3 != 0 && l3 != 0xff) {
        pc = p + 1;
        rem -= l3;
    }
    if (rem < 0) {
        return;
    }
    func_020AB034(a, b, l1, pa, l2, pb, l3, pc);
}
