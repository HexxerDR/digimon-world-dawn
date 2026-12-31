#include "types.h"

/* newer-version name: DWCi_ARClReadEx */

extern u8 *data_02253B90;
extern u8 data_022514BC[];

void *sub_0224aabc(s32);
void sub_0200ae30(void *);
s32 sub_0200aae0(void *, void *);
void sub_02006fdc(void);
s32 sub_02249e74(void *, void *, s32);
void *sub_0224bb48(s32, s32);
void sub_0200a95c(void *, void *, s32);
void sub_0200aa98(void *);
void sub_020076f4(void *, void *);
void func_0224BAD4(void *);

void *func_ov03_02249F1C(void *path, u32 *size, s32 align)
{
    u32 file[18];
    void *data;
    u32 length;
    s32 alignment;
    void *out;

    sub_0224aabc(*(s32 *)(data_02253B90 + 0x84));
    sub_0200ae30(file);
    if (sub_0200aae0(file, path) == 0) {
        sub_02006fdc();
    }
    length = file[10] - file[9];
    if (size != NULL) {
        *size = length;
    }
    if (sub_02249e74(path, data_022514BC, 2)) {
        alignment = -4;
    } else {
        alignment = align;
    }
    data = sub_0224bb48(length, alignment);
    sub_0200a95c(file, data, length);
    sub_0200aa98(file);
    if (alignment > 0) {
        return data;
    }
    length = *(u32 *)data >> 8;
    if (size != NULL) {
        *size = length;
    }
    out = sub_0224bb48(length, align);
    sub_020076f4(data, out);
    func_0224BAD4(&data);
    return out;
}
