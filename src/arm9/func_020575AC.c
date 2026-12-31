#include "types.h"

typedef struct {
    u16 a, b, c, d;
} Ent;

typedef struct {
    u8 pad0[0x1c];
    u8 f1c;
    u8 state;
    u8 pad1e[3];
    u8 mode;
    u8 x22;
    u8 x23;
    u8 pad24[5];
    u8 f29;
    u8 len;
    u8 cur;
    u8 max;
    u8 col;
    u8 row;
    u8 pad2f;
    u16 id30;
    u16 id32;
    u16 id34;
    u16 id36;
    u16 id38;
    u16 id3a;
    u16 id3c;
    u16 id3e;
    u16 key[12];
    u16 *buf;
} NameEntry;

extern Ent g_arm9_0211F680[];
extern Ent g_arm9_0211F6E8[];
extern Ent g_arm9_0211F750[];
extern Ent g_arm9_0211F7B8[];
extern Ent g_arm9_0211F620[];
extern Ent g_arm9_0211F570[];
extern Ent g_arm9_0211F5C8[];
extern u16 g_arm9_0211F820[];
extern u16 g_arm9_0211F540[];

extern u16 func_arm9_02055D70(Ent *, s32);
extern void sub_020590cc(s32, u16);
extern void sub_02059074(s32, u8);
extern u32 sub_02080abc(void);
extern u32 sub_02080aec(void);
extern void sub_0203db5c(void);
extern void sub_0203DB84(s16, u16 *);
extern s32 sub_020588e8(void);
extern u8 *func_arm9_02032AE4(s32);
extern u16 *sub_0203d720(s16);
extern void sub_0202c1a8(s32, s32, s32, s32, s32, u16);
extern void sub_0204bfa4(s32);
extern s32 func_arm9_020584DC(NameEntry *);
extern s32 func_arm9_0202EAFC(s32);
extern void func_arm9_0202EA00(s32);
extern void sub_02056ef0(NameEntry *);
extern void sub_02058f3c(s32, s32, s32);
extern void sub_02058eb8(s32);
extern void func_02058F10(s32);

