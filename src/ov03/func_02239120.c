#include "types.h"

// drawAp (dwcutilui scenesetaplist.c): the access point's SSID, on two lines when it is longer than 16 characters
typedef struct ApEntry {
    u8 ssid[0x20];
    u8 pad[0x2a - 0x20];
} ApEntry;

typedef struct ApList {
    ApEntry *entries;
    u8 pad4[8];
    void *text;
    u8 pad10[0x51 - 0x10];
    u8 count;
} ApList;

extern ApList *data_02253AD4;

s32 sub_0224c8e8(u8 *, s32);
void sub_02007528(void *, s32, s32);
void sub_0224b06c(void *, s32, s32, s32, s32, void *, s32);

void func_ov03_02239120(s32 index, s32 row)
{
    s32 length = sub_0224c8e8(data_02253AD4->entries[index].ssid, sizeof(data_02253AD4->entries[index].ssid));
    s32 y = row * 0x1c;
    u16 line[17];
    s32 count;
    s32 i;

    if (index >= data_02253AD4->count) {
        return;
    }
    if (length <= 16) {
        y += 6;
    }
    sub_02007528(line, 0, sizeof(line));
    count = length <= 16 ? length : 16;
    for (i = 0; i < count; i++) {
        line[i] = data_02253AD4->entries[index].ssid[i];
    }
    sub_0224b06c(data_02253AD4->text, 10, y, 2, 10, line, 1);
    if (length > 16) {
        sub_02007528(line, 0, sizeof(line));
        count = length - 16;
        for (i = 0; i < count; i++) {
            line[i] = data_02253AD4->entries[index].ssid[16 + i];
        }
        y += 12;
        sub_0224b06c(data_02253AD4->text, 10, y, 2, 10, line, 1);
    }
}

