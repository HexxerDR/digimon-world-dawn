#include "types.h"
#include "ov00_t.h"

typedef struct Map02204E58 {
    s32 w;
    u32 h;
    u8 bits[1];
} Map02204E58;

typedef struct Sel02204E58 {
    u8 pad[8];
    Map02204E58 *a8;
    Map02204E58 *ac;
} Sel02204E58;

extern Map02204E58 *D_02217624[];
extern Map02204E58 *D_02217644[];
extern Sel02204E58 D_02217614;

s32 func_ov00_02204E58(s32 *pos, s32 *prev, u8 *obj, s32 dir, u8 flag, s32 mode)
{
    u32 fl;
    u16 j;
    u8 *bmA;
    u8 *bmB;
    s32 kind;
    Map02204E58 *e;
    Map02204E58 *sel;
    s32 p;
    u16 w;
    u8 hit;
    s16 dx;
    s16 dy;
    s16 x0;
    s16 y0;
    s16 xe;
    s16 ye;
    u16 i;
    s32 found;
    s32 wrap;
    s32 mask;
    s32 ret;

    kind = 2;
    hit = 0;
    e = flag ? D_02217624[obj[0x29]] : D_02217644[obj[0x29]];
    fl = *(u32 *)(obj + 0x24);
    sel = flag ? D_02217614.ac : D_02217614.a8;
    w = e->w;
    bmB = sel->bits;
    dx = pos[0] - pos[2];
    wrap = dir & 1;
    bmA = e->bits;
    dy = pos[1] - pos[3];
    x0 = pos[0];
    y0 = pos[1];
    if (fl & 0x200) {
        kind = 0;
    } else if (fl & 0x400) {
        kind = 1;
    }

    if (dx < 0 || dy < 0 || x0 > w || y0 > e->h) {
        pos[0] = prev[0];
        pos[1] = prev[1];
        return 0;
    }

    /* left edge, top to bottom */
    p = dy * w + dx;
    for (i = dx; i < x0; i++) {
        mask = 1 << (i & 7);
        found = 0;
        for (j = dy; j < y0; j++) {
            if (kind == 2) {
                if ((bmA[p >> 3] & mask) || (bmB[p >> 3] & mask)) {
                    hit |= 1;
                    found = 1;
                    break;
                }
            } else if (kind == 1) {
                if (bmA[p >> 3] & mask) {
                    hit |= 1;
                    found = 1;
                    break;
                }
            } else {
                if (bmB[p >> 3] & mask) {
                    hit |= 1;
                    found = 1;
                    break;
                }
            }
            p += w;
        }
        if (found) {
            break;
        }
        p = p - (y0 - dy) * w + 1;
    }

    /* left edge, bottom to top */
    y0 = pos[1];
    ye = pos[1] + pos[3] - 1;
    p = ye * w + dx;
    for (i = dx; i < x0; i++) {
        mask = 1 << (i & 7);
        found = 0;
        for (j = ye; j >= y0; j--) {
            if (kind == 2) {
                if ((bmA[p >> 3] & mask) || (bmB[p >> 3] & mask)) {
                    hit |= 2;
                    found = 1;
                    break;
                }
            } else if (kind == 1) {
                if (bmA[p >> 3] & mask) {
                    hit |= 2;
                    found = 1;
                    break;
                }
            } else {
                if (bmB[p >> 3] & mask) {
                    hit |= 2;
                    found = 1;
                    break;
                }
            }
            p -= w;
        }
        if (found) {
            break;
        }
        p = p + (ye + 1 - y0) * w + 1;
    }

    /* right edge, top to bottom */
    dy = pos[1] - pos[3];
    x0 = pos[0];
    xe = pos[0] + pos[2] - 1;
    y0 = pos[1];
    p = dy * w + xe;
    for (i = xe; i >= x0; i--) {
        mask = 1 << (i & 7);
        found = 0;
        for (j = dy; j < y0; j++) {
            if (kind == 2) {
                if ((bmA[p >> 3] & mask) || (bmB[p >> 3] & mask)) {
                    hit |= 4;
                    found = 1;
                    break;
                }
            } else if (kind == 1) {
                if (bmA[p >> 3] & mask) {
                    hit |= 4;
                    found = 1;
                    break;
                }
            } else {
                if (bmB[p >> 3] & mask) {
                    hit |= 4;
                    found = 1;
                    break;
                }
            }
            p += w;
        }
        if (found) {
            break;
        }
        p = p - (y0 - dy) * w - 1;
    }

    /* right edge, bottom to top */
    y0 = pos[1];
    ye = pos[1] + pos[3] - 1;
    p = ye * w + xe;
    for (i = xe; i >= x0; i--) {
        mask = 1 << (i & 7);
        found = 0;
        for (j = ye; j >= y0; j--) {
            if (kind == 2) {
                if ((bmA[p >> 3] & mask) || (bmB[p >> 3] & mask)) {
                    hit |= 8;
                    found = 1;
                    break;
                }
            } else if (kind == 1) {
                if (bmA[p >> 3] & mask) {
                    hit |= 8;
                    found = 1;
                    break;
                }
            } else {
                if (bmB[p >> 3] & mask) {
                    hit |= 8;
                    found = 1;
                    break;
                }
            }
            p -= w;
        }
        if (found) {
            break;
        }
        p = p + (ye + 1 - y0) * w - 1;
    }

    if (mode == 7 && hit != 0) {
        pos[0] = prev[0];
        pos[1] = prev[1];
        return 0;
    }

    switch (hit) {
    case 0:
        return 0;
    case 3:
        pos[0]++;
        return 1;
    case 5:
        pos[1]++;
        return 1;
    case 12:
        pos[0]--;
        return 1;
    case 10:
        pos[1]--;
        return 1;
    case 6:
    case 9:
    case 15:
        pos[0] = prev[0];
        pos[1] = prev[1];
        return 0;
    }

    ret = 0;
    if (hit & 1) {
        if (dir >= 8) {
            if (!wrap) {
                pos[0]++;
            }
            pos[1]++;
        } else if (!wrap) {
            pos[0]++;
        } else {
            pos[1]++;
        }
        ret = 1;
    }
    if (hit & 2) {
        if (dir >= 8) {
            if (!wrap) {
                pos[0]++;
            }
            pos[1]--;
        } else if (!wrap) {
            pos[0]++;
        } else {
            pos[1]--;
        }
        ret = 1;
    }
    if (hit & 4) {
        if (dir >= 8) {
            if (!wrap) {
                pos[0]--;
            }
            pos[1]++;
        } else if (!wrap) {
            pos[0]--;
        } else {
            pos[1]++;
        }
        ret = 1;
    }
    if (hit & 8) {
        if (dir >= 8) {
            if (!wrap) {
                pos[0]--;
            }
            pos[1]--;
        } else if (!wrap) {
            pos[0]--;
        } else {
            pos[1]--;
        }
        ret = 1;
    }
    return ret;
}
