#include "types.h"

typedef struct E {
    u8 p0[4];
    s32 f4;
    u8 p8[8];
    s32 f10;
    u8 p14[0x1c];
    s32 f30;
    s32 f34;
    u8 f38;
    u8 p39[7];
} E;

extern E *data_02253C0C;

s32 *sub_0224aabc(s32);
void func_0224CBFC(s32, s32 *);

void func_ov03_0224CD24(s32 idx)
{
    s32 *node;
    s32 *r;
    s32 i;

    if (data_02253C0C[idx].f38 == 0) {
        return;
    }
    node = (s32 *)data_02253C0C[idx].f10;
    if (node != (s32 *)((u8 *)&data_02253C0C[idx] + 0x20)) {
        do {
            ((void (*)(void *, s32))node[2])(node, node[3]);
            node = (s32 *)node[1];
        } while (node != (s32 *)((u8 *)&data_02253C0C[idx] + 0x20));
    }
    i = 0;
    if (data_02253C0C[idx].f34 <= 0) {
        return;
    }
    do {
        r = sub_0224aabc(data_02253C0C[idx].f4);
        if (r == 0) {
            return;
        }
        func_0224CBFC(idx, r);
        i++;
    } while (i < data_02253C0C[idx].f34);
}




