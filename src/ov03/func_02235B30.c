#include "types.h"

// DWCUtilInfoMenu_DrawConsoleInfo (DWC utility sceneoptinfo.c; pokebw2 template, older version that draws the
// ASCII text directly into rectangles from a table): the console's MAC address and its Wi-Fi ID

typedef unsigned long long u64_t;

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} Rect;

typedef struct {
    u64_t attestedUserId;
    u8 pad[0xc];
} DWCWiFiInfo;

extern Rect data_0224FC5C;
extern Rect data_0224FC64;
extern char data_02250AA4[];
extern char data_02250AE0[];
extern char data_02250B08[];

s32 sub_0224b334(s32, s32);
void sub_02006e00(u8 *);
s32 sub_02021b24(char *, u32, const char *, ...);
void sub_0224b034(s32, s32, s32, s32, s32, s32, s32, char *);
void sub_020a9970(DWCWiFiInfo *);
void sub_0224af54(s32);

void func_ov03_02235B30(void)
{
    u64_t id;
    s32 i;
    DWCWiFiInfo info;
    s32 groups[4];
    u8 mac[6];
    char text[0x2c];
    s32 textObj;

    textObj = sub_0224b334(0, 0);
    sub_02006e00(mac);
    sub_02021b24(text, 0x14, data_02250AA4, mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    sub_0224b034(textObj, data_0224FC5C.x, data_0224FC5C.y, data_0224FC5C.w, data_0224FC5C.h, 2, 0x480, text);
    sub_020a9970(&info);
    id = info.attestedUserId;
    if (id != 0) {
        groups[3] = (id % 10) * 1000;
        id /= 10;
        for (i = 0; i < 3; i++) {
            groups[2 - i] = id % 10000;
            id /= 10000;
        }
        sub_02021b24(text, 0x14, data_02250AE0, groups[0], groups[1], groups[2], groups[3]);
    } else {
        sub_02021b24(text, 0x14, data_02250B08);
    }
    sub_0224b034(textObj, data_0224FC64.x, data_0224FC64.y, data_0224FC64.w, data_0224FC64.h, 2, 0x480, text);
    sub_0224af54(textObj);
}
