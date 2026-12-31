#include "types.h"

typedef struct Element02228C10 {
    u8 id;                  /* 0x00 */
    u8 pad1;
    u16 length;             /* 0x02: big endian */
    u16 next;               /* 0x04: big endian offset of the next element */
    u8 data[1];             /* 0x06 */
} Element02228C10;

typedef struct Header02228C10 {
    u8 pad0[6];
    u8 elements[1];         /* 0x06 */
} Header02228C10;

typedef struct Settings02228C10 {
    u32 unk0;
    u32 length;             /* 0x04 */
    u8 phrase[0x28];        /* 0x08 */
    u8 keys[4][0x40];       /* 0x30 */
} Settings02228C10;

u16 func_02227EC4(u16 v);
void func_02228010(void *dst, void *src, u32 n);

s32 func_ov03_02228C10(Header02228C10 *a, Settings02228C10 *out)
{
    Element02228C10 *e = (Element02228C10 *)a->elements;
    u32 n;

    while (1) {
        n = func_02227EC4(e->length);
        switch (e->id) {
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            if (n > 5) {
                return -1;
            }
            break;
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
            if (n > 0xd) {
                return -1;
            }
            break;
        case 0x15:
        case 0x25:
            if (n > 0x21) {
                return -1;
            }
            break;
        }
        switch (e->id) {
        case 0x10:
        case 0x20:
            func_02228010(out->keys[0], e->data, n);
            out->length = n;
            break;
        case 0x11:
        case 0x21:
            func_02228010(out->keys[1], e->data, n);
            out->length = n;
            break;
        case 0x12:
        case 0x22:
            func_02228010(out->keys[2], e->data, n);
            out->length = n;
            break;
        case 0x13:
        case 0x23:
            func_02228010(out->keys[3], e->data, n);
            out->length = n;
            break;
        case 0x15:
        case 0x25:
            if (n != 0 && e->data[n - 1] != 0) {
                return -1;
            }
            func_02228010(out->phrase, e->data, n);
            break;
        default:
            return -1;
        }
        if (e->next == 0) {
            break;
        }
        e = (Element02228C10 *)(a->elements + func_02227EC4(e->next));
    }
    return 0;
}
