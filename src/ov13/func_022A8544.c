#include "types.h"
#include "ov13_m.h"

typedef struct {
    s32 uid;
    u16 id;
    u16 pad;
    s32 used;
} Item022A8544;

typedef struct {
    u8 pad0[0x408c];
    Item022A8544 items[];   /* 0x408c: 99 entries. With a full size the compiler knows that they cannot overlap the local
                               and moves its store by one place; the ROM does not (fn+0x4c) */
} Save022A8544;

extern Save022A8544 data_021357C8;

/* sorts the farm goods by id */
void func_ov13_022A8544(void)
{
    u32 i;
    u32 j;
    Item022A8544 t;

    for (i = 0; i < 98; i++) {
        for (j = 98; j > i; j--) {
            if (data_021357C8.items[j - 1].id > data_021357C8.items[j].id) {
                t = data_021357C8.items[j];
                data_021357C8.items[j] = data_021357C8.items[j - 1];
                data_021357C8.items[j - 1] = t;
            }
        }
    }
}
