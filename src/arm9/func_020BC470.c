#include "types.h"

/* GameSpy gpiStartProfileSearch (gpiSearch.c, older version: an assert on the resolved address, no start time) */
extern u8 data_0212C60C[];
extern u8 data_0212C8D4[];
extern u8 data_0212C8FC[];
extern u8 data_0212C5CC[];
extern u8 data_0212C930[];
extern u8 data_0212C960[];
extern u8 data_0212C63C[];
extern u8 data_0212C980[];

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} SOCSockAddrIn_;

typedef struct {
    char *name;
    char **aliases;
    s16 addrType;
    s16 length;
    u8 **addrList;
} SOCHostEnt_;

typedef struct {
    u8 *buffer;
    s32 size;
} GPIBuffer_;

typedef struct {
    s32 type;
    s32 sock;
    GPIBuffer_ inputBuffer;
} GPISearchData_;

typedef struct {
    s32 type;
    GPISearchData_ *data;
    u8 pad8[0xc];
    s32 state;
} GPIOperation_;

void sub_02019ad4(void *, void *, s32, s32);
void *sub_0209ba14(s32);
void sub_020bc8a8(void *, void *);
s32 sub_020b1774(s32, s32, s32);
s32 sub_020b1b38(s32, s32);
SOCHostEnt_ *sub_0208de2c(void *);
void sub_020bc8bc(void *, s32, void *);
void sub_020b4ebc(void *, s32, s32);
s32 sub_020b16a0(s32, void *, s32);
s32 sub_020b14e4(s32);

s32 func_arm9_020BC470(void *connection, GPIOperation_ *operation)
{
    GPISearchData_ *search = operation->data;
    SOCHostEnt_ *host;
    int error;

    search->inputBuffer.size = 0x1000;
    search->inputBuffer.buffer = sub_0209ba14(search->inputBuffer.size + 1);
    if (search->inputBuffer.buffer == NULL) {
        sub_020bc8a8(connection, data_0212C60C);
        return 1;
    }
    search->sock = sub_020b1774(2, 1, 0);
    if (search->sock == -1) {
        sub_020bc8bc(connection, 5, data_0212C8D4);
        sub_020b4ebc(connection, 3, 1);
        return 3;
    }
    if (sub_020b1b38(search->sock, 0) == 0) {
        sub_020bc8bc(connection, 5, data_0212C8FC);
        sub_020b4ebc(connection, 3, 1);
        return 3;
    }
    host = sub_0208de2c(data_0212C5CC);
    if (host == NULL) {
        sub_020bc8bc(connection, 5, data_0212C930);
        sub_020b4ebc(connection, 3, 1);
        return 3;
    }
    {
        SOCSockAddrIn_ address = { 0 };

        address.family = 2;
        address.addr = *(u32 *)host->addrList[0];
        if (!(address.addr != 0)) {
            sub_02019ad4(data_0212C960, data_0212C63C, 0, 0x59);
        }
        address.port = 0xcd74;
        if (sub_020b16a0(search->sock, &address, 8) == -1) {
            error = sub_020b14e4(search->sock);
            if (error != -6 && error != -26 && error != -76) {
                sub_020bc8bc(connection, 5, data_0212C980);
                sub_020b4ebc(connection, 3, 1);
                return 3;
            }
        }
    }
    operation->state = 1;
    return 0;
}
