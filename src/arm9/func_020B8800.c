#include "types.h"

/* GameSpy GP: gpiFailedOpCallback (older version: asserts, five operation types, assert in default) */
typedef struct {
    void *callback;
    void *param;
} GPICallback;

typedef struct {
    s32 type;
    u8 pad4[8];
    GPICallback callback;
    u8 pad14[8];
    s32 result;
} GPIOperation;

typedef struct {
    u8 pad0[0x1a0];
    s32 profileid;
    u8 pad1a4[0x418 - 0x1a4];
    s32 errorCode;
} GPIConnection;

typedef struct {
    s32 result;
    s32 profile;
    u8 pad8[0x18];
} GPConnectResponseArg;

typedef struct {
    s32 result;
    s32 profile;
} GPNewProfileResponseArg;

typedef struct {
    s32 result;
    u8 pad4[0x200];
} GPGetInfoResponseArg;

typedef struct {
    s32 result;
    s32 numMatches;
    s32 more;
    void *matches;
} GPProfileSearchResponseArg;

typedef struct {
    s32 result;
} GPDeleteProfileResponseArg;

extern char data_0212C2C0[];
extern char data_0212C2C4[];
extern char data_0212C2F4[];
extern char data_0212C304[];
extern char data_0212C318[];
extern char data_0212C32C[];

void sub_02019ad4(void *, void *, s32, s32);
void *sub_0209ba14(u32);
void sub_020bc8a8(GPIConnection **, char *);
void sub_0201a154(void *, s32, u32);
s32 sub_020b4e10(GPIConnection **, GPICallback, void *, const GPIOperation *, s32);

s32 func_arm9_020B8800(GPIConnection **connection, const GPIOperation *operation)
{
    GPIConnection *iconnection = *connection;
    GPICallback callback;
    int result;

    if (!(connection != NULL)) {
        sub_02019ad4(data_0212C304, data_0212C2C4, 0, 0x22);
    }
    if (!(*connection != NULL)) {
        sub_02019ad4(data_0212C318, data_0212C2C4, 0, 0x23);
    }
    if (!(operation != NULL)) {
        sub_02019ad4(data_0212C32C, data_0212C2C4, 0, 0x24);
    }
    callback = operation->callback;
    if (callback.callback != NULL) {
        switch (operation->type) {
        case 0: {
            GPConnectResponseArg *arg = sub_0209ba14(sizeof(GPConnectResponseArg));

            if (arg == NULL) {
                sub_020bc8a8(connection, data_0212C2F4);
                return 1;
            }
            sub_0201a154(arg, 0, sizeof(GPConnectResponseArg));
            arg->result = operation->result;
            if (iconnection->errorCode == 0x201) {
                arg->profile = iconnection->profileid;
                iconnection->profileid = 0;
            }
            result = sub_020b4e10(connection, callback, arg, operation, 0);
            if (result != 0) {
                return result;
            }
            break;
        }
        case 1: {
            GPNewProfileResponseArg *arg = sub_0209ba14(sizeof(GPNewProfileResponseArg));

            if (arg == NULL) {
                sub_020bc8a8(connection, data_0212C2F4);
                return 1;
            }
            __builtin__clear(arg, sizeof(GPNewProfileResponseArg));
            arg->result = operation->result;
            result = sub_020b4e10(connection, callback, arg, operation, 0);
            if (result != 0) {
                return result;
            }
            break;
        }
        case 2: {
            GPGetInfoResponseArg *arg = sub_0209ba14(sizeof(GPGetInfoResponseArg));

            if (arg == NULL) {
                sub_020bc8a8(connection, data_0212C2F4);
                return 1;
            }
            sub_0201a154(arg, 0, sizeof(GPGetInfoResponseArg));
            arg->result = operation->result;
            result = sub_020b4e10(connection, callback, arg, operation, 0);
            if (result != 0) {
                return result;
            }
            break;
        }
        case 3: {
            GPProfileSearchResponseArg *arg = sub_0209ba14(sizeof(GPProfileSearchResponseArg));

            if (arg == NULL) {
                sub_020bc8a8(connection, data_0212C2F4);
                return 1;
            }
            __builtin__clear(arg, sizeof(GPProfileSearchResponseArg));
            arg->result = operation->result;
            arg->matches = NULL;
            result = sub_020b4e10(connection, callback, arg, operation, 0);
            if (result != 0) {
                return result;
            }
            break;
        }
        case 4: {
            GPDeleteProfileResponseArg *arg = sub_0209ba14(sizeof(GPDeleteProfileResponseArg));

            if (arg == NULL) {
                sub_020bc8a8(connection, data_0212C2F4);
                return 1;
            }
            __builtin__clear(arg, sizeof(GPDeleteProfileResponseArg));
            arg->result = operation->result;
            result = sub_020b4e10(connection, callback, arg, operation, 0);
            if (result != 0) {
                return result;
            }
            break;
        }
        default:
            sub_02019ad4(data_0212C2C0, data_0212C2C4, 0, 0x6b);
            break;
        }
    }
    return 0;
}
