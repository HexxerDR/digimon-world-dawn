#include "types.h"


typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 rest : 6;
} Flags020DF14C;

typedef struct {
    u8 active;
    u8 pad[0xcf];
} Unit020DF14C;

typedef struct {
    u8 pad0[0x30];
    u8 count;
    u8 sel;
    u8 pad32[0x140 - 0x32];
    Unit020DF14C units[4];
} Sys020DF14C;

extern Sys020DF14C *g_arm9_021FA888 __attribute__((aligned(4)));

static inline BOOL SysExists020DF14C(void)
{
    BOOL r;

    if (g_arm9_021FA888 != NULL) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

static inline BOOL IsFlagSet020DF14C(Flags020DF14C *f)
{
    BOOL r;

    if (f->b1 == 1) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

s32 func_arm9_020DF14C(Flags020DF14C *p)
{
    s32 n;
    s32 i;

    n = 0;
    if (!SysExists020DF14C()) {
        return 0;
    }
    if (IsFlagSet020DF14C(p)) {
        if (g_arm9_021FA888->sel == 0xff) {
            return 0;
        }
        n = g_arm9_021FA888->count;
    } else {
        for (i = 0; i < 4; i++) {
            if (g_arm9_021FA888->units[i].active) {
                n++;
            }
        }
    }
    return n;
}
