/* ov03_022358cc: the console's MAC address and Wi-Fi ID on the Wi-Fi setup screen (sceneoptinfo.c of Nintendo's DWC utility).
 * Our own C. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_h.h"
#include "ov03_util.h"

typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} Ov03TextBox;

typedef struct {
    unsigned long long userId; /* 0 = none yet */
    u8 unk08[12];
} Ov03WiFiInfo; /* DWCWiFiInfo */

/* Library functions in arm9 */
s32 sub_02021b24(u16 *dest, u32 size, const u16 *format, ...); /* swprintf */
void sub_020a9970(Ov03WiFiInfo *info); /* DWC_BM_GetWiFiInfo */

const Ov03TextBox data_0224FC5C = { 8, 64, 240, 28 }; /* the MAC address */
const Ov03TextBox data_0224FC64 = { 8, 120, 240, 28 }; /* the Wi-Fi ID */

void func_ov03_022358CC(void);
void func_ov03_02235950(void);
void func_ov03_022359AC(void);
void func_ov03_022359D4(void);
void func_ov03_02235A08(void);
void func_ov03_02235A0C(void);
void func_ov03_02235A38(void);
void func_ov03_02235A54(void);
void func_ov03_02235A88(void);
void func_ov03_02235AD4(void);
void func_ov03_02235B30(void);
void func_ov03_02235D14(void);

/* 0x02235DB0 DWCi_SceneOptInfo */
void func_ov03_02235DB0(void)
{
    func_ov03_02235D14();
    func_ov03_02230010(0x11);
    func_ov03_0222F9DC(0x3a, -1, 0);
    func_ov03_02235B30();
    func_ov03_02233B00(func_ov03_02235AD4);
}

/* 0x02235D14 initGraphics */
void func_ov03_02235D14(void)
{
    func_ov03_0222FCB8("char/jb5Info.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02235B30 writes both: the ID in four groups of four digits, the last one its last digit and three zeros */
void func_ov03_02235B30(void)
{
    unsigned long long id;
    s32 i;
    Ov03WiFiInfo info;
    s32 groups[4];
    u8 mac[6];
    u16 line[20];
    Ov03Text *text;

    text = func_ov03_0224B334(0, 0);
    sub_02006e00(mac);
    sub_02021b24(line, 20, L"%02X-%02X-%02X-%02X-%02X-%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    func_ov03_0224B034(text, data_0224FC5C.x, data_0224FC5C.y, data_0224FC5C.width, data_0224FC5C.height, 2, 0x480, line);
    sub_020a9970(&info);
    id = info.userId;
    if (id != 0) {
        groups[3] = (id % 10) * 1000;
        id /= 10;
        for (i = 0; i < 3; i++) {
            groups[2 - i] = id % 10000;
            id /= 10000;
        }
        sub_02021b24(line, 20, L"%04d-%04d-%04d-%04d", groups[0], groups[1], groups[2], groups[3]);
    } else {
        sub_02021b24(line, 20, L"-------------------");
    }
    func_ov03_0224B034(text, data_0224FC64.x, data_0224FC64.y, data_0224FC64.width, data_0224FC64.height, 2, 0x480, line);
    func_ov03_0224AF54(text);
}

/* 0x02235AD4 procInit */
void func_ov03_02235AD4(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_02235A88);
}

/* 0x02235A88 procInit1 */
void func_ov03_02235A88(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(2);
        func_ov03_02233B00(func_ov03_02235A54);
    }
}

/* 0x02235A54 procInit2 */
void func_ov03_02235A54(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_02235A38);
    }
}

/* 0x02235A38 procScene */
void func_ov03_02235A38(void)
{
    func_ov03_02235A0C();
    func_ov03_02235A08();
    func_ov03_022359D4();
}

/* 0x02235A0C input */
void func_ov03_02235A0C(void)
{
    if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    }
}

/* 0x02235A08 draw */
void func_ov03_02235A08(void)
{
}

/* 0x022359D4 button */
void func_ov03_022359D4(void)
{
    if (func_ov03_0222F858() == 0) {
        func_ov03_02244D90(7);
        func_ov03_02233B00(func_ov03_022359AC);
    }
}

/* 0x022359AC endScene */
void func_ov03_022359AC(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02235950);
}

/* 0x02235950 endScene1 */
void func_ov03_02235950(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0222F86C();
        func_ov03_0224ADEC(3, 1, 1, 8);
        func_ov03_0224ADEC(3, 0, 0x15, 8);
        func_ov03_02233B00(func_ov03_022358CC);
    }
}

/* 0x022358CC endScene2 */
void func_ov03_022358CC(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0 && func_ov03_0222F7F8()) {
        func_ov03_0224B1A0(0);
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
        func_ov03_0224B9DC(0, 0x15);
        func_ov03_02233AEC(0, 1);
        func_ov03_02233B00(func_ov03_022364EC);
    }
}
