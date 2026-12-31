#include "types.h"

/* gpiReadKeyAndValue (GameSpy gpiUtility.c, older version): parse a backslash-delimited key/value pair. */
extern u8 data_0212CA20[];
extern u8 data_0212CA30[];
extern u8 data_0212CA40[];
extern u8 data_0212CA4C[];
extern u8 data_0212CA5C[];

void sub_02019ad4(void *, void *, s32, s32);
void sub_020bc8bc(u8 *, s32, u8 *);
void sub_020b4ebc(u8 *, s32, s32);

#define PARSE_ERROR()                                  \
    do {                                               \
        sub_020bc8bc(conn, 1, data_0212CA5C);          \
        sub_020b4ebc(conn, 3, 1);                      \
        return 3;                                      \
    } while (0)

s32 func_arm9_020BC8E8(u8 *conn, u8 *buffer, s32 *index, u8 *key, u8 *value)
{
    s8 c;
    s32 i;
    u8 *start;
    s32 j;

    if (buffer == 0) {
        sub_02019ad4(data_0212CA20, data_0212CA30, 0, 0x199);
    }
    if (key == 0) {
        sub_02019ad4(data_0212CA40, data_0212CA30, 0, 0x19a);
    }
    if (value == 0) {
        sub_02019ad4(data_0212CA4C, data_0212CA30, 0, 0x19b);
    }
    start = buffer + *index;
    if ((s8)*start != '\\') {
        PARSE_ERROR();
    }
    c = (s8)start[1];
    buffer = start + 2;
    i = 0;
    while (c != '\\') {
        if (c == 0) {
            PARSE_ERROR();
        }
        if (i == 511) {
            PARSE_ERROR();
        }
        *key++ = c;
        i++;
        c = (s8)*buffer++;
    }
    j = 0;
    *key = 0;
    while ((c = (s8)*buffer++) != '\\' && c != 0) {
        if (j == 511) {
            PARSE_ERROR();
        }
        *value++ = c;
        j++;
    }
    *value = 0;
    *index += (buffer - start) - 1;
    return 0;
}
