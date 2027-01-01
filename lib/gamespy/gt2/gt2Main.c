/* gt2Main of the GameSpy GT2 SDK in NitroDWC: socket and connection entry points. Dawn has an older version.
 * Public code: ntrtwl, NitroDWC/libraries/gs/gt2/gt2Main.c.
 * Changes: 0x020BEE44 gt2CloseAllConnectionsHard has no calling_closeall guard (the ROM only calls TableMapSafe, 0x1C
 * bytes, and gt2CloseSocket calls it); gt2CloseAllConnections and its map function are not in the ROM (#if 0).
 * gt2SetConnectionData (0x020BEDB4): line 412, no function name and "gt2Main.c" in the assert, as in the ROM (020BEDC8 to 020BEDD4).
 * Name of 0x020BEE10 gt2GetLocalPort: gt2GetRemotePort compiles to the same code, but both callers give the socket.
 * gt2GetConnectionData (0x020BED80) belongs to this file (its assert names "gt2Main.c"): line 419 (ROM 020BED9C).
 * This copy replaces arm9_020bedf0.c, whose range started at 0x020BEDB4. */
/*
GameSpy GT2 SDK
Dan "Mr. Pants" Schoenblum
dan@gamespy.com

Copyright 2002 GameSpy Industries, Inc

devsupport@gamespy.com
*/

#include "gs/gt2/gt2Main.h"
#include "gs/gt2/gt2Socket.h"
#include "gs/gt2/gt2Connection.h"
#include "gs/gt2/gt2Message.h"
#include "gs/gt2/gt2Callback.h"
#include "gs/gt2/gt2Filter.h"
#include "gs/gt2/gt2Utility.h"

#undef assertWithLine
#define assertWithLine(condition, line) ((condition) ? ((void) 0) : __msl_assertion_failed(#condition, "gt2Main.c", NULL, line))

#define GTI2_INVALID_IP_MASK     0xE0000000

/*********************
** SOCKET FUNCTIONS **
*********************/

GT2Result gt2CreateSocket
(
	GT2Socket * socket,
	const char * localAddress,
	int outgoingBufferSize,
	int incomingBufferSize,
	gt2SocketErrorCallback callback
)
{
	return gti2CreateSocket(socket, localAddress, outgoingBufferSize, incomingBufferSize, callback);
}


void gt2CloseSocket(GT2Socket socket)
{
	// hard close the connections
	gt2CloseAllConnectionsHard(socket);

	// close the socket
	gti2CloseSocket(socket);
}

void gt2Think(GT2Socket socket)
{
	// check for incoming messages
	if(!gti2ReceiveMessages(socket))
		return;

	// let the connections think
	if(!gti2SocketConnectionsThink(socket))
		return;
	
	// free closed connections
	gti2FreeClosedConnections(socket);
}

GT2Result gt2SendRawUDP
(
	GT2Socket socket,
	const char * remoteAddress,
	const GT2Byte * message,
	int len
)
{
	unsigned int ip;
	unsigned short port;

	// get the ip and port
	if(!gt2StringToAddress(remoteAddress, &ip, &port) || !port)
		return GT2AddressError;

	// check for invalid IP ranges
	// class D (224-239.*, multicast) and class E (240-255.*, experimental)
	if((ntohl(ip) & GTI2_INVALID_IP_MASK) == GTI2_INVALID_IP_MASK)
		return GT2AddressError;

	// check if this is for broadcast
	if(!ip)
	{
		// check if broadcast is enable
		if(!socket->broadcastEnabled)
		{
			if(!SetSockBroadcast(socket->socket))
				return GT2NetworkError;
			socket->broadcastEnabled = GT2True;
		}

		// set the broadcast ip
		ip = gsiGetBroadcastIP();
	}

	// send the datagram
	gti2SocketSend(socket, ip, port, message, len);

	return GT2Success;
}

/*********************
** LISTEN FUNCTIONS **
*********************/

void gt2Listen(GT2Socket socket, gt2ConnectAttemptCallback callback)
{
	gti2Listen(socket, callback);
}

GT2Bool gt2Accept(GT2Connection connection, GT2ConnectionCallbacks * callbacks)
{
	return gti2AcceptConnection(connection, callbacks);
}

