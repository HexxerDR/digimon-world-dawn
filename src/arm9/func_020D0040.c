#include "types.h"

typedef struct Out {
    s16 pad0;
    s16 x;
    s16 pad4;
    s16 y;
    u8 pad8[0x34];
    s16 fracZ;
    s16 intZ;
    s16 fracW;
    s16 intW;
} Out;

typedef struct Track {
    long w0;
    s16 xTgt;
    s16 yTgt;
    s16 xState;
    s16 yState;
    s16 xCnt;
    s16 yCnt;
    s16 zCur;
    s16 wCur;
    s16 zTgt;
    s16 wTgt;
    s16 zState;
    s16 wState;
    s16 rx;
    s16 ry;
} Track;

typedef struct Head {
    u8 en : 1;
    u8 mode : 1;
    u8 pad0 : 6;
    u8 pad1[7];
    Track *tracks;
    long count;
} Head;

Out *sub_0207c338(long);
Out *sub_0207c2f4(long);
long sub_020d10e8(long, long);
void sub_020d0f9c(long, long, s16, s16);
long sub_020cc948(long, long);

static inline Out *GetTrackOut(Head *p, const long i)
{
    return p->mode == 1 ? sub_0207c338(p->tracks[i].w0) : sub_0207c2f4(p->tracks[i].w0);
}

static inline BOOL IsWaitingX(Head *p, const long i)
{
    return p->tracks[i].xCnt > 0;
}

static inline BOOL IsWaitingY(Head *p, const long i)
{
    return p->tracks[i].yCnt > 0;
}

void func_arm9_020D0040(Head *p)
{
    long step;
    Out *o;
    long i;

    if (!p->en) {
        return;
    }
    for (i = 0; i < p->count; i++) {
        o = GetTrackOut(p, i);
        if (p->tracks[i].rx >= 0 && sub_020d10e8(p->mode == 1 ? 0 : 1, p->tracks[i].w0) == 1) {
            sub_020d0f9c(p->mode == 1 ? 0 : 1, p->tracks[i].w0, p->tracks[i].rx, p->tracks[i].ry);
            p->tracks[i].rx = -1;
            p->tracks[i].ry = -1;
        }
        step = 0;

        if (p->tracks[i].xState >= 0 && p->tracks[i].xState < 8) {
            if (IsWaitingX(p, i)) {
                p->tracks[i].xCnt--;
            } else {
                long x = o->x;

                p->tracks[i].xCnt = 0;
                switch (p->tracks[i].xState) {
                case 1:
                    x = (s16)((o->x + p->tracks[i].xTgt) / 2);
                    break;
                case 0:
                    x = p->tracks[i].xTgt;
                    break;
                case 7:
                    step += 16;
                case 6:
                    step += 8;
                case 5:
                    step += 4;
                case 4:
                    step += 2;
                case 3:
                    step += 1;
                case 2:
                    step += 1;
                    x = p->tracks[i].xTgt;
                    if (p->tracks[i].xTgt - o->x > 0) {
                        if (p->tracks[i].xTgt - o->x > step) {
                            x = o->x + step;
                        }
                    } else {
                        if (-(p->tracks[i].xTgt - o->x) > step) {
                            x = o->x - step;
                        }
                    }
                    break;
                }
                o->x = x;
                if (sub_020cc948(o->x, p->tracks[i].xTgt)) {
                    o->x = p->tracks[i].xTgt;
                    p->tracks[i].xState = -1;
                }
            }
        }

        if (p->tracks[i].yState >= 0 && p->tracks[i].yState < 8) {
            if (IsWaitingY(p, i)) {
                p->tracks[i].yCnt--;
            } else {
                long y = o->y;

                p->tracks[i].yCnt = 0;
                switch (p->tracks[i].yState) {
                case 1:
                    y = (s16)((o->y + p->tracks[i].yTgt) / 2);
                    break;
                case 0:
                    y = p->tracks[i].yTgt;
                    break;
                case 7:
                    step += 16;
                case 6:
                    step += 8;
                case 5:
                    step += 4;
                case 4:
                    step += 2;
                case 3:
                    step += 1;
                case 2:
                    step += 1;
                    y = p->tracks[i].yTgt;
                    if (p->tracks[i].yTgt - o->y > 0) {
                        if (p->tracks[i].yTgt - o->y > step) {
                            y = o->y + step;
                        }
                    } else {
                        if (-(p->tracks[i].yTgt - o->y) > step) {
                            y = o->y - step;
                        }
                    }
                    break;
                }
                o->y = y;
                if (sub_020cc948(o->y, p->tracks[i].yTgt)) {
                    o->y = p->tracks[i].yTgt;
                    p->tracks[i].yState = -1;
                }
            }
        }

        if (p->tracks[i].zState >= 0 && p->tracks[i].zState < 8) {
            long z = p->tracks[i].zCur;

            switch (p->tracks[i].zState) {
            case 1:
                z = (p->tracks[i].zCur + p->tracks[i].zTgt) / 2;
                break;
            case 0:
                z = p->tracks[i].zTgt;
                break;
            case 7:
                step += 16;
            case 6:
                step += 8;
            case 5:
                step += 4;
            case 4:
                step += 2;
            case 3:
                step += 1;
            case 2:
                step += 1;
                z = p->tracks[i].zTgt;
                if (p->tracks[i].zTgt - p->tracks[i].zCur > 0) {
                    if (p->tracks[i].zTgt - p->tracks[i].zCur > step) {
                        z = step + p->tracks[i].zCur;
                    }
                } else {
                    if (-(p->tracks[i].zTgt - p->tracks[i].zCur) > step) {
                        z = p->tracks[i].zCur - step;
                    }
                }
                break;
            }
            p->tracks[i].zCur = z;
            if (z == 100) {
                o->intZ = 1;
                o->fracZ = 0;
            } else if (z == 0) {
                o->intZ = 0;
                o->fracZ = 0;
            } else {
                o->intZ = z / 100;
                o->fracZ = ((z % 100) << 16) / 100;
            }
            if (p->tracks[i].zCur == p->tracks[i].xTgt) {
                p->tracks[i].xState = -1;
            }
        }

        if (p->tracks[i].wState >= 0 && p->tracks[i].wState < 8) {
            long w = p->tracks[i].wCur;

            switch (p->tracks[i].wState) {
            case 1:
                w = (p->tracks[i].wCur + p->tracks[i].wTgt) / 2;
                break;
            case 0:
                w = p->tracks[i].wTgt;
                break;
            case 7:
                step += 16;
            case 6:
                step += 8;
            case 5:
                step += 4;
            case 4:
                step += 2;
            case 3:
                step += 1;
            case 2:
                step += 1;
                w = p->tracks[i].wTgt;
                if (p->tracks[i].wTgt - p->tracks[i].wCur > 0) {
                    if (p->tracks[i].wTgt - p->tracks[i].wCur > step) {
                        w = step + p->tracks[i].wCur;
                    }
                } else {
                    if (-(p->tracks[i].wTgt - p->tracks[i].wCur) > step) {
                        w = p->tracks[i].wCur - step;
                    }
                }
                break;
            }
            p->tracks[i].wCur = w;
            if (w == 100) {
                o->intW = 1;
                o->fracW = 0;
            } else if (w == 0) {
                o->intW = 0;
                o->fracW = 0;
            } else {
                o->intW = w / 100;
                o->fracW = ((w % 100) << 16) / 100;
            }
            if (p->tracks[i].wCur == p->tracks[i].yTgt) {
                p->tracks[i].yState = -1;
            }
        }
    }
}

