#include "types.h"

typedef struct { u8 x0, x1, y0, y1; } Box02289014;

typedef struct {
    s32 id;
    s32 name;
    s32 w8;
} Entry02289014;

typedef struct {
    u8 pad0[0x1c];
    s32 state;      /* 0x1c */
    s32 result;     /* 0x20 */
    s32 phase;      /* 0x24 */
    u8 pad28[4];
    s32 *w2c;       /* 0x2c */
    s32 w30;        /* 0x30 */
    s32 mode;       /* 0x34 */
    u8 pad38[4];
    s32 sprites;    /* 0x3c handle */
    s16 cursor;     /* 0x40 */
    s16 top;        /* 0x42 */
    s16 row;        /* 0x44 */
    u8 pad46[2];
    Entry02289014 *entries; /* 0x48 */
    s32 count;      /* 0x4c */
} S02289014;

extern Box02289014 g_02297ddc;
extern S02289014 *sub_02288cd8(void);
extern void sub_020cfd94(s32 a, s32 b);
extern void sub_020cfd04(s32 a, s32 b);
extern u16 sub_0208113c(void);
extern u16 sub_0208118c(void);
extern u16 sub_0208119c(void);
extern u16 sub_0208114c(void);
extern u16 sub_02080abc(void);
extern u16 sub_02080aec(void);
extern s32 sub_020ccd2c(Box02289014 box, s32 count, s32 x, s32 y);
extern s32 sub_020cfb40(s32 idx, s32 start, s32 a, s32 b);
extern s32 sub_020ccbdc(u32 a, s32 b);
extern void sub_0204bfa4(u16 a);
extern void sub_020cfc44(s32 a, s32 b, s32 c, s32 d);
extern void sub_020cfec4(s32 a, s32 b, s32 c, s32 d);
extern void sub_02289bf8(S02289014 *o);
extern s32 sub_020cd588(s32 *p);
extern s32 sub_020cd50c(s32 *p);
extern void sub_020cd4e4(s32 *p, s32 v);
extern void sub_0203db84(s32 a, s32 b);
extern void sub_0202c1a8(s32 a, s32 b, s32 c, s32 d, s32 e, u16 f);
extern s32 sub_0202cbc4(void);
extern u32 sub_0202cbf8(void);
extern void sub_0202cb34(void);
extern s32 sub_02288ddc(void);
extern u8 sub_020d2db4(void);
extern void sub_0204becc(s32 a);

