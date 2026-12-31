/* Merged source file: arm9 0x0205A710-0x0205AD1C, 7 functions, with the file's own data.
 * Compiled with -ipa file.
 *   .data   0x0211FA10 "DSDIG2"
 *   .bss    0x02170E60 the save state, 0x10 bytes */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/heap.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/arm9_args.h"

/* state of the save thread (GUESS), 0x10 bytes */
typedef struct SaveState {
    u16 state;      /* 0x00 */
    u8 pad2[2];
    u8 load;        /* 0x04: requests (GUESS) */
    u8 save;        /* 0x05 */
    u8 check;       /* 0x06 */
    u8 erase;       /* 0x07 */
    u8 loadTries;   /* 0x08 */
    u8 b09;
    u8 b0a;
    u8 eraseTries;  /* 0x0B */
    void *buffer;   /* 0x0C */
} SaveState;

/* .data */
char g_0211FA10[] = "DSDIG2";
/* .bss */
SaveState g_arm9_02170E60;

s32 func_arm9_0205A7F8(void);
void func_arm9_0205A8D8(void);

/* 0x0205A710 */
void func_arm9_0205A710(void)
{
    s32 *p;
    p = (s32 *)&g_arm9_02170E60;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    sub_020297d0(&g_021357C8, g_0211FA10);
    sub_02029ccc();
}

/* 0x0205A74C */
/* This function, 0x0205A7A4, 0x0205A8D8 and 0x0205A928 reach the struct by a local pointer and by name: each pool holds
   the address 0x02170E60 twice, in two registers (owner's standing rule, as src does it). */
void func_arm9_0205A74C(void) { SaveState *q = &g_arm9_02170E60; g_arm9_02170E60.save = 1; if (sub_0202a370() != 0) { q->erase = 1; } sub_02049ae4(); sub_02049a70(); }

/* 0x0205A784 */
void func_arm9_0205A784(void) {
    g_arm9_02170E60.load = 1;
    sub_02049ae4();
    sub_02049a70();
}

/* 0x0205A7A4 */
s32 func_arm9_0205A7A4(void)
{
    SaveState *p = &g_arm9_02170E60;
    if (g_arm9_02170E60.state == 0 && p->load == 0 && p->save == 0 && p->check == 0 && p->erase == 0) {
        sub_02049afc();
        sub_02049a58();
        return 1;
    }
    return 0;
}

/* 0x0205A7F8 */
s32 func_arm9_0205A7F8(void)
{
    SaveState *p = &g_arm9_02170E60; /* ROM: r4 holds the address from before the first call (fn+0x0c) */
    s32 a;
    s32 b;
    void *h;
    u32 t;
    s32 n;

    if (sub_0202981c(0x1001, &g_021357C8) == 0) {
        sub_02049afc();
        sub_02049a58();
        return -1;
    }
    n = sub_020299e4();
    if (((n - 1) & 0x7b2c) != 0) {
        a = n;
    } else {
        a = 0;
    }
    b = ~(n - 1) & 0x7b2c;
    h = sub_020c6d68(g_0218EA0C, b + a, 4);
    if (h != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        t = sub_020807f4();
        if (t <= g_0218EA10) t = g_0218EA10;
        g_0218EA10 = t;
    }
    p->buffer = h;
    if (sub_02029a08(h, b + a) != 0) return 1;
    sub_02049afc();
    sub_02049a58();
    return 0;
}

/* 0x0205A8D8 */
void func_arm9_0205A8D8(void)
{
    SaveState *p = &g_arm9_02170E60;
    void *v;
    if (g_arm9_02170E60.buffer == 0) return;
    v = p->buffer;
    HeapFree(v);
    p->buffer = 0;
}