void gt2Reject(GT2Connection connection, const GT2Byte * message, int len)
{
	gti2RejectConnection(connection, message, len);
}

/*************************
** CONNECTION FUNCTIONS **
*************************/

GT2Result gt2Connect
(
	GT2Socket socket,
	GT2Connection * connection,
	const char * remoteAddress,
	const GT2Byte * message,
	int len,
	int timeout,
	GT2ConnectionCallbacks * callbacks,
	GT2Bool blocking
)
{
	GT2Connection connectionTemp;
	GT2Result result;
	GT2Bool done;
	unsigned int ip;
	unsigned short port;

	{
		// get the ip and port
		if(!gt2StringToAddress(remoteAddress, &ip, &port) || !ip || !port)
			return GT2AddressError;
	}

	// check for invalid IP ranges
	// class D (224-239.*, multicast) and class E (240-255.*, experimental)
	if((ntohl(ip) & GTI2_INVALID_IP_MASK) == GTI2_INVALID_IP_MASK)
		return GT2AddressError;

	// create the connection object
	result = gti2NewOutgoingConnection(socket, &connectionTemp, ip, port);
	if(result)
		return result;

	// save the timeout value
	connectionTemp->timeout = (unsigned int)timeout;

	// initiate the connection attempt
	result = gti2StartConnectionAttempt(connectionTemp, message, len, callbacks);
	if(result)
	{
		gti2FreeSocketConnection(connectionTemp);
		return result;
	}

	// if not blocking, return now
	if(!blocking)
	{
		if(connection)
			*connection = connectionTemp;
		return GT2Success;
	}

	// we're not really in a callback, but this will prevent the connection
	// from being freed before the loop finishes.
	connectionTemp->callbackLevel++;

	// if blocking, loop until the connect attempt is done
	do
	{
		// think
		gt2Think(socket);

		// check if we're done
		done = (connectionTemp->state >= GTI2Connected);

		// if we're not done, take a rest
		if(!done)
			msleep(1);
	} while(!done);

	// bring the callback level back down
	connectionTemp->callbackLevel--;

	// is it success?
	if(connectionTemp->state == GTI2Connected)
		*connection = connectionTemp;

	return connectionTemp->connectionResult;
}

void gt2Send
(
	GT2Connection connection,
	const GT2Byte * message,
	int len,
	GT2Bool reliable
)
{
	// can't send a message if not connected
	if(connection->state != GTI2Connected)
		return;

	// check the message and len
	gti2MessageCheck(&message, &len);
	
		
	// do we need to filter it?
	if(ArrayLength(connection->sendFilters))
	{
		gti2SendFilterCallback(connection, 0, message, len, reliable);
		return;
	}

	gti2Send(connection, message, len, reliable);
}

void gt2Ping(GT2Connection connection)
{
	gti2SendPing(connection);
}

void gt2CloseConnection(GT2Connection connection)
{
	gti2CloseConnection(connection, GT2False);
}

void gt2CloseConnectionHard(GT2Connection connection)
{
	gti2CloseConnection(connection, GT2True);
}

#if 0 /* not in the ROM */
static void gti2CloseAllConnectionsMap(void * elem, void * clientData)
{
	gt2CloseConnection(*(GT2Connection *)elem);

	GSI_UNUSED(clientData);
}

void gt2CloseAllConnections(GT2Socket socket)
{
	TableMapSafe(socket->connections, gti2CloseAllConnectionsMap, NULL);
}
#endif

static void gti2CloseAllConnectionsHardMap(void * elem, void * clientData)
{
	gt2CloseConnectionHard(*(GT2Connection *)elem);
	
	GSI_UNUSED(clientData);
}

void gt2CloseAllConnectionsHard(GT2Socket socket)
{
	TableMapSafe(socket->connections, gti2CloseAllConnectionsHardMap, NULL);
}

/*************************
** MESSAGE CONFIRMATION **
*************************/
GT2MessageID gt2GetLastSentMessageID(GT2Connection connection)
{
	return (GT2MessageID)(connection->serialNumber - 1);
}

