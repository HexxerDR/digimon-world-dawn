#include "types.h"

extern u8 data_02250310[];
extern s32 func_ov03_02227EB0(s8 *s);
extern s32 func_ov03_02228020(const u8 *a, const u8 *b, s32 n);

typedef struct {
    s32 len;
    u8 name[0x4c];
    u32 flags;
} Ov03Rec;

typedef struct {
    s32 count;
    Ov03Rec recs[0x40];
} Ov03RecList;

// Thumb; scans up to 0x40 records of 0x54 bytes and counts the ones whose name matches a constant string.
s32 func_ov03_02229470(Ov03RecList *p)
{
    s32 n;
    s32 result = 0;
    s32 i;
    s32 count = 0;

    n = p->count;
    if (n == 0) {
        return 5;
    }
    if ((u32)n > 0x40) {
        n = 0x40;
    }
    for (i = 0; i < n; i++) {
        if ((p->recs[i].flags & 1) != 0) {
            if (p->recs[i].len == func_ov03_02227EB0((s8 *)data_02250310)) {
                if (func_ov03_02228020(p->recs[i].name, data_02250310,
                                       func_ov03_02227EB0((s8 *)data_02250310)) == 0) {
                    count++;
                }
            }
        }
    }
    if (count > 1) {
        result = 4;
    }
    if (count == 0) {
        result = 5;
    }
    return result;
}
