#include "types.h"

/* Wi-Fi setup utility (Thumb): packs the four connection settings into the save block (no library template) */
typedef struct {
    u8 pad0[4];
    s32 len;
    char ssid[0x28];
    u8 key[4][0x40];
} ApCfg;

typedef struct {
    u8 pad0[4];
    s32 len;
    char ssid[0x28];
    u8 key[0x40];
} ApCfg2;

typedef struct {
    u8 pad0[8];
    u32 a;
    u32 b;
} Mask;

extern ApCfg data_02251C54;
extern ApCfg data_02251D84;
extern ApCfg2 data_02251EB4;
extern ApCfg2 data_02251F24;
extern Mask data_0225154C;

void sub_02228004(void *, s32, s32);
void sub_02228010(void *, const void *, s32);
s32 sub_02227eb0(const char *);
s32 sub_022294f8(const void *, s32);

s32 func_ov03_0222951C(u8 *p)
{
    u8 *dst = p + 0x117;
    ApCfg *a = &data_02251C54;
    ApCfg *b = &data_02251D84;
    ApCfg2 *c = &data_02251EB4;
    ApCfg2 *d = &data_02251F24;

    if (dst == NULL) {
        return -1;
    }
    *(u16 *)p = data_0225154C.a & data_0225154C.b;
    sub_02228004(dst, 0, 0x154);
    if (*(u16 *)p & 1) {
        sub_02228010(dst, a->key[0], a->len);
        sub_02228010(dst + 6, a->key[1], a->len);
        sub_02228010(dst + 0xc, a->key[2], a->len);
        sub_02228010(dst + 0x12, a->key[3], a->len);
        if (sub_022294f8(a->ssid, sub_02227eb0(a->ssid)) != 0) {
            goto fail;
        }
        sub_02228010(dst + 0x18, a->ssid, sub_02227eb0(a->ssid));
    }
    if (*(u16 *)p & 2) {
        sub_02228010(dst + 0x39, b->key[0], b->len);
        sub_02228010(dst + 0x47, b->key[1], b->len);
        sub_02228010(dst + 0x55, b->key[2], b->len);
        sub_02228010(dst + 0x63, b->key[3], b->len);
        if (sub_022294f8(b->ssid, sub_02227eb0(b->ssid)) != 0) {
            goto fail;
        }
        sub_02228010(dst + 0x71, b->ssid, sub_02227eb0(b->ssid));
    }
    if (*(u16 *)p & 4) {
        if (sub_022294f8(c->key, c->len - 1) != 0) {
            goto fail;
        }
        sub_02228010(dst + 0x92, c->key, c->len);
        if (sub_022294f8(c->ssid, sub_02227eb0(c->ssid)) != 0) {
            goto fail;
        }
        sub_02228010(dst + 0xd2, c->ssid, sub_02227eb0(c->ssid));
    }
    if (*(u16 *)p & 8) {
        if (sub_022294f8(d->key, d->len - 1) != 0) {
            goto fail;
        }
        sub_02228010(dst + 0xf3, d->key, d->len);
        if (sub_022294f8(d->ssid, sub_02227eb0(d->ssid)) != 0) {
            goto fail;
        }
        sub_02228010(dst + 0x133, d->ssid, sub_02227eb0(d->ssid));
    }
    p[0x116] = 0;
    return 0;
fail:
    sub_02228004(dst, 0, 0x154);
    return -1;
}
