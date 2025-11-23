/*
	Name:
		session.h

	Description:
		This is the Session-Class which handles the connection
		between 4Story and the Packet Editor.

	Author:
		Tension

	Date:
		13/07/2014
*/
#pragma once
#include "stdafx.h"
#include "packet.h"
#include "blocker.h"
#include "filter.h"
#include "editor.h"
#include "listview.h"

struct PACKETINFO {
	int				id;
	std::string		name;
};


class CSession {
public:
	/* Constructor and Destructor */
	CSession(CListView* listview);
	virtual ~CSession();
public:
	/* Main Variables (Public) */
	static CSession*	instance;	//Instance of the session

public:
	/* Classes to use */
	CBlocker*	blocker;
	CFilter*	filter;
	CEditor*	editor;

private:
	/* Main Variables (Private) */
	SOCKET	socket;					//Socket from the client
	int		recv_seq;				//Receive Sequence
	int		send_seq;				//Send Sequence
	int		keytable[14];			//Crypto-Key
	bool	hook_send, hook_recv;	//If it's true the functions will use the custom way
	bool	isrunning;				//If it's true the logger will add the packets
	bool	issending;				//If it's true the editor will send the packets 
	bool	brutepacket;			//If it's true the packet will be bruteforced.
	CListView* packetview;
	std::vector<CPacket*>		packetlist;	//List of all packets logged
	std::vector<CPacket*>		sendlist;	//Packets which should be send to the server
	std::vector<PACKETINFO*>	packetinfo; //List with all packet IDs.

public:
	/* Main Functions */
	void	Init();
	void	HookFunctions();

	/* Set */
	void	SetSending(bool allow);
	void	SetRunning(bool allow);
	void	SetSendHook(bool allow);
	void	SetRecvHook(bool allow);
	void	SetPacket(int index, CPacket* packet);

	/* Get */
	bool		GetSending();
	bool		GetRunning();
	bool		GetSendHook();
	bool		GetRecvHook();
	bool		GetPacket(CPacket*& packet, int index);
	int			GetInfoCount();
	PACKETINFO*	GetPacketInfo(int index);
	int*		GetKeyTable();

	/* Send Packets */
	void	SendPacket(CPacket* packet);
	void	SendPacketList();

	/* Edit Packets */
	void	AddEditPacket(CPacket* packet, int time); // 0 for recv
	bool	RemoveEditPacket(int index, int type);
	void	ClearEditPackets(int type);

	/* Handle Packets*/
	void	AddPacket(CPacket* packet, int seq, int updatepos);
	void	ClearPackets();

	/* Parse Packet */
	void			LoadIDs();
	std::string		IDToPacket(short id);
	short			PacketToID(std::string name);

private:
	/* Functions to Hook */
	typedef int(WINAPI* t_send)(SOCKET s, const char* buf, int len, int flags);
	typedef int(WINAPI* t_recv)(SOCKET s, char* buf, int len, int flags);

	t_send  m_send;
	t_recv	m_recv;

public:
	/* Functions to Hook */
	static int WINAPI d_send(SOCKET s, const char* buf, int len, int flags);
	static int WINAPI d_recv(SOCKET s, char* buf, int len, int flags);
};