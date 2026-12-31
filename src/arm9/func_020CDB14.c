#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u16 h4;
} E_020CDB14;

extern E_020CDB14 g_arm9_021393DC[];
extern E_020CDB14 *sub_020cdda0(E_020CDB14 *, s32);
extern s32 sub_020ce964(u16);

s32 func_arm9_020CDB14(u32 *pa, u32 *pb)
{
    u32 a = *pa;
    u32 b = *pb;
    E_020CDB14 *ea;
    E_020CDB14 *eb;
    s32 ra;
    s32 rb;
    if (a == 0 && b == 0) {
        return 0;
    }
    if (a == 0 && b != 0) {
        return 1;
    }
    if (a != 0 && b == 0) {
        return -1;
    }
    ea = sub_020cdda0(g_arm9_021393DC, a);
    eb = sub_020cdda0(g_arm9_021393DC, b);
    ra = sub_020ce964(ea->h4);
    rb = sub_020ce964(eb->h4);
    if (ra < rb) {
        return 1;
    }
    if (ra > rb) {
        return -1;
    }
    if ((u32)ea->w0 > (u32)eb->w0) {
        return 1;
    }
    return -((u32)ea->w0 < (u32)eb->w0);
}

