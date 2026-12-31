#include "types.h"

typedef struct { u16 f; u8 pad[0x42]; } T44;

typedef struct {
    u8 pad0[0x100];
    u8 recv[0x100]; /* received T44 records, one per station; cleared as one block by 0x02249100 */
    u16 h200;
    u16 h202;
    u8 pad204[4];
    s32 flags[16];
    u8 pad248[0xa93 - 0x248];
    u8 ba93;
    s32 wa94;
} W02248EB4;

extern W02248EB4 *data_02253B8C;

void func_ov03_02248EB4(void)
{
    W02248EB4 *p;
    T44 *e;
    s32 i;

    for (i = 0; i < 16; i++) {
        p = data_02253B8C;
        if (p->flags[i] == 0) {
            continue;
        }
        e = (T44 *)&p->recv[i * sizeof(T44)];
        if (i != 1) {
            continue;
        }
        if (p->ba93 == 1) {
            if (e->f != 0x10) {
                return;
            }
            p->wa94 = p->wa94 + 1;
            if (data_02253B8C->wa94 & 1) {
                continue;
            }
            data_02253B8C->h200 = data_02253B8C->h200 + 1;
            if (data_02253B8C->h200 >= 0x24) {
                data_02253B8C->h200 = 0;
            }
        } else {
            p->h202 = 0xbc;
            if (e->f != 0xbd) {
                continue;
            }
            data_02253B8C->ba93 = 1;
            data_02253B8C->h200 = 0;
            data_02253B8C->wa94 = 0;
        }
    }
}
