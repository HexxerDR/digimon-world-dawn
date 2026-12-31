#include "types.h"

// Key handler for the SSID keyboard screen: codes 0x80 (backspace), 0x82 (cancel), 0x83 (OK), 0 (none),
// and everything else appends a character to the buffer (up to 0x20 characters).
// Name in pokediamond's asm: unknown here (decompiled from the listing; no template).

typedef struct {
    u8 pad0[4];
    u32 *p4;
    u8 buf[0x21];
    u8 len;
    u8 state;
} Ov03Kb;

extern Ov03Kb *data_02253AD8;
extern u8 data_0223A8E4[];

s32 sub_02231d50(void);
void sub_02244d90(s32);
void sub_02231d3c(s32);
void sub_02231d28(s32);
void sub_02233b00(void *);
void sub_0223a5bc(void);
void sub_0223a540(void);
s32 sub_0223a28c(void);

void func_ov03_0223A90C(void) {
    int key = sub_02231d50();

    switch (key) {
    case 0:
        break;
    case 0x80:
        if (data_02253AD8->len != 0) {
            sub_02244d90(3);
            data_02253AD8->len--;
            data_02253AD8->buf[data_02253AD8->len] = '\0';
            if (data_02253AD8->len == 0) {
                sub_02231d3c(0);
            }
            sub_02231d28(1);
        }
        break;
    case 0x82:
        sub_02244d90(7);
        data_02253AD8->state = 0;
        sub_02233b00(data_0223A8E4);
        return;
    case 0x83:
        if (sub_0223a28c()) {
            sub_02244d90(6);
            data_02253AD8->state = 1;
        } else {
            data_02253AD8->state = 2;
            sub_02244d90(9);
        }
        *data_02253AD8->p4 = (*data_02253AD8->p4 & 0xc1fffcff) | 0x200;
        sub_02233b00(data_0223A8E4);
        return;
    case 0xe01d:
    default:
        if (data_02253AD8->len != 0x20) {
            sub_02244d90(1);
            data_02253AD8->buf[data_02253AD8->len] = key;
            data_02253AD8->len++;
            sub_02231d3c(1);
            if (data_02253AD8->len == 0x20) {
                sub_02231d28(0);
            }
        }
        break;
    }
    sub_0223a5bc();
    sub_0223a540();
}