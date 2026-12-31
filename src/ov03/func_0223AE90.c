#include "types.h"

// isCorrect (DWC utility, address edit scene; pokebw2 sceneseteditaddress.c template): every number of the
// address is at most 255, and the address is a contiguous subnet mask or a usable address.

typedef struct {
    u8 pad[8];
    u8 digits[12];
} AddressEdit;

extern AddressEdit *data_02253ADC;

void sub_0224414c(u8 *, u8 *);
void sub_02233a88(s32 *, s32 *);
s32 sub_020a9588(u8 *);

s32 func_ov03_0223AE90(void) {
    u8 *group;
    s32 i;
    u8 max[4] = "255";
    s32 field;
    u8 address[4];
    s32 j;
    s32 result;

    for (i = 0; i < 4; i++) {
        group = &data_02253ADC->digits[i * 3];
        if (group[0] != ' ') {
            for (j = 0; j < 3; j++) {
                if (group[j] > max[j]) {
                    return 0;
                }
                if (group[j] < max[j]) {
                    break;
                }
            }
        }
    }
    sub_0224414c(data_02253ADC->digits, address);
    sub_02233a88(&field, 0);
    if (field == 1) {
        result = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 8; j++) {
                if (result) {
                    if (address[i] & (1 << (7 - j))) {
                        return 0;
                    }
                } else if (!(address[i] & (1 << (7 - j)))) {
                    result = 1;
                }
            }
        }
        return 1;
    }
    return sub_020a9588(address) != 0;
}
