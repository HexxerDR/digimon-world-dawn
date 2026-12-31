#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x17c];
    s32 a[5];
    s32 b[15];
} Sub0228B208;

typedef struct {
    u8 pad0[8];
    s16 h8;
} Id0228B208;

typedef struct {
    u8 pad0[0x1c];
    Sub0228B208 *sub;
    u8 pad1[0x24 - 0x20];
    Id0228B208 *id;
    u8 pad2[0x38 - 0x28];
    s32 w38;
    s32 w3c;
    s32 w40;
    u8 pad3[0x4c - 0x44];
    s32 w4c;
} Obj0228B208;

typedef struct {
    u8 pad0[0x50];
    u8 b50;
} Res0228B208;

typedef struct {
    u8 pad0[2];
    u16 h2;
} P0228B208;

typedef struct {
    u8 pad0[0x1e];
    u16 h1e;
} Q0228B208;

void func_0228B3F4(void);
void func_0202B404(s32);
s32 func_0202A7C4(s32, s32, void (*)(void));
void sub_0202bb44(s16, s32, s32);
Res0228B208 *func_02082478(s32);
P0228B208 *sub_0202b8fc(s32, s32);
Q0228B208 *sub_02062338(u16);
s32 sub_020306a8(u16);
void sub_02066c34(u16);
void sub_02062b9c(Q0228B208 *, s32);

void func_ov07_0228B208(Obj0228B208 *o)
{
    s32 i;
    s32 j;
    s32 k;
    P0228B208 *p;
    Q0228B208 *q;

    if (o->w4c != -1) {
        func_0202B404(o->w4c);
        o->w4c = -1;
    }
    o->w4c = func_0202A7C4(0x32, o->id->h8, func_0228B3F4);
    for (i = 0; i < 5; i++) {
        if (o->sub->a[i] != 0xffff) {
            sub_0202bb44(o->sub->a[i], 0x40, o->w4c);
        }
    }
    i = 0;
    k = 0;
    do {
        j = 0;
        do {
            if (o->sub->b[k + j] != 0xffff) {
                sub_0202bb44(o->sub->b[k + j], 0x40, o->w4c);
            }
            j++;
        } while (j < 3);
        i++;
        k += 3;
    } while (i < 5);
    func_02082478(o->w4c)->b50 = 0;
    p = sub_0202b8fc(o->id->h8, o->w4c);
    q = sub_02062338(p->h2);
    o->w38 = sub_020306a8(q->h1e);
    o->w3c = p->h2;
    o->w40 = p->h2;
    sub_02066c34(p->h2);
    sub_02062b9c(q, 0x11);
}
