/* ov03_02234608: Rakuraku setup for the Wi-Fi setup screen (rakuraku.c of Nintendo's DWC utility): asks an ATERM access point for its
 * keys. Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/rakuraku.c for 0x02234624, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "ov03_util.h"

/* names from dwcutil/atermset.h of pokebw2 */
typedef struct {
    s32 state;
    s32 unk04;
    s32 unk08;
} Ov03AtermState;

typedef struct {
    u8 unk00[0x20];
    s32 authMode; /* 0x20 */
    s32 wepKeyId; /* 0x24 */
    u8 unk28[0xec - 0x28];
} Ov03AtermResult;

/* the ATERM library */
s32 func_ov03_0222B2D8(Ov03AtermResult *result); /* ATERMi_ApConfigGetResult */
s32 func_ov03_0222B330(void); /* ATERMi_ApConfigEnd */
s32 func_ov03_0222B3E8(s32 a0, s32 a1, void (*callback)(const Ov03AtermState *state), void *(*alloc)(u32 size), void (*free)(void *p),
                       s32 a5); /* ATERMi_ApConfigStart */

Ov03AtermState *data_02253A78;

void func_ov03_02234608(void *p);
void *func_ov03_02234614(u32 size);
void func_ov03_02234624(const Ov03AtermState *state);

/* 0x02234750 DWCi_RAKUlInit */
void func_ov03_02234750(void)
{
    data_02253A78 = func_ov03_0224BB24(sizeof(Ov03AtermState), -4);
    if (func_ov03_0222B3E8(15, 0x40, func_ov03_02234624, func_ov03_02234614, func_ov03_02234608, 0x800) != TRUE) {
        sub_02006fdc();
    }
    sub_02004b48(10);
}

/* 0x02234724 DWCi_RAKUlEnd */
void func_ov03_02234724(void)
{
    if (func_ov03_0222B330() != TRUE) {
        sub_02006fdc();
    }
    func_ov03_0224BAD4(&data_02253A78);
}

/* 0x02234668 DWCi_RAKUlGetState: 0 = busy, 3 = done with a key this console can use */
s32 func_ov03_02234668(void)
{
    Ov03AtermResult result;

    switch (data_02253A78->state) {
    case 0:
    case 1:
    case 3:
    case 5:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 6:
        if (func_ov03_0222B2D8(&result) != TRUE) {
            sub_02006fdc();
        }
        if (result.authMode >= 0 && result.authMode <= 3 && result.wepKeyId == 1) {
            return 3;
        }
        return 5;
    case 7:
        return 4;
    }
}

/* 0x0223463C DWCi_RAKUlSetResult */
void func_ov03_0223463C(void)
{
    Ov03AtermResult result;

    if (func_ov03_0222B2D8(&result) != TRUE) {
        sub_02006fdc();
    }
    func_ov03_02244568(&result);
}

/* 0x02234624 cbConfig (public code) */
void func_ov03_02234624(const Ov03AtermState *state)
{
    *data_02253A78 = *state;
}

/* 0x02234614 memAlloc */
void *func_ov03_02234614(u32 size)
{
    return func_ov03_0224BB48(size, 32);
}

/* 0x02234608 memFree */
void func_ov03_02234608(void *p)
{
    func_ov03_0224BA8C(p);
}
