/* rakuraku.c (ov03, 0x02234608): Rakuraku setup for the Wi-Fi setup screen (rakuraku.c of Nintendo's DWC utility): asks an ATERM access point for its
 * keys. Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/rakuraku.c for 0x02234624, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

/* names from dwcutil/atermset.h of pokebw2 */
typedef struct {
    s32 state;
    s32 timeout;
    s32 result;
} Ov03AtermState;

typedef struct {
    u8 ssid[0x20];
    s32 authMode; /* 0x20 */
    s32 wepKeyId; /* 0x24 */
    u8 keys[0xec - 0x28];
} Ov03AtermResult;

/* the ATERM library */
s32 ATERMi_ApConfigGetResult(Ov03AtermResult *result); /* ATERMi_ApConfigGetResult */
s32 ATERMi_ApConfigEnd(void); /* ATERMi_ApConfigEnd */
s32 ATERMi_ApConfigStart(s32 a0, s32 a1, void (*callback)(const Ov03AtermState *state), void *(*alloc)(u32 size), void (*free)(void *p),
                       s32 a5); /* ATERMi_ApConfigStart */

/* 0x02253A78 */
Ov03AtermState *State;

void memFree(void *p);
void *memAlloc(u32 size);
void cbConfig(const Ov03AtermState *state);

/* 0x02234750 DWCi_RAKUlInit */
void DWCi_RAKUlInit(void)
{
    State = DWCi_HEAPlAllocEx(sizeof(Ov03AtermState), -4);
    if (ATERMi_ApConfigStart(15, 0x40, cbConfig, memAlloc, memFree, 0x800) != TRUE) {
        OS_Terminate();
    }
    OS_Sleep(10);
}

/* 0x02234724 DWCi_RAKUlEnd */
void DWCi_RAKUlEnd(void)
{
    if (ATERMi_ApConfigEnd() != TRUE) {
        OS_Terminate();
    }
    DWCi_HEAPlFree_(&State);
}

/* 0x02234668 DWCi_RAKUlGetState: 0 = busy, 3 = done with a key this console can use */
s32 DWCi_RAKUlGetState(void)
{
    Ov03AtermResult result;

    switch (State->state) {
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
        if (ATERMi_ApConfigGetResult(&result) != TRUE) {
            OS_Terminate();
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
void DWCi_RAKUlSetResult(void)
{
    Ov03AtermResult result;

    if (ATERMi_ApConfigGetResult(&result) != TRUE) {
        OS_Terminate();
    }
    DWCi_SETTINGlSetRaku(&result);
}

/* 0x02234624 cbConfig (public code) */
void cbConfig(const Ov03AtermState *state)
{
    *State = *state;
}

/* 0x02234614 memAlloc */
void *memAlloc(u32 size)
{
    return DWCi_HEAPlAlloc(size, 32);
}

/* 0x02234608 memFree */
void memFree(void *p)
{
    DWCi_HEAPlFree2(p);
}
