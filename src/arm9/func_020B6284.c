#include "types.h"

/* GameSpy GP: gpiStartConnect (older TCP version: a listening peer socket instead of the UDP engine,
   host name always resolved, assert on the address) */
typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} SOCSockAddrIn;

typedef struct {
    char *name;
    char **aliases;
    s16 addrType;
    s16 length;
    char **addrList;
} SOCHostEnt;

typedef struct {
    u8 pad0[0x10c];
    s32 firewall;
    u8 pad110[0x1d4 - 0x110];
    s32 cmSocket;
    s32 connectState;
    u8 pad1dc[0x204 - 0x1dc];
    s32 peerSocket;
    s32 peerPort;
} GPIConnection;

typedef struct {
    u8 pad0[0x14];
    s32 state;
} GPIOperation;

extern char data_0212BAFC[];
extern char data_0212BB9C[];
extern char data_0212BDD0[];
extern char data_0212BDF8[];
extern char data_0212BE2C[];
extern char data_0212BE54[];
extern char data_0212BE80[];
extern char data_0212BEB0[];
extern char data_0212BEE4[];
extern char data_0212BF04[];

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b1774(s32, s32, s32);
s32 sub_020b1b38(s32, s32);
s32 sub_020b16e4(s32, SOCSockAddrIn *, s32);
s32 sub_020b1684(s32, s32);
s32 sub_020b1518(s32, SOCSockAddrIn *, s32 *);
SOCHostEnt *sub_0208de2c(const char *);
s32 sub_020b16a0(s32, SOCSockAddrIn *, s32);
s32 sub_020b14e4(s32);
void sub_020bc8bc(GPIConnection **, s32, char *);
void sub_020b4ebc(GPIConnection **, s32, s32);

s32 func_arm9_020B6284(GPIConnection **connection, GPIOperation *operation)
{
    GPIConnection *iconnection = *connection;
    SOCSockAddrIn address;
    s32 len;
    s32 error;
    SOCHostEnt *host;

    if (!iconnection->firewall) {
        iconnection->peerSocket = sub_020b1774(2, 1, 0);
        if (iconnection->peerSocket == -1) {
            sub_020bc8bc(connection, 5, data_0212BDD0);
            sub_020b4ebc(connection, 3, 1);
            return 3;
        }
        if (!sub_020b1b38(iconnection->peerSocket, 0)) {
            sub_020bc8bc(connection, 5, data_0212BDF8);
            sub_020b4ebc(connection, 3, 1);
            return 3;
        }
        {
            __clear(&address, sizeof(address));
            address.family = 2;
            if (sub_020b16e4(iconnection->peerSocket, &address, sizeof(address)) == -1) {
                sub_020bc8bc(connection, 5, data_0212BE2C);
                sub_020b4ebc(connection, 3, 1);
                return 3;
            }
            if (sub_020b1684(iconnection->peerSocket, 5) == -1) {
                sub_020bc8bc(connection, 5, data_0212BE54);
                sub_020b4ebc(connection, 3, 1);
                return 3;
            }
            len = sizeof(address);
            if (sub_020b1518(iconnection->peerSocket, &address, &len) == -1) {
                sub_020bc8bc(connection, 5, data_0212BE80);
                sub_020b4ebc(connection, 3, 1);
                return 3;
            }
            iconnection->peerPort = address.port;
        }
    } else {
        iconnection->peerSocket = -1;
        iconnection->peerPort = 0;
    }
    iconnection->cmSocket = sub_020b1774(2, 1, 0);
    if (iconnection->cmSocket == -1) {
        sub_020bc8bc(connection, 5, data_0212BDD0);
        sub_020b4ebc(connection, 3, 1);
        return 3;
    }
    if (!sub_020b1b38(iconnection->cmSocket, 0)) {
        sub_020bc8bc(connection, 5, data_0212BDF8);
        sub_020b4ebc(connection, 3, 1);
        return 3;
    }
    host = sub_0208de2c(data_0212BAFC);
    if (host == NULL) {
        sub_020bc8bc(connection, 5, data_0212BEB0);
        sub_020b4ebc(connection, 3, 1);
        return 3;
    }
    {
        __clear(&address, sizeof(address));
        address.family = 2;
        address.addr = *(u32 *)host->addrList[0];
        if (!(address.addr != 0)) {
            sub_02019ad4(data_0212BEE4, data_0212BB9C, 0, 0x90);
        }
        address.port = 0xcc74;
        if (sub_020b16a0(iconnection->cmSocket, &address, sizeof(address)) == -1) {
            error = sub_020b14e4(iconnection->cmSocket);
            if (error != -6 && error != -26 && error != -76) {
                sub_020bc8bc(connection, 5, data_0212BF04);
                sub_020b4ebc(connection, 3, 1);
                return 3;
            }
        }
    }
    operation->state = 1;
    iconnection->connectState = 1;
    return 0;
}
