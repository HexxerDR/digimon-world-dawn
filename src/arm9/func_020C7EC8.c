#include "types.h"

void sub_020c7c0c(u8 *);

void func_arm9_020C7EC8(u8 *obj)
{
    u32 st;
    u32 cur;
    u32 end;
    u32 base;
    u8 *ent;

    st = *(u32 *)(obj + 0x14);
    if (st == 0) {
        st = *(u32 *)(*(u8 **)(obj + 0x18) + 8);
    }
    switch (st) {
    case 3:
    case 4:
        *(u32 *)(obj + 4) ^= 1;
        ent = *(u8 **)(obj + 0x18);
        cur = *(u32 *)obj;
        base = *(u32 *)(ent + 0xc);
        end = base + (*(u16 *)(ent + 2) << 3) - 8;
        if (cur > end) {
            goto clamp;
        }
        if (*(u32 *)(obj + 0x1c) == 1) {
            ((void (*)(u32, u32))(*(u32 *)(obj + 0x24)))(*(u32 *)(obj + 0x20), *(u32 *)(obj + 0xc));
        }
        st = *(u32 *)(obj + 0x14);
        if (st == 0) {
            st = *(u32 *)(*(u8 **)(obj + 0x18) + 8);
        }
        if (st != 2) {
            if (st != 4) {
                *(u32 *)(obj + 8) = 0;
                goto clamp;
            }
        }
        sub_020c7c0c(obj);
        goto clamp;
    default:
        break;
    }
    if (*(u32 *)(obj + 0x1c) == 1) {
        ((void (*)(u32, u32))(*(u32 *)(obj + 0x24)))(*(u32 *)(obj + 0x20), *(u32 *)(obj + 0xc));
    }
    st = *(u32 *)(obj + 0x14);
    if (st == 0) {
        st = *(u32 *)(*(u8 **)(obj + 0x18) + 8);
    }
    if (st != 2) {
        if (st != 4) {
            *(u32 *)(obj + 8) = 0;
            goto clamp;
        }
    }
    sub_020c7c0c(obj);
clamp:
    ent = *(u8 **)(obj + 0x18);
    cur = *(u32 *)obj;
    base = *(u32 *)(ent + 0xc);
    end = base + (*(u16 *)ent << 3) - 8;
    if (cur > end) {
        *(u32 *)obj = end;
        return;
    }
    if (cur < base) {
        *(u32 *)obj = base;
    }
}
