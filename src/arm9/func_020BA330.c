#include "types.h"

/* GameSpy gpiProcessSearches (gpiSearch.c, older version with an assert) */

typedef struct {
    u8 pad0[0x13c];
    s32 processing; /* 0x13c */
    s32 remove; /* 0x140 */
} GPISearchData;

typedef struct GPIOperation {
    s32 type; /* 0x00 */
    void *data; /* 0x04 */
    u8 pad8[0xc];
    s32 state; /* 0x14 */
    u8 pad18[4];
    s32 result; /* 0x1c */
    struct GPIOperation *pnext; /* 0x20 */
} GPIOperation;

typedef struct {
    u8 pad0[0x210];
    s32 numSearches; /* 0x210 */
    u8 pad214[0x424 - 0x214];
    GPIOperation *operationList; /* 0x424 */
} GPIConnection;

void sub_02019ad4(void *, void *, s32, s32);
void *sub_0209ba14(s32);
void sub_020bc8a8(void *, void *);
s32 sub_020ba48c(GPIConnection **, GPIOperation *);
void sub_020b8640(GPIConnection **, GPIOperation *);
void sub_0209b9e0(void *);

extern u8 data_0212C60C[];
extern u8 data_0212C61C[];
extern u8 data_0212C63C[];

s32 func_arm9_020BA330(GPIConnection **connection) {
    GPIConnection *iconnection = *connection;
    GPIOperation **list;
    GPIOperation *operation;
    int count = 0;
    int i;
    int result;

    if (iconnection->numSearches > 0) {
        list = sub_0209ba14(iconnection->numSearches * 4);
        if (list == NULL) {
            sub_020bc8a8(connection, data_0212C60C);
            return 1;
        }
        for (operation = iconnection->operationList; operation != NULL; operation = operation->pnext) {
            if (operation->type == 3 && operation->state != 5 &&
                ((GPISearchData *)operation->data)->processing == 0) {
                if (!(count < iconnection->numSearches)) {
                    sub_02019ad4(data_0212C61C, data_0212C63C, 0, 0x563);
                }
                list[count++] = operation;
                ((GPISearchData *)operation->data)->processing = 1;
            }
        }
        for (i = 0; i < count; i++) {
            result = sub_020ba48c(connection, list[i]);
            if (result != 0) {
                list[i]->result = result;
            }
        }
        for (i = 0; i < count; i++) {
            GPISearchData *search = list[i]->data;

            search->processing = 0;
            if (search->remove != 0) {
                sub_020b8640(connection, list[i]);
            }
        }
        sub_0209b9e0(list);
    }
    return 0;
}
