#include "types.h"
#include "arm9_d.h"

typedef struct { s32 v; u8 pad[4]; s16 a; s16 b; u8 pad2[0x14]; } It20;

typedef struct {
    u8 active : 1;
    u8 flagB : 1;
    u8 pad[7];
    It20 *items;
    s32 count;
    u8 rest[0x28];
} E38;

typedef struct { u8 pad[0x1c]; E38 *ents; } M1C;
typedef struct { u8 pad[0x1a]; u16 fl; s16 pad2[12]; s16 x; } Q;

extern s32 g_arm9_021F7F80;
extern M1C *func_arm9_02082478(s32);
extern Q *sub_0207c338(s32);
extern Q *sub_0207c2f4(s32);
extern s32 sub_020d10e8(s32, s32);
extern Q *sub_020d1054(s32, s32);

s32 func_arm9_020CF9A8(s32 idx, s32 j, u32 mask)
{
    s32 ret = 0;
    E38 *e;
    s32 end;
    Q *q;

    if (g_arm9_021F7F80 == 0) {
        return ret;
    }
    if (idx < 0 || idx >= 8) {
        return 0;
    }
    e = &func_arm9_02082478(g_arm9_021F7F80)->ents[idx];
    if (j < 0) {
        end = e->count;
        j = 0;
    } else {
        end = j + 1;
    }
    for (; j < end; j++) {
        if (mask & 1) {
            if (e->flagB == 1) {
                q = sub_0207c338(e->items[j].v);
            } else {
                q = sub_0207c2f4(e->items[j].v);
            }
            if (q->fl & 0x10) {
                ret = 1;
                break;
            }
        }
        if (mask & 2) {
            if (e->items[j].a != -1) {
                ret = 1;
                break;
            }
        }
        if (mask & 4) {
            if (e->items[j].b != -1) {
                ret = 1;
                break;
            }
        }
        if (mask & 8) {
            if (sub_020d10e8(e->flagB == 1 ? 0 : 1, e->items[j].v) != 0) {
                ret = 1;
                break;
            }
            q = sub_020d1054(e->flagB == 1 ? 0 : 1, e->items[j].v);
            if (q->x < 0) {
                ret = 1;
                break;
            }
        }
    }
    return ret;
}
