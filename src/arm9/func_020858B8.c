#include "types.h"

typedef struct Hc5Pkt { u16 h[6]; u8 name[0x30]; } Hc5Pkt;

extern s32 (*g_arm9_021F3498)(void);

void sub_02086b44(void *, s32);
s32 sub_02086ab0(void);
void sub_0208ab70(void);
u8 *sub_0208714c(s32 *);
u8 *sub_02085b70(u8 *);
void sub_02087040(s32);
void sub_020075bc(u8 *, void *, s32);
unsigned long long sub_02006490(void);

static inline u16 hc5_swap(u16 x)
{
    return (x >> 8) | (x << 8);
}

s32 func_arm9_020858B8(u8 *name, u32 type, s32 id, void *out, u32 max)
{
    Hc5Pkt pkt;
    u8 *lenp;
    u8 *w;
    u8 *p;
    s32 n;
    u8 ch;
    s32 qd;
    s32 result;
    u32 start;
    u8 *end;
    s32 rdlen;
    s32 t;

    pkt.h[0] = (id >> 8) | (id << 8);
    if (type != 0x20) {
        pkt.h[1] = 1;
    } else {
        pkt.h[1] = 0x1001;
    }
    pkt.h[2] = 0x100;
    pkt.h[3] = 0;
    pkt.h[4] = 0;
    pkt.h[5] = 0;
    n = 0;
    lenp = pkt.name;
    w = lenp + 1;
    ch = *name++;
    while (ch != 0) {
        if (ch != '.') {
            if (w - (u8 *)&pkt >= 0x3c) {
                return -1;
            }
            *w++ = ch;
            n++;
        } else {
            *lenp = n;
            lenp = w;
            n = 0;
            w++;
        }
        ch = *name++;
    }
    *lenp = n;
    *w = 0;
    w[1] = type >> 8;
    w[2] = type;
    w[3] = 0;
    w[4] = 1;
    sub_02086b44(&pkt, (w + 5) - (u8 *)&pkt);
    result = 0;
    start = (u32)(sub_02006490() >> 16);
    while (g_arm9_021F3498() != 0 && result == 0 && (s32)((u32)(sub_02006490() >> 16) - start) < 15) {
        if (sub_02086ab0() == 0) {
            sub_0208ab70();
            continue;
        }
        p = sub_0208714c(&n);
        if ((u32)n > 0xc && id == hc5_swap(*(u16 *)p)) {
            t = p[3] & 0xf;
            if (t == 3) {
                result = -1;
            } else if (t == 0) {
                end = p + n;
                qd = (u16)((p[4] << 8) | p[5]);
                p += 12;
                while (qd-- != 0) {
                    p = sub_02085b70(p) + 4;
                }
                while (p < end) {
                    p = sub_02085b70(p);
                    rdlen = (u16)((p[8] << 8) | p[9]);
                    if (type == (u16)((p[0] << 8) | p[1])) {
                        if (type != 0xc) {
                            u8 *b = p + 8 + rdlen;
                            u8 *a = p + 6 + rdlen;
                            u32 hi = (u16)((a[0] << 8) | a[1]);
                            u32 lo = (u16)((b[0] << 8) | b[1]);
                            result = (hi << 16) | lo;
                        } else {
                            if (rdlen <= max) {
                                sub_020075bc(p + 10, out, rdlen);
                                result = 1;
                            } else {
                                result = 2;
                            }
                        }
                        break;
                    }
                    p += rdlen + 10;
                }
            }
        }
        sub_02087040(n);
    }
    return result;
}
