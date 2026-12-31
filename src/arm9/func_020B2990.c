#include "types.h"

/* GameSpy GP: gpiProcess (older version: no gpiReset after the fatal-error disconnect) */
typedef struct GPIOperation {
    u8 pad0[0x1c];
    s32 result;
    struct GPIOperation *pnext;
} GPIOperation;

typedef struct {
    u8 pad0[0x1d8];
    u32 connectState;
    u8 pad1dc[0x41c - 0x1dc];
    s32 fatalError;
    u8 pad420[4];
    GPIOperation *operationList;
} GPIConnection;

extern char data_0212B53C[];
extern char data_0212B634[];
extern char data_0212B63C[];

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b523c(GPIConnection **);
void sub_020b1c0c(s32);
s32 sub_020b85f4(GPIConnection **, GPIOperation **, s32);
s32 sub_020b2b4c(GPIConnection **);
s32 sub_020b9118(GPIConnection **);
s32 sub_020ba330(GPIConnection **);
void sub_020b8800(GPIConnection **, GPIOperation *);
void sub_020b8640(GPIConnection **, GPIOperation *);
s32 sub_020b4b2c(GPIConnection **, s32);
void sub_020b4fb0(GPIConnection **, s32);

s32 func_arm9_020B2990(GPIConnection **connection, s32 blockingOperationID)
{
    GPIConnection *iconnection = *connection;
    GPIOperation *operation;
    GPIOperation *delOperation;
    s32 result = 0;
    s32 loop;
    s32 callbackResult;

    if (!(iconnection->connectState <= 4)) {
        sub_02019ad4(data_0212B53C, data_0212B634, 0, 0x1b5);
    }
    if (iconnection->connectState == 1) {
        do {
            result = sub_020b523c(connection);
            loop = result == 0 && blockingOperationID != 0 && iconnection->connectState == 1;
            if (loop) {
                sub_020b1c0c(10);
            }
        } while (loop);
        if (result != 0) {
            if (sub_020b85f4(connection, &operation, 1)) {
                operation->result = 4;
            } else {
                sub_02019ad4(data_0212B63C, data_0212B634, 0, 0x1db);
            }
        }
    }
    if (iconnection->connectState == 2 || iconnection->connectState == 3) {
        if (result == 0) {
            result = sub_020b2b4c(connection);
        }
        if (result == 0) {
            result = sub_020b9118(connection);
        }
    }
    if (result == 0) {
        result = sub_020ba330(connection);
    }
    operation = iconnection->operationList;
    while (operation != NULL) {
        if (operation->result != 0) {
            sub_020b8800(connection, operation);
            delOperation = operation;
            operation = operation->pnext;
            sub_020b8640(connection, delOperation);
        } else {
            operation = operation->pnext;
        }
    }
    callbackResult = sub_020b4b2c(connection, blockingOperationID);
    if (callbackResult != 0) {
        return callbackResult;
    }
    if (iconnection->fatalError) {
        sub_020b4fb0(connection, 0);
    }
    return result;
}
