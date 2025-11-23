/*
	Name:
		editor.h

	Description:
		Handles the edited packets

	Author:
		Tension

	Date:
		16/07/2014
*/
#pragma once
#include "stdafx.h"
#include "packet.h"

#define	SENDPACK	std::pair<CPacket*, int>
#define	RECVPACK	std::pair<short, CPacket*>
class CEditor {
public:
	/* Constructor and Destructor */
	CEditor();
	virtual ~CEditor();

public:
	/* Main Functions */
	void		SendAddPacket(CPacket* packet, int time);
	bool		SendRemovePacket(int index);
	SENDPACK	SendGetPacket(int index);
	int			SendGetCount();
	void		SendClear();

	bool		RecvAddPacket(short id, CPacket* packet);
	bool		RecvRemovePacket(int index);
	RECVPACK	RecvGetPacket(int index);
	RECVPACK	RecvFindID(short id);
	int			RecvGetCount();
	void		RecvClear();
	
private:
	/* Main Variables */
	std::vector<SENDPACK> sendpackets;
	std::vector<RECVPACK> recvpackets;
};