GT2Bool gt2WasMessageIDConfirmed(GT2Connection connection, GT2MessageID messageID)
{
	return gti2WasMessageIDConfirmed(connection, messageID);
}

/*********************
** FILTER FUNCTIONS **
*********************/

GT2Bool gt2AddSendFilter(GT2Connection connection, gt2SendFilterCallback callback)
{
	return gti2AddSendFilter(connection, callback);
}

void gt2RemoveSendFilter(GT2Connection connection, gt2SendFilterCallback callback)
{
	gti2RemoveSendFilter(connection, callback);
}

void gt2FilteredSend(GT2Connection connection, int filterID, const GT2Byte * message, int len, GT2Bool reliable)
{
	gti2FilteredSend(connection, filterID, message, len, reliable);
}

GT2Bool gt2AddReceiveFilter(GT2Connection connection, gt2ReceiveFilterCallback callback)
{
	return gti2AddReceiveFilter(connection, callback);
}

void gt2RemoveReceiveFilter(GT2Connection connection, gt2ReceiveFilterCallback callback)
{
	gti2RemoveReceiveFilter(connection, callback);
}

void gt2FilteredReceive(GT2Connection connection, int filterID, GT2Byte * message, int len, GT2Bool reliable)
{
	gti2FilteredReceive(connection, filterID, message, len, reliable);
}

/*******************
** INFO FUNCTIONS **
*******************/

GT2Socket gt2GetConnectionSocket(GT2Connection connection)
{
	return connection->socket;
}

GT2ConnectionState gt2GetConnectionState(GT2Connection connection)
{
	if(connection->state < GTI2Connected)
		return GT2Connecting;
	if(connection->state == GTI2Connected)
		return GT2Connected;
	if(connection->state == GTI2Closing)
		return GT2Closing;
	return GT2Closed;
}

unsigned int gt2GetRemoteIP(GT2Connection connection)
{
	return connection->ip;
}

unsigned short gt2GetRemotePort(GT2Connection connection)
{
	return connection->port;
}

unsigned int gt2GetLocalIP(GT2Socket socket)
{
	return socket->ip;
}

unsigned short gt2GetLocalPort(GT2Socket socket)
{
	return socket->port;
}

int gt2GetIncomingBufferSize(GT2Connection connection)
{
	return connection->incomingBuffer.size;
}

int gt2GetIncomingBufferFreeSpace(GT2Connection connection)
{
	return (connection->incomingBuffer.size - connection->incomingBuffer.len);
}

int gt2GetOutgoingBufferSize(GT2Connection connection)
{
	return connection->outgoingBuffer.size;
}

int gt2GetOutgoingBufferFreeSpace(GT2Connection connection)
{
	return (connection->outgoingBuffer.size - connection->outgoingBuffer.len);
}

/*****************************
** SOCKET SHARING FUNCTIONS **
*****************************/

SOCKET gt2GetSocketSOCKET(GT2Socket socket)
{
	return socket->socket;
}

void gt2SetUnrecognizedMessageCallback(GT2Socket socket, gt2UnrecognizedMessageCallback callback)
{
	socket->unrecognizedMessageCallback = callback;
}

/************************
** USER DATA FUNCTIONS **
************************/

void gt2SetSocketData(GT2Socket socket, void * data)
{
	assert(socket);

	socket->data = data;
}

void * gt2GetSocketData(GT2Socket socket)
{
	assert(socket);

	return socket->data;
}

void gt2SetConnectionData(GT2Connection connection, void * data)
{
	assertWithLine(connection, 412);

	connection->data = data;
}

void * gt2GetConnectionData(GT2Connection connection)
{
	assertWithLine(connection, 419);

	return connection->data;
}

/*******************
** DUMP FUNCTIONS **
*******************/

#if 0 /* not in this file of the ROM: the name belongs to the 8 bytes at 0x020AC6C0, which have the same code */
void gt2SetSendDump(GT2Socket socket, gt2DumpCallback callback)
{
	socket->sendDumpCallback = callback;
}
#endif

void gt2SetReceiveDump(GT2Socket socket, gt2DumpCallback callback)
{
	socket->receiveDumpCallback = callback;
}