/* 0x0205A928 */
s32 func_arm9_0205A928(void)
{
    SaveState *p = &g_arm9_02170E60;
    s32 r;
    u8 t;

    sub_02029994();
    switch (g_arm9_02170E60.state) {
    default:
    case 0:
        if (p->check != 0) {
            p->b0a = 1;
            p->check = 0;
            r = func_arm9_0205A7F8();
            if (r != 1) {
                return r;
            }
            if (sub_02029b80() == 0 || sub_02029c54() == 0) {
                p->state = 0x270f;
                return 1;
            }
            p->state = 1;
        } else if (p->erase != 0) {
            t = p->eraseTries;
            p->erase = 0;
            p->eraseTries = t + 1;
            r = func_arm9_0205A7F8();
            if (r != 1) {
                return r;
            }
            if (sub_02029b80() == 0 || sub_02029c54() == 0) {
                p->state = 0x270f;
                return 1;
            }
            p->state = 1;
        } else if (p->save != 0) {
            p->b09 = 1;
            p->save = 0;
            r = func_arm9_0205A7F8();
            if (r != 1) {
                return r;
            }
            sub_0201a0e8(p->buffer, &g_021357C8, 0x7b2c);
            if (sub_02029b80() == 0 || sub_02029bec(&g_021357C8, 0x7b2c) == 0) {
                p->state = 0x270f;
                return 1;
            }
            p->state = 1;
        } else if (p->load != 0) {
            t = p->loadTries;
            p->load = 0;
            p->loadTries = t + 1;
            r = func_arm9_0205A7F8();
            if (r != 1) {
                return r;
            }
            if (sub_02029b80() == 0 || sub_02029b9c(&g_021357C8, 0x7b2c) == 0) {
                p->state = 0x270f;
                return 1;
            }
            p->state = 1;
        }
        break;
    case 1:
        if (sub_02029afc() != 0) {
            p->state = 0x270f;
            break;
        }
        if (sub_02029ca0() != 0) {
            func_arm9_0205A8D8();
            if (p->eraseTries == 1) {
                p->state = 0;
                p->erase = 1;
            } else {
                p->state = 0;
                if (p->load == 0) {
                    p->loadTries = 0;
                }
                if (p->save == 0) {
                    p->b09 = 0;
                }
                if (p->check == 0) {
                    p->b0a = 0;
                }
                if (p->erase == 0) {
                    p->eraseTries = 0;
                }
            }
        }
        break;
    case 0x270f:
        switch (sub_02029afc()) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            sub_02029ccc();
            p->state = 0;
            p->load = 0;
            p->save = 0;
            p->check = 0;
            p->erase = 0;
            p->loadTries = 0;
            p->b09 = 0;
            p->b0a = 0;
            p->eraseTries = 0;
            func_arm9_0205A8D8();
            sub_02029b0c();
            sub_02049afc();
            sub_02049a58();
            return 0;
        case 7:
            if (p->loadTries >= 2) {
                sub_02029ccc();
                p->state = 0;
                p->load = 0;
                p->save = 0;
                p->check = 0;
                p->erase = 0;
                p->loadTries = 0;
                p->b09 = 0;
                p->b0a = 0;
                p->eraseTries = 0;
                func_arm9_0205A8D8();
                sub_02029b0c();
                sub_02049afc();
                sub_02049a58();
                return 0;
            }
            p->state = 0;
            p->load = 1;
            p->save = 0;
            p->check = 1;
            p->erase = 0;
            p->b09 = 0;
            p->b0a = 0;
            p->eraseTries = 0;
            func_arm9_0205A8D8();
            sub_02029b0c();
            break;
        case 6:
            p->state = 0;
            p->load = 0;
            p->save = 0;
            p->check = 0;
            p->erase = 0;
            p->loadTries = 0;
            p->b09 = 0;
            p->b0a = 0;
            p->eraseTries = 0;
            func_arm9_0205A8D8();
            sub_02029b0c();
            sub_02049afc();
            sub_02049a58();
            return 0;
        case 0:
        case 8:
        case 9:
        case 10:
        case 11:
        default:
            p->state = 0;
            p->load = 0;
            p->save = 0;
            p->check = 0;
            p->erase = 0;
            p->loadTries = 0;
            p->b09 = 0;
            p->b0a = 0;
            p->eraseTries = 0;
            func_arm9_0205A8D8();
            sub_02029b0c();
            sub_02049afc();
            sub_02049a58();
            return -1;
        }
        break;
    }
    return 1;
}
