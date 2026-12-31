/* arm9 0x02081D00-0x020820F0, 11 functions: loading of files, number helpers. From src/arm9/func_<ADDR>.c.
 * The task list behind them, arm9_020820f0, is a file of its own: with the seed 0x02129194 and the list's
 * pointer 0x02129198 in one file, 020820F0, 0208221C and 02082320 would reach the pointer from the seed; the ROM loads it
 * by its own address. */
#include "types.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/globals.h"
#include "shared/heap.h"

/* the SDK's file object, as far as it is used here */
typedef struct {
    u8 pad0[0x24];
    u32 top;          /* 0x24 */
    u32 bottom;       /* 0x28 */
    u8 pad2c[0x1c];
} FileObj;

static u32 sSeed_02129194 = 0x7F6E5D4D; /* of 02082090 */

void *func_arm9_02081D00(const char *path);
void *func_arm9_02081DD4(const char *path);
void *func_arm9_02081E68(void *dst, const char *path);
void *func_arm9_02081EBC(void *dst, const char *path);
void *func_arm9_02081F10(void *dst, const char *path);
void *func_arm9_02081F64(void *dst, const char *path);
void *func_arm9_02081FB8(void *dst, const char *path);
void *func_arm9_0208200C(void *dst, const char *path);
s32 func_arm9_02082060(s32 a, s32 b);
s32 func_arm9_02082090(s32 n);
s32 func_arm9_020820CC(s32 n);

/* 0x02081D00: loads a file into a new block of the main heap; 0 if it cannot */
void *func_arm9_02081D00(const char *path)
{
    FileObj file;
    void *obj;
    s32 d;
    s32 ret;
    u32 v;

    obj = 0;
    sub_0200ae30(&file);
    if (sub_0200aae0(&file, path) != 0) {
        d = file.bottom - file.top;
        obj = sub_020c6d68(g_0218EA0C, d, 4);
        if (obj != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            v = sub_020807f4();
            if (v <= g_0218EA10) {
                v = g_0218EA10;
            }
            g_0218EA10 = v;
        }
        ret = sub_0200a95c(&file, obj, d);
        if (d != ret) {
            HeapFree(obj);
            obj = 0;
        }
        sub_0200aa98(&file);
    }
    return obj;
}

/* 0x02081DD4: the same with a block from 0204A05C */
void *func_arm9_02081DD4(const char *path)
{
    FileObj file;
    void *obj;
    s32 len;

    obj = 0;
    sub_0200ae30(&file);
    if (sub_0200aae0(&file, path) != 0) {
        len = file.bottom - file.top;
        obj = sub_0204a05c(len);
        if (sub_0200a95c(&file, obj, len) != len) {
            HeapFree(obj);
            obj = 0;
        }
        sub_0200aa98(&file);
    }
    return obj;
}

/* 0x02081E68: loads and unpacks; the file's block on success, else 0 */
void *func_arm9_02081E68(void *dst, const char *path)
{
    void *r;

    r = func_arm9_02081D00(path);
    if (r != 0) {
        if (sub_020c7a10(r, dst) != 0) {
            return r;
        }
        HeapFree(r);
    }
    return 0;
}

/* 0x02081EBC */
void *func_arm9_02081EBC(void *dst, const char *path)
{
    void *r;

    r = func_arm9_02081DD4(path);
    if (r != 0) {
        if (sub_020c7a10(r, dst) != 0) {
            return r;
        }
        HeapFree(r);
    }
    return 0;
}

/* 0x02081F10 */
void *func_arm9_02081F10(void *dst, const char *path)
{
    void *r;

    r = func_arm9_02081D00(path);
    if (r != 0) {
        if (sub_020c7ad0(r, dst) != 0) {
            return r;
        }
        HeapFree(r);
    }
    return 0;
}

/* 0x02081F64 */
void *func_arm9_02081F64(void *dst, const char *path)
{
    void *r;

    r = func_arm9_02081DD4(path);
    if (r != 0) {
        if (sub_020c7ad0(r, dst) != 0) {
            return r;
        }
        HeapFree(r);
    }
    return 0;
}

/* 0x02081FB8 */
void *func_arm9_02081FB8(void *dst, const char *path)
{
    void *r;

    r = func_arm9_02081D00(path);
    if (r != 0) {
        if (sub_020c7b20(r, dst) != 0) {
            return r;
        }
        HeapFree(r);
    }
    return 0;
}

/* 0x0208200C */
void *func_arm9_0208200C(void *dst, const char *path)
{
    void *r;

    r = func_arm9_02081DD4(path);
    if (r != 0) {
        if (sub_020c7b20(r, dst) != 0) {
            return r;
        }
        HeapFree(r);
    }
    return 0;
}

/* 0x02082060: sum of two angles in degrees, 0 to 359 */
s32 func_arm9_02082060(s32 a, s32 b)
{
    a += b;
    while (a < 0 || a >= 0x168) {
        if (a >= 0x168) {
            a -= 0x168;
        } else if (a < 0) {
            a += 0x168;
        }
    }
    return a;
}

/* 0x02082090: random number below n, 16 bits. The result is an s32: the ROM cuts it to u16 here and in the callers again
 * (ov02 02228968). */
s32 func_arm9_02082090(s32 n)
{
    u32 s;
    if (n <= 0) {
        n = 1;
    }
    s = sSeed_02129194 * 7 + 5;
    sSeed_02129194 = s;
    return (u16)((s >> 16) % (u32)n);
}

/* 0x020820CC: random number, both signs */
s32 func_arm9_020820CC(s32 n)
{
    s32 v = func_arm9_02082090(n);
    if (func_arm9_02082090(2) == 0) {
        v = -v;
    }
    return v;
}
