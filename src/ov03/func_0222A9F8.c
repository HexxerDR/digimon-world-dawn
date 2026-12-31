#include "types.h"

// Thumb; fills an output record from a parsed input record (flags table of 12 four-byte entries).
typedef struct {
    u16 mask;
    u8 rate;
    u8 pad;
} RateEnt;

typedef struct {
    u8 pad0[4];
    u8 bssid[6];
    u16 ssidLength;
    u8 ssid[0x20];
    u16 capa;
    u16 basicRate;
    u16 supportRate;
    u16 beacon;
    u8 pad34[2];
    u16 channel;
} InRec;

typedef struct {
    s32 ssidLength;
    u8 ssid[0x20];
    s32 channel;
    u8 pad28[8];
    u8 bssid[6];
    u8 pad36[2];
    s32 nRates;
    u8 rates[0x10];
    s32 beacon;
    s32 mode;
} OutRec;

extern RateEnt data_0225031C[];
extern void func_0200745C(void *a, void *b, s32 n);

s32 func_ov03_0222A9F8(InRec *p, OutRec *out)
{
    s32 i;
    s32 cnt;
    s32 mode;
    RateEnt *t;

    out->ssidLength = p->ssidLength;
    func_0200745C(p->ssid, out->ssid, 0x20);
    out->channel = p->channel;
    func_0200745C(p->bssid, out->bssid, 6);
    cnt = 0;
    for (i = 0, t = data_0225031C; i < 12; i++) {
        if (p->supportRate & t->mask) {
            out->rates[cnt] = t->rate;
            if (p->basicRate & t->mask) {
                out->rates[cnt] |= 0x80;
            }
            cnt++;
        }
        t++;
    }
    out->nRates = cnt;
    out->beacon = p->beacon;
    mode = p->capa & 3;
    if (mode == 1) {
        out->mode = 1;
        return 1;
    }
    if (mode == 2) {
        out->mode = 2;
        return 2;
    }
    out->mode = 0;
    return 0;
}