void func_ov06_02289014(void)
{
    S02289014 *o = sub_02288cd8();
    u32 act = 0;

    o->result = 0;
    if (o->phase != 1) {
        return;
    }

    if (o->count <= 6) {
        sub_020cfd94(o->sprites, 6);
    } else {
        sub_020cfd04(o->sprites, 6);
    }

    switch (o->state) {
    case 0: {
        s32 oldCursor;
        s32 oldRow;
        s32 oldTop;

        if (o->count == 0) {
            o->state = 7;
            return;
        }
        oldCursor = o->cursor;
        if (sub_0208113c() != 0) {
            u32 x = sub_0208118c();
            u32 y = sub_0208119c();
            s32 hit = sub_020ccd2c(g_02297ddc, 6, x, y);

            if (o->count < 6 && hit >= o->count) {
                hit = -1;
            }
            if (sub_0208114c() != 0) {
                switch (sub_020cfb40(o->sprites, -1, x, y)) {
                case 1:
                    act |= 2;
                    break;
                case 4:
                    if (o->top > 0) {
                        o->top--;
                        act |= 0x200;
                        o->cursor--;
                    }
                    break;
                case 5:
                    if (o->top < o->count - 6) {
                        o->top++;
                        act |= 0x200;
                        o->cursor++;
                    }
                    break;
                case -1:
                    if (o->cursor == o->top + hit) {
                        act |= 1;
                    }
                    break;
                }
            }
            if (act == 0 && hit >= 0) {
                act |= 0x100;
                o->cursor = o->top + hit;
            }
            if (act == 0 && o->count > 6 && x >= 0xe8 && x <= 0xf8 && y >= 0x20 && y <= 0x90) {
                float step = 96.0f / (o->count - 6);
                s16 top = (s32)((s32)(y - 0x28) / step);
                s32 row;

                if (top < 0) {
                    top = 0;
                }
                if (top > o->count - 6) {
                    top = o->count - 6;
                }
                act |= 0x200;
                row = o->cursor - o->top;
                o->top = top;
                o->cursor = top + row;
            }
        } else {
            if (sub_02080abc() & 1) {
                act |= 1;
            } else if (sub_02080abc() & 2) {
                act |= 2;
            } else if (sub_020ccbdc(0x40, o->cursor == 0) != 0) {
                act |= 8;
            } else if (sub_020ccbdc(0x80, o->cursor == o->count - 1) != 0) {
                act |= 0x10;
            } else if (sub_02080aec() & 0x20) {
                act |= 0x20;
            } else if (sub_02080aec() & 0x10) {
                act |= 0x40;
            }
        }

        if (act & 2) {
            sub_0204bfa4(3);
            o->result = 2;
            return;
        }
        if (act & 1) {
            sub_020cfc44(o->sprites, 2, 1, 1);
            sub_020cfc44(o->sprites, 3, 3, 1);
            sub_020cfd94(o->sprites, 1);
            o->state = 1;
            return;
        }
        if (act != 0) {
            oldRow = o->row;
            oldTop = o->top;
            if (act & 8) {
                o->cursor = (o->cursor + o->count - 1) % o->count;
            } else if (act & 0x10) {
                o->cursor = (o->cursor + o->count + 1) % o->count;
            } else if (act & 0x20) {
                if (o->count <= 6) {
                    if (o->cursor != 0) {
                        o->cursor = 0;
                    }
                } else {
                    s32 row = o->cursor - oldTop;

                    if (oldTop == 0) {
                        row = 0;
                    } else {
                        o->top = oldTop - 6;
                        if (o->top < 0) {
                            o->top = 0;
                        }
                    }
                    o->cursor = o->top + row;
                }
            } else if (act & 0x40) {
                if (o->count <= 6) {
                    if (o->cursor != o->count - 1) {
                        o->cursor = o->count - 1;
                    }
                } else {
                    s32 row = o->cursor - oldTop;

                    if (oldTop == o->count - 6) {
                        row = 5;
                    } else {
                        o->top = oldTop + 6;
                        if (o->top >= o->count - 6) {
                            o->top = o->count - 6;
                        }
                    }
                    o->cursor = o->top + row;
                }
            }

            if (o->cursor < o->top || o->cursor >= o->top + 6) {
                if (o->cursor < o->top) {
                    o->top = o->cursor;
                } else if (o->cursor >= o->top + 6) {
                    o->top = o->cursor - 5;
                }
            }
            if (o->cursor < o->top || o->cursor >= o->top + 6) {
                if (o->cursor < o->top) {
                    o->row = 0;
                } else if (o->cursor >= o->top + 6) {
                    o->row = 5;
                }
            } else {
                o->row = o->cursor - o->top;
            }

            if (oldRow != o->row) {
                sub_020cfec4(o->sprites, 2, o->row * 16 + 0x28, 1);
                sub_020cfec4(o->sprites, 3, o->row * 16 + 0x28, 1);
            }
            if (oldTop != o->top || (act & 0x200)) {
                sub_02289bf8(o);
            }
            if (o->count > 6) {
                sub_020cfec4(o->sprites, 6, (s32)(96.0f * o->top / (o->count - 6)) + 0x20, 1);
            }
            if (oldRow != o->row || oldCursor != o->cursor) {
                sub_0204bfa4(0);
            }
        }

        if (o->top == 0) {
            sub_020cfd94(o->sprites, 4);
        } else {
            sub_020cfd04(o->sprites, 4);
        }
        if (o->top >= o->count - 6) {
            sub_020cfd94(o->sprites, 5);
        } else {
            sub_020cfd04(o->sprites, 5);
        }
        break;
    }

    case 1: {
        s32 msg;
        s32 id = o->entries[o->cursor].id;
        s32 name = o->entries[o->cursor].name;
        u16 flags = 0;

        if (o->mode == 0) {
            if (id == sub_020cd588(o->w2c)) {
                msg = 0x154;
                sub_0204bfa4(4);
                flags |= 2;
            } else {
                msg = 0x159;
                sub_0203db84(flags, name);
                sub_0204bfa4(1);
            }
        } else if (id == 0) {
            msg = 0x157;
            sub_0204bfa4(1);
        } else if (id == sub_020cd50c(o->w2c)) {
            msg = 0x153;
            sub_0204bfa4(4);
            flags |= 2;
        } else {
            msg = 0x155;
            sub_0203db84(flags, name);
            sub_0204bfa4(1);
        }
        sub_0202c1a8(msg, 1, 0, 0xc, 7, flags);
        if (flags & 2) {
            o->state = 3;
        } else {
            o->state = 2;
        }
        break;
    }

    case 2: {
        s32 answer = sub_0202cbc4();

        if (sub_0202cbf8() == 0) {
            if (sub_02080abc() & 2) {
                sub_0204bfa4(3);
                answer = 1;
            }
        }
        if (answer < 0) {
            return;
        }
        sub_0202cb34();
        if (answer != 0) {
            o->state = 4;
            return;
        }
        if (o->mode == 0) {
            sub_0202c1a8(0x15a, 1, 0, 0xc, 7, 2);
        } else {
            sub_020cd4e4(o->w2c, sub_02288ddc());
            sub_020cd50c(o->w2c);
            sub_0204becc(sub_020d2db4());
            if (o->entries[o->cursor].id == 0) {
                sub_0202c1a8(0x158, 1, 0, 0xc, 7, 2);
            } else {
                sub_0202c1a8(0x156, 1, 0, 0xc, 7, 2);
            }
        }
        o->state = 5;
        break;
    }

    case 3:
        if (sub_0202cbc4() < 0) {
            return;
        }
        sub_0202cb34();
        o->state = 4;
        break;

    case 4:
        sub_020cfc44(o->sprites, 2, 0, -1);
        sub_020cfc44(o->sprites, 3, 2, -1);
        sub_020cfd04(o->sprites, 1);
        o->state = 0;
        break;

    case 5:
        if (sub_0202cbc4() < 0) {
            return;
        }
        sub_0202cb34();
        o->result = 1;
        o->state = 9;
        break;

    case 7:
        sub_0204bfa4(4);
        if (o->mode == 0) {
            sub_0202c1a8(0x152, 1, 0, 0xc, 7, 2);
        } else {
            sub_0202c1a8(0x151, 1, 0, 0xc, 7, 2);
        }
        o->state = 8;
        break;

    case 8:
        if (sub_0202cbc4() < 0) {
            return;
        }
        sub_0202cb34();
        o->result = 2;
        o->state = 9;
        break;
    }
}