void func_arm9_020575AC(NameEntry *o)
{
    s32 act;
    u8 old2d;
    u8 old2e;
    u8 old2b;
    s32 sel;
    s32 touched;
    u16 r;
    s32 hi;
    s32 lo;
    s32 i;

    old2d = o->col;
    old2e = o->row;
    act = 0;
    old2b = o->cur;
    sel = 0;
    touched = 0;

    r = func_arm9_02055D70(g_arm9_0211F680, 13);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3 || hi >= 10) {
            act = 1;
            o->col = hi;
            o->row = 0;
            touched = 1;
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3 || lo >= 10) {
                o->col = lo;
                o->row = 0;
                touched = 1;
            }
        }
    }

    r = func_arm9_02055D70(g_arm9_0211F6E8, 13);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3 || hi >= 10) {
            act = 1;
            o->col = hi;
            o->row = 1;
            touched = 1;
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3 || lo >= 10) {
                o->col = lo;
                o->row = 1;
                touched = 1;
            }
        }
    }

    r = func_arm9_02055D70(g_arm9_0211F750, 13);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3 || hi >= 10) {
            act = 1;
            o->col = hi;
            o->row = 2;
            touched = 1;
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3 || lo >= 10) {
                o->col = lo;
                o->row = 2;
                touched = 1;
            }
        }
    }

    r = func_arm9_02055D70(g_arm9_0211F7B8, 13);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3 || hi >= 10) {
            act = 1;
            o->col = hi;
            o->row = 3;
            touched = 1;
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3 || lo >= 10) {
                o->col = lo;
                o->row = 3;
                touched = 1;
            }
        }
    }

    r = func_arm9_02055D70(g_arm9_0211F620, 12);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3 || hi >= 10) {
            o->col = hi;
            o->row = 4;
            if (o->col == 10) {
                sel = 1;
            } else if (o->col == 11) {
                sel = 2;
            } else {
                act = 1;
            }
            touched = 1;
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3 || lo >= 10) {
                o->col = lo;
                o->row = 4;
                touched = 1;
            }
        }
    }

    r = func_arm9_02055D70(g_arm9_0211F570, 11);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3 || hi >= 10) {
            o->col = hi;
            o->row = 5;
            if (o->col == 10) {
                act = 2;
            } else {
                act = 1;
            }
            touched = 1;
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3 || lo >= 10) {
                o->col = lo;
                o->row = 5;
                touched = 1;
            }
        }
    }

    r = func_arm9_02055D70(g_arm9_0211F5C8, 11);
    hi = r >> 8;
    if (hi != 0xff) {
        if (o->mode <= 3) {
            if (o->mode <= 3 || hi >= 10) {
                o->col = hi;
                o->row = 6;
                if (o->col == 10) {
                    old2d = 10;
                    o->col = 10;
                    o->row = 6;
                }
            }
            old2e = 5;
            sub_020590cc(o->id36, 0);
            sub_020590cc(o->id38, 2);
            act = 1;
            touched = 1;
        } else {
            if (o->mode > 3) {
                old2d = 10;
                o->col = 10;
                o->row = 6;
                old2e = 5;
                sub_020590cc(o->id36, 0);
                sub_020590cc(o->id38, 2);
                act = 1;
                touched = 1;
            } else {
                if (o->mode <= 3 || (r & 0xff) >= 10) {
                    o->col = r;
                    o->row = 6;
                    touched = 1;
                    if (o->col == 10) {
                        old2d = 10;
                        o->col = 10;
                        o->row = 6;
                        old2e = 5;
                        sub_020590cc(o->id36, 0);
                        sub_020590cc(o->id38, 2);
                        act = touched;
                    }
                }
            }
        }
    } else {
        lo = r & 0xff;
        if (lo != 0xff) {
            if (o->mode <= 3) {
                if (o->mode <= 3 || lo >= 10) {
                    o->col = lo;
                    o->row = 6;
                }
                if (hi == 10) {
                    o->col = 10;
                    o->row = 6;
                }
                touched = 1;
            } else {
                if (o->mode <= 3 || lo >= 10) {
                    o->col = lo;
                    o->row = 6;
                }
                if (hi == 10) {
                    o->col = 10;
                    o->row = 6;
                }
                touched = 1;
            }
        }
    }

    if (touched) {
        if (!(o->col == 10 && o->row == 4)) {
            sub_020590cc(o->id32, 0);
        }
        if (!(o->col == 11 && o->row == 4)) {
            sub_020590cc(o->id34, 2);
        }
    }

    if (act == 0 && o->col == old2d && o->row == old2e) {
        if (sub_02080abc() & 1) {
            if (o->col == 10 && o->row == 5) {
                act = 2;
            } else if (o->col == 10 && o->row == 4) {
                sel = 1;
            } else if (o->col == 11 && o->row == 4) {
                sel = 2;
            } else {
                act = 1;
            }
        } else if (sub_02080abc() & 2) {
            act = 2;
        } else if (sub_02080aec() & 0x40) {
            if (o->row != 0) {
                o->row--;
            }
        } else if (sub_02080aec() & 0x80) {
            if (o->row < 6) {
                if (o->row == 4) {
                    if (o->col == 11) {
                        o->col = 10;
                    }
                } else if (o->row == 3 && o->col == 12) {
                    o->col = 11;
                }
                o->row++;
            }
        } else if (sub_02080aec() & 0x20) {
            if (o->mode <= 3) {
                if (o->col != 0) {
                    o->col--;
                }
            } else if (o->row < 7) {
                if (o->col > 10) {
                    o->col--;
                }
            }
        } else if (sub_02080aec() & 0x10) {
            if (o->mode <= 3) {
                if (o->row <= 3) {
                    if (o->col < 12) {
                        o->col++;
                    }
                } else if (o->row == 4) {
                    if (o->col < 11) {
                        o->col++;
                    }
                } else if (o->row >= 5) {
                    if (o->col < 10) {
                        o->col++;
                    }
                }
            } else {
                if (o->row == 4) {
                    if (o->col == 10) {
                        o->col++;
                    }
                } else if (o->row < 4) {
                    if (o->col < 12) {
                        o->col++;
                    }
                }
            }
        }

        if ((sub_02080abc() & 0x200) || sel == 1) {
            if (o->cur != 0) {
                o->cur--;
            }
        }
        if ((sub_02080abc() & 0x100) || sel == 2) {
            if (o->cur < o->max - 1 && o->cur < o->len) {
                o->cur++;
            }
        }
        if (sub_02080abc() & 8) {
            old2d = 10;
            o->col = 10;
            o->row = 6;
            old2e = 5;
            if (o->f29 == 0) {
                sub_020590cc(o->id3a, 10);
            } else {
                sub_020590cc(o->id3a, 4);
            }
            if (o->f29 == 1) {
                sub_020590cc(o->id3c, 11);
            } else {
                sub_020590cc(o->id3c, 6);
            }
            if (o->f29 == 2) {
                sub_020590cc(o->id3e, 12);
            } else {
                sub_020590cc(o->id3e, 8);
            }
            sub_020590cc(o->id32, 0);
            sub_020590cc(o->id34, 2);
        }
    }

    if (act == 1) {
        if (o->row == 6 && o->col == 10) {
            u16 flag;
            u8 cnt;
            s32 len;
            s32 msg;

            if (o->f1c & 1) {
                flag = 0;
            } else {
                flag = 4;
            }
            cnt = 0;
            len = o->len;
            for (i = 0; i < len; i++) {
                if (o->buf[i] == 0) {
                    cnt++;
                }
            }
            if (len != 0 && cnt != len && o->mode <= 3) {
                sub_0203db5c();
                sub_0203DB84(0, o->buf);
                msg = 0xffff;
                switch (o->mode) {
                case 0:
                    msg = 0xc1;
                    break;
                case 1:
                    sub_0203DB84(1, sub_0203d720(*(s32 *)(func_arm9_02032AE4(sub_020588e8()) + 4)));
                    msg = 0xc2;
                    break;
                case 2:
                    break;
                case 3:
                    msg = 0xc3;
                    break;
                }
                if (msg != 0xffff) {
                    sub_0202c1a8(msg, 1, -1, o->x22 + 5, o->x23 + 3, flag);
                    o->state = 3;
                    sub_0204bfa4(1);
                } else {
                    o->state = 5;
                    sub_0204bfa4(1);
                }
            } else if (o->mode == 4) {
                sub_0204bfa4(1);
                o->state = 5;
            } else if (o->mode == 5) {
                s32 idx = -1;
                if (len == o->max && cnt != len) {
                    idx = func_arm9_020584DC(o);
                }
                if (idx >= 0) {
                    s32 id = idx + 0xe61;
                    if (func_arm9_0202EAFC(id) == 0) {
                        sub_0204bfa4(0x8c);
                        func_arm9_0202EA00(id);
                        msg = 0xc8;
                    } else {
                        msg = 0xc9;
                        sub_0204bfa4(4);
                    }
                } else {
                    msg = 0xca;
                    sub_0204bfa4(4);
                }
                sub_0202c1a8(msg, 1, -1, o->x22 + 5, o->x23 + 3, flag | 2);
                o->state = 4;
            } else {
                sub_0204bfa4(4);
            }
        } else {
            if (o->col <= 9) {
                u8 c;
                u16 *tbl = g_arm9_0211F820;
                o->f29 = 2;
                c = o->col;
                if (c >= 5) {
                    c++;
                }
                o->buf[o->cur] = tbl[o->row * 11 + c];
            } else {
                o->f29 = 2;
                o->buf[o->cur] = g_arm9_0211F540[(o->col - 10) + o->row * 3];
            }
            o->cur++;
            if (o->max <= o->cur) {
                o->cur = o->max - 1;
            }
            for (i = 0; i < o->max; i++) {
                /* The same test twice is on purpose, don't simplify it: the ROM works index and literal out again for the
                   store (fn+0xa84, 0xa9c). Reason and evidence: see 0x02056EF0. */
                if (o->buf[i] == 0xffff || o->buf[i] == 0xffff) {
                    o->len = i;
                    o->buf[i] = 0xffff;
                    break;
                }
            }
            if (i == o->max) {
                o->len = o->max;
                o->buf[o->len] = 0xffff;
            }
            sub_02056ef0(o);
            for (i = 0; i < o->max; i++) {
                if (i == o->cur) {
                    sub_020590cc(o->key[i], 0);
                    sub_02059074(o->key[i], 0);
                } else {
                    sub_020590cc(o->key[i], 1);
                    sub_02059074(o->key[i], 1);
                }
            }
            sub_0204bfa4(1);
        }
    } else if (act == 2) {
        if (o->buf[o->cur] == 0xffff || o->buf[o->cur] == 0xffff) { /* twice on purpose, as above (fn+0xb74, 0xb90) */
            if (o->cur != 0) {
                o->buf[o->cur] = 0xffff;
                o->cur--;
                o->buf[o->cur] = 0xffff;
            }
        } else {
            for (i = o->cur; i < o->max; i++) {
                o->buf[i] = o->buf[i + 1];
            }
            if (o->buf[i] != 0xffff) {
                o->buf[i] = 0xffff;
            }
        }
        sub_02056ef0(o);
        for (i = 0; i < o->max; i++) {
            if (i == o->cur) {
                sub_020590cc(o->key[i], 0);
                sub_02059074(o->key[i], 0);
            } else {
                sub_020590cc(o->key[i], 1);
                sub_02059074(o->key[i], 1);
            }
        }
        if (o->len != 0) {
            o->len--;
        }
        sub_0204bfa4(3);
    }

    if (o->col != old2d || o->row != old2e) {
        s16 x;
        s16 y;

        x = y = -1;
        sub_020590cc(o->id36, 0);
        sub_020590cc(o->id38, 2);
        if (o->row == 5 && o->col == 10) {
            sub_020590cc(o->id36, 1);
        } else if (o->row == 6 && o->col == 10) {
            sub_020590cc(o->id38, 3);
        }
        if (o->col <= 4) {
            if (o->row <= 6) {
                x = o->col * 16 + 0x10;
                y = o->row * 16 + 0x30;
            }
        } else if (o->col <= 9) {
            if (o->row <= 6) {
                x = (o->col - 5) * 16 + 0x68;
                y = o->row * 16 + 0x30;
            }
        } else if (o->row <= 3) {
            x = (o->col - 10) * 16 + 0xc0;
            y = o->row * 16 + 0x30;
        } else if (o->row == 4) {
            if (o->col == 10) {
                sub_020590cc(o->id32, 1);
            } else {
                sub_020590cc(o->id34, 3);
            }
        }
        if (old2e == 4) {
            if (old2d == 10) {
                sub_020590cc(o->id32, 0);
            } else if (old2d == 11) {
                sub_020590cc(o->id34, 2);
            }
        }
        if (act == 0) {
            sub_0204bfa4(0);
        }
        if (x != -1 && y != -1) {
            sub_02058f3c(o->id30, x, y);
            sub_02058eb8(o->id30);
            return;
        } else {
            func_02058F10(o->id30);
            return;
        }
    }
    if (o->cur == old2b) {
        return;
    }
    for (i = 0; i < o->max; i++) {
        if (i == o->cur) {
            sub_020590cc(o->key[i], 0);
            sub_02059074(o->key[i], 0);
        } else {
            sub_020590cc(o->key[i], 1);
            sub_02059074(o->key[i], 1);
        }
    }
    if (act != 0) {
        return;
    }
    sub_0204bfa4(0);
}
