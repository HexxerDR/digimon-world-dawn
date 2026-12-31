#include "types.h"

typedef struct {
    u16 kind;
    u16 single;
    u16 unk4;
    u16 count;
} Msg_021FB128;

typedef struct {
    u32 *ids;
    u8 pad4[0xc];
} Set_021FB128;

extern u32 DAT_02215788[][32];
extern u32 DAT_02210708[][32];
extern const Set_021FB128 DAT_022000BC[];
extern const char DAT_02201B44[];
extern s16 DAT_02207B9A[];

void sub_0207df58(char *dst, const char *fmt, u32 n);
void sub_0207dd30(u32 *dst, char *name);
void sub_020c7b20(u32 a, u32 *b);

void func_ov01_021FB128(s16 set, Msg_021FB128 *msg)
{
    s32 i = 0;
    s32 n;
    char name[0x40];

    if (msg->single == 0) {
        n = msg->count;
    } else {
        n = 1;
    }
    for (; i < n; i++) {
        if (DAT_02215788[set][i] == 0) {
            sub_0207df58(name, DAT_02201B44, DAT_022000BC[set].ids[i]);
            sub_0207dd30(&DAT_02210708[set][i], name);
            sub_020c7b20(DAT_02210708[set][i], &DAT_02215788[set][i]);
        }
    }
    DAT_02207B9A[set]++;
}



