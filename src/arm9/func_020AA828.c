#include "types.h"

/* GameSpy qr2_parse_queryA (NitroDWC gs/qr2/qr2.c) */

typedef struct { u8 b[2]; } B2;

typedef struct QRec020AA828 {
    s32 hbsock;
    u8 pad4[0x84 - 4];
    s8 instance_key[4];
    u8 pad88[0x9c - 0x88];
    void (*adderror_callback)(s32, u8 *, s32);
    u8 padA0[0xa8 - 0xa0];
    s32 pa_callback;
    u8 padAC[0xb8 - 0xac];
    s32 listed_state;
    u8 padBC[0xd4 - 0xbc];
    void (*cdkeyprocess)(u8 *, s32, s32);
    u8 padD8[0x10c - 0xd8];
    s32 udata;
} QRec020AA828;

extern QRec020AA828 *g_arm9_0212AA5C;

void sub_020aad28(QRec020AA828 *, u8 *);
s32 sub_020b1590(s32, u8 *, s32, s32, s32, s32);
void sub_020ab44c(u8 *, s32, u8 *);
void sub_020aaf70(QRec020AA828 *, u8 *, u8 *, s32);
void sub_020ab2f0(QRec020AA828 *, u8 *);
void sub_020ab3ac(QRec020AA828 *, u8 *, u8 *, s32);
void func_arm9_0201A0E8(u8 *, u8 *, s32);
s32 sub_020aab8c(QRec020AA828 *, s32);
void sub_020aabfc(QRec020AA828 *, u8 *, s32);

void func_arm9_020AA828(QRec020AA828 *self, u8 *p, s32 len, s32 user)
{
    s32 i;
    struct {
        u8 buf[0x800];
        s32 cnt;
    } L;
    s32 t;
    u8 *q;
    u8 *d;
    u8 *tp;
    u8 *o;
    s32 c;

    L.cnt = 0;
    if (self == 0) {
        self = g_arm9_0212AA5C;
    }
    c = *(s8 *)p;
    if (c == 0x3b) {
        if (self->cdkeyprocess == 0) {
            return;
        }
        self->cdkeyprocess(p, len, user);
        return;
    }
    if (c == 0x5c) {
        sub_020aad28(self, L.buf);
        sub_020b1590(self->hbsock, L.buf, L.cnt, 0, user, 8);
        return;
    }
    if (len < 7) {
        return;
    }
    if ((u8)c != 0xfe) {
        return;
    }
    if (p[1] != 0xfd) {
        return;
    }
    if (self->listed_state > 0) {
        self->listed_state = 0;
    }
    t = *(s8 *)(p + 2);
    q = p + 3;
    d = p + 7;
    len -= 7;
    sub_020ab44c(L.buf, t, q);
    switch (t) {
    case 0:
        sub_020aaf70(self, L.buf, d, len);
        break;
    case 1:
        if (len >= 0xd && self->pa_callback != 0) {
            sub_020ab2f0(self, d + len - 0xd);
        }
        sub_020ab3ac(self, L.buf, d, len);
        break;
    case 2:
        if (len > 0x20) {
            len = 0x20;
        }
        L.buf[0] = 5;
        func_arm9_0201A0E8(L.buf + L.cnt, d, len);
        L.cnt += len;
        break;
    case 4:
        if (self->listed_state == -1) {
            return;
        }
        for (i = 0; i < 4; i++) {
            if ((s8)q[i] != self->instance_key[i]) {
                return;
            }
        }
        if (len < 2) {
            return;
        }
        self->listed_state = -1;
        self->adderror_callback(*(s8 *)d, d + 1, self->udata);
        return;
    case 6:
        for (i = 0; i < 4; i++) {
            if ((s8)q[i] != self->instance_key[i]) {
                return;
            }
        }
        if (len < 4) {
            return;
        }
        L.buf[0] = 7;
        o = L.buf + L.cnt;
        *(B2 *)o = *(B2 *)d;
        *(B2 *)(o + 2) = *(B2 *)(d + 2);
        L.cnt += 4;
        tp = (u8 *)&i;
        *(B2 *)tp = *(B2 *)d;
        *(B2 *)(tp + 2) = *(B2 *)(d + 2);
        if (sub_020aab8c(self, i) == 0) {
            sub_020aabfc(self, d + 4, len - 4);
        }
        break;
    case 3:
    case 5:
    case 7:
    case 8:
    default:
        return;
    }
    sub_020b1590(self->hbsock, L.buf, L.cnt, 0, user, 8);
}
