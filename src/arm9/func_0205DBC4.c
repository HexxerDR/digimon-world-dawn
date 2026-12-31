#include "types.h"
#include "arm9_big_arm9d.h"

/* one position block: angle a (s16) wrapped to 0..255, writes two halfwords of the sub_0207c2f4(K) record */
#define POSBLK(K) do { \
    if (a < 0) a += 0xff; \
    a %= 0x100; \
    pb = sub_0207c2f4(K); \
    pb->h2 = o->b5b * g_arm9_02100B08[a] / 0x100 + 0xc4; \
    pb->h6 = o->b5b * g_arm9_02100D08[a] / 0x100 + 0x3c; \
} while (0)

/* the five-block chain shared by states 1 and 0x15 */
#define POS_CHAIN(X0) do { \
    a = (X0); \
    POSBLK(1); \
    a += 0x33; \
    POSBLK(2); \
    a += 0x33; \
    POSBLK(3); \
    a += 0x33; \
    POSBLK(4); \
    a += 0x33; \
    POSBLK(5); \
} while (0)

void func_arm9_0205DBC4(s32 a0, s32 a1, Obj0205DBC4 *o)
{
    s32 t4;
    s32 flag;
    R6_0205DBC4 *p6;
    PosR *pb;
    s16 a;
    s32 v;

    (void)a1;
    p6 = (R6_0205DBC4 *)func_arm9_02082478(g_arm9_02170ED8[0]);
    t4 = sub_020824b8((u8 *)o);
    flag = 0;
    sub_0208118c();
    sub_0208119c();

    switch (o->h5c) {
    case 0:
        o->b5a = 0x22;
        o->b5b = 0xff;
        o->h5c = o->h5c + 1;
        return;
    case 1:
        sub_0207c284(1, 0x10);
        sub_0207c284(2, 0x10);
        sub_0207c284(3, 0x10);
        sub_0207c284(4, 0x10);
        sub_0207c284(5, 0x10);
        v = o->b5a + 4;
        if ((s16)v < 0xff) {
            o->b5a = (u8)v;
        } else {
            o->b5a = 0xff;
            o->h5c = o->h5c + 1;
        }
        o->b5b = o->b5b - 4;
        if (o->b5b <= 0x22) {
            o->b5b = 0x22;
        }
        POS_CHAIN((s16)(o->b5a - 0x40));
        return;
    case 2:
        switch (p6->h50) {
        case 0:
            sub_0207c034(1, 1, -1);
            break;
        case 1:
            sub_0207c034(2, 7, -1);
            break;
        }
        sub_020673dc((u16)(p6->h50 + 6), p6->w58 + 0x28, 2, 0, 2, 0);
        sub_0202b7fc(p6->h50, p6->w4c);
        p6->h6a = 0;
        o->h5c = 0xa;
        return;
    case 0x14:
        o->b5a = 0xff;
        o->b5b = 0x22;
        o->h5c = o->h5c + 1;
        return;
    case 0x15:
        o->b5a = o->b5a - 8;
        if (o->b5a <= 0x22) {
            o->b5a = 0x22;
            o->h5c = o->h5c + 1;
        }
        v = o->b5b + 8;
        if ((s16)v >= 0xff) {
            o->b5b = 0xff;
        } else {
            o->b5b = (u8)v;
        }
        POS_CHAIN((s16)(o->b5a - 0x40));
        return;
    case 0x16:
        sub_0205db58((u8 *)p6);
        return;
    case 0xa:
        if (p6->h6a == 0) {
            flag = 1;
            p6->h6a = 1;
        }
        switch (a0) {
        case 0:
            if (p6->h50 == a0) break;
            sub_0204bfa4(0);
            p6->h50 = a0;
            flag = 1;
            break;
        case 1:
            if (p6->h50 == a0) break;
            sub_0204bfa4(0);
            p6->h50 = a0;
            flag = 1;
            break;
        case 2:
            if (p6->h50 == a0) break;
            sub_0204bfa4(0);
            p6->h50 = a0;
            flag = 1;
            break;
        case 3:
            if (p6->h50 == a0) break;
            sub_0204bfa4(0);
            p6->h50 = a0;
            flag = 1;
            break;
        case 4:
            if (p6->h50 == a0) break;
            sub_0204bfa4(0);
            p6->h50 = a0;
            flag = 1;
            break;
        }
        if (flag == 1) {
            sub_020673dc((u16)(p6->h50 + 6), p6->w58 + 0x28, 2, 0, 2, 0);
            sub_0207c034(1, 0, -1);
            sub_0207c034(2, 6, -1);
            sub_0207c034(3, 0xc, -1);
            sub_0207c034(4, 9, -1);
            sub_0207c034(5, 5, -1);
            switch (p6->h50) {
            case 0:
                sub_0207c034(1, 0x1, -1);
                v = (u16)o->h50;
                if (o->h52 < v) o->h52 = o->h52 + 1;
                if (o->h54 < v) o->h54 = o->h54 + 1;
                if (o->h56 < v) o->h56 = o->h56 + 1;
                if (o->h58 < v) o->h58 = o->h58 + 1;
                o->h50 = 0;
                break;
            case 1:
                sub_0207c034(2, 0x7, -1);
                v = (u16)o->h52;
                if (o->h50 < v) o->h50 = o->h50 + 1;
                if (o->h54 < v) o->h54 = o->h54 + 1;
                if (o->h56 < v) o->h56 = o->h56 + 1;
                if (o->h58 < v) o->h58 = o->h58 + 1;
                o->h52 = 0;
                break;
            case 2:
                sub_0207c034(3, 0xd, -1);
                v = (u16)o->h54;
                if (o->h50 < v) o->h50 = o->h50 + 1;
                if (o->h52 < v) o->h52 = o->h52 + 1;
                if (o->h56 < v) o->h56 = o->h56 + 1;
                if (o->h58 < v) o->h58 = o->h58 + 1;
                o->h54 = 0;
                break;
            case 3:
                sub_0207c034(4, 0xa, -1);
                v = (u16)o->h56;
                if (o->h50 < v) o->h50 = o->h50 + 1;
                if (o->h52 < v) o->h52 = o->h52 + 1;
                if (o->h54 < v) o->h54 = o->h54 + 1;
                if (o->h58 < v) o->h58 = o->h58 + 1;
                o->h56 = 0;
                break;
            }
            sub_0207d320(1, (u16)(o->h50 + 0x40));
            sub_0207d320(2, (u16)(o->h52 + 0x40));
            sub_0207d320(3, (u16)(o->h54 + 0x40));
            sub_0207d320(4, (u16)(o->h56 + 0x40));
            sub_0207d320(5, (u16)(o->h58 + 0x40));
        }
        if (((sub_02080abc() & 1) && sub_0208113c() == 0) || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0
            || sub_0202b828(t4) != 0) {
            switch (p6->h50) {
            case 0:
                sub_0204bfa4(1);
                p6->h1c = 0x3f2;
                return;
            case 1:
                sub_0204bfa4(1);
                p6->h1c = 0x7da;
                return;
            case 2:
                sub_0204bfa4(1);
                p6->h1c = 0xbc2;
                return;
            case 3:
                sub_0204bfa4(1);
                p6->h1c = 0xfaa;
                return;
            }
        }
        return;
    }
}
