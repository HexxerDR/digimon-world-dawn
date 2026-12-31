#include "types.h"
#include "ov13_m.h"

typedef struct {
    s32 a;
    u16 id;
    u16 pad;
    s32 c;
} Rec7A7C;

typedef struct {
    u8 pad[0x408c];
    Rec7A7C arr[99];
} Big7A7C;

typedef struct {
    u8 pad[0x84];
    u16 ids[5];
} P7A7C;

extern Rec7A7C data_022AB9CC[];
extern Rec7A7C data_022ABE54[];
extern Big7A7C data_021357C8;

u32 func_ov13_022A7A2C(u16);
s8 sub_0205f034(void);

void func_ov13_022A7A7C(u8 *param_1)
{
    u8 n = 0;
    u8 i = 0;
    u8 k;
    u8 r;

    do {
        data_022AB9CC[i].id = 0xffff;
        data_022AB9CC[i].a = 0;
        data_022AB9CC[i].c = 0;
        if (((P7A7C *)param_1)->ids[i] != 0xffff) {
            r = func_ov13_022A7A2C(((P7A7C *)param_1)->ids[i]);
            if (r != 0xffff) {
                data_022AB9CC[n].id = ((P7A7C *)param_1)->ids[i];
                data_022AB9CC[n].a = -2;
                data_022AB9CC[n].c = 0;
                n++;
            }
        }
        i++;
    } while (i < 5);
    param_1[0xa4] = n;
    k = 0;
    do {
        data_022ABE54[k] = data_021357C8.arr[k];
        k++;
    } while (k < 99);
    param_1[0xa5] = 0x63 - sub_0205f034();
    param_1[0xa7] = param_1[0xa5] - 6;
}