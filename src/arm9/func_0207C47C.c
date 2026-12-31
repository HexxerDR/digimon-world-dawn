#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
} E0207C47C;

typedef struct {
    u16 cnt;
    u8 pad2[10];
    E0207C47C *ents;
} R0207C47C;

typedef struct {
    u32 w0;
    R0207C47C *recs;
} A0207C47C;

s32 func_arm9_0207C47C(A0207C47C *a, s32 idx, s32 target, E0207C47C **out)
{
    s32 i = 0;
    s32 n = a->recs[idx].cnt;
    s32 sum = i;
    if (n > 0) {
        E0207C47C *t = a->recs[idx].ents;
        do {
            sum += t[i].h4;
            if (sum >= target) {
                *out = &t[i];
                return (s16)i;
            }
            i++;
        } while (i < n);
    }
    *out = 0;
    return -1;
}
