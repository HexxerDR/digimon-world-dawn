#include "types.h"

/* Thumb. Copies the 6-byte BSSID a (or fills with 0xFF) into 0x02252488 and up to 0x20 bytes of the SSID b
   (zero-padded, or 0xFF-filled) into 0x02252490, stores c at 0x02252464, then runs the state check on 0x02252478. */
extern s32 data_02252464;
extern s32 data_02252478;
extern u8 *data_02252470;
extern u8 *data_02252474;
extern u8 data_02252488[];
extern u8 data_02252490[];
extern u8 data_0211BA28[];
extern u8 data_0211BA30[];
extern s32 func_02006B84(void);
extern void func_02006B98(s32 v);
extern void func_02007528(void *dst, s32 val, u32 size);
extern s32 func_0208450C(u8 *a, u8 *b, s32 c);
extern s32 func_0222AE8C(void);

s32 func_ov03_0222AD2C(u8 *bssid, u8 *ssid, s32 len, s32 c) {
    s32 enabled = func_02006B84();
    s32 i;

    data_02252464 = c;
    if (bssid != NULL) {
        for (i = 0; i < 6; i++) {
            data_02252488[i] = *bssid++;
        }
        data_02252470 = data_02252488;
    } else {
        func_02007528(data_02252488, 0xFF, 6);
        data_02252470 = data_0211BA28;
    }
    if (ssid != NULL && len > 0 && len <= 0x20) {
        for (i = 0; i < len; i++) {
            data_02252490[i] = *ssid++;
        }
        for (; i < 0x20; i++) {
            data_02252490[i] = 0;
        }
        data_02252474 = data_02252490;
    } else {
        func_02007528(data_02252490, 0xFF, 0x20);
        data_02252474 = data_0211BA30;
    }
    if (data_02252478 == 3) {
        if (func_0208450C(data_02252470, data_02252474, data_02252464) == 3) {
            data_02252478 = 6;
            func_02006B98(enabled);
            return 1;
        }
    } else if (func_0222AE8C() == 1) {
        data_02252478 = 6;
        func_02006B98(enabled);
        return 1;
    }
    func_02006B98(enabled);
    return 0;
}
