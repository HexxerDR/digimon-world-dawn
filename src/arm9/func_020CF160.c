#include "types.h"
#include "arm9_d.h"

typedef struct { u8 pad[0x108]; s16 v[8]; } S020CF160;

void func_arm9_020CF160(s32 idx, S020CF160 *b, s32 delta, s32 limit, s32 *outOld, s32 *outNew)
{
    s32 cur;
    s32 v;

    if (b == 0) {
        return;
    }
    if (idx < 0) {
        return;
    }
    if (idx >= 8) {
        return;
    }
    if (limit < 0 || limit >= 0x578) {
        limit = 0x578;
    }
    if (delta == 0) {
        if (outOld != 0) {
            *outOld = b->v[idx];
        }
        if (outNew == 0) {
            return;
        }
        *outNew = b->v[idx];
        return;
    }
    if (delta > 0) {
        cur = b->v[idx];
        if (cur >= limit) {
            if (outOld != 0) {
                *outOld = cur;
            }
            if (outNew == 0) {
                return;
            }
            *outNew = b->v[idx];
            return;
        }
    }
    {
        cur = b->v[idx];
        v = (s16)(cur + delta);
        if (delta > 0) {
            if (v <= -500) {
                v = -500;
            } else if (v >= limit) {
                v = (s16)limit;
            }
        } else {
            if (v <= -500) {
                v = -500;
            }
        }
        b->v[idx] = v;
        if (outOld != 0) {
            *outOld = cur;
        }
        if (outNew != 0) {
            *outNew = v;
        }
        return;
    }
}
