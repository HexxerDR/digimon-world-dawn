#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x30];
    s32 w30;
    s32 w34;
    s32 w38;
    s32 w3c;
    s32 w40;
    s32 w44;
    u8 pad1[0x5e - 0x48];
    u8 b5e;
    u8 b5f;
    u8 b60;
    u8 b61;
    u8 b62;
    u8 pad2[0x70 - 0x63];
    s32 w70;
    s32 w74;
} Obj0229E688;

extern struct {
    u8 pad0[0x18];
    s32 w18;
    s32 w1c;
} g_022A4880;
extern s32 g_0218EA0C;

void sub_022a0378(void);
void sub_022a0874(void);
void sub_022a10c4(Obj0229E688 *);
void sub_022a2f28(void);
void sub_022a32f4(void);
void sub_022a3950(void);
void sub_0204f4dc(void);
void sub_022a076c(void);

#define FREE(f) do { \
    s32 v = o->f; \
    if (v != 0) { \
        if (v != 0) func_020807CC(); \
        func_020C6D28(g_0218EA0C, v); \
        o->f = 0; \
    } \
} while (0)

#define BYTE(f) do { \
    if (o->f != 0xff) { \
        func_0204F99C(o->f); \
        o->f = 0xff; \
    } \
} while (0)

#define HND(f) do { \
    if (o->f != -1) { \
        func_0202B404(o->f); \
        o->f = -1; \
    } \
} while (0)

void func_ov07_0229E688(Obj0229E688 *o)
{
    FREE(w70);
    FREE(w74);
    func_0204D444(g_022A4880.w1c);
    func_0204D430(g_022A4880.w18);
    sub_0207ac0c();
    sub_0207ac30();
    func_021FD070(0);
    func_021FD070(0x40);
    func_021FD194();
    sub_02061c88();
    sub_02060524();
    sub_022a0378();
    sub_022a0874();
    sub_022a0ad0();
    sub_022a10c4(o);
    BYTE(b5e);
    BYTE(b5f);
    BYTE(b61);
    BYTE(b62);
    BYTE(b60);
    HND(w38);
    HND(w34);
    HND(w30);
    HND(w3c);
    HND(w40);
    HND(w44);
    sub_022a2f28();
    func_ov07_022A30C4();
    func_ov07_022A3298();
    sub_022a32f4();
    func_ov07_022A349C();
    sub_022a3950();
    func_022A3678();
    func_022A36E8();
    sub_0204f4dc();
    sub_022a076c();
}
