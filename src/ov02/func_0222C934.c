#include "types.h"
#include "ov02_a.h"

void func_02059074(s32 id, s32 b);
void func_ov02_0222CDF8(s32 a, s32 b);

extern const u16 data_022547E8[];
extern const u16 data_0225487C[];
extern const s16 data_02254832[];

/* 0x0222C934: draw a number (up to 4 digits, or a special glyph for >= 10000) as sprites starting at id 0x2C.
   Returns the first free sprite id. */
u16 func_ov02_0222C934(s32 value, s16 x, s16 y, u8 half) {
    s32 i;
    u16 div;
    s32 kind;
    u16 cur;
    u16 id;
    u8 *p;
    u8 digits[4];
    s32 k;
    u8 neg = 0;
    s32 cnt;

    if (value < 0) {
        neg = 1;
        if (value < 0) {
            value = -value;
        }
        value = (s16)(value - 1);
    }
    if (value < 10000) {
        cnt = 0;
        div = 1000;
        for (i = 4; i > 0; i--) {
            digits[i - 1] = value / div;
            value = (s16)(value % div);
            if (digits[i - 1] != 0 && cnt == 0) {
                cnt = (u8)i;
            }
            if (digits[i - 1] == 0 && i == 1 && cnt == 0) {
                cnt = 1;
            }
            div /= 10;
        }
    } else {
        cnt = 1;
    }
    id = 0x2C;
    for (k = 0; k < 4; k++) {
        if (func_02058E64(id) == 0) {
            break;
        }
        id += 5;
    }
    if (half == 0) {
        x -= (cnt - 1) * 10;
    } else {
        x -= (cnt - 1) * 5;
    }
    cur = id;
    if (value < 10000) {
        kind = neg ? 0x22 : 0x20;
        if (cnt > 0) {
            p = &digits[cnt];
            do {
                func_02058B9C(kind, x, y, 0xF, 0, cur);
                func_02058EB8(cur);
                func_020590CC(cur, p[-1]);
                func_02059024(cur, 0);
                func_02059074(cur, 10);
                x += 10;
                cur++;
                p--;
                cnt--;
            } while (cnt > 0);
        }
    } else {
        value -= 10000;
        func_02058B9C(data_022547E8[value], x, y, data_0225487C[value], 0, id);
        func_02058EB8(id);
        if (data_02254832[value] >= 0) {
            func_ov02_0222CDF8(data_02254832[value], 0);
        }
    }
    return id;
}
