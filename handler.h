/*
	Name:
		handler.h

	Description:
		This is the Handler-Class which handles the session, packets
		hooks etc.

	Author:
		Tension

	Date:
		13/07/2014
*/
#pragma once
#include "stdafx.h"
#include "session.h"
#include "packet.h"
#include "file.h"
#include "listview.h"
#include "combo.h"
#include "listbox.h"

class CHandler {
public:
	/* Constructor and Destructor */
	CHandler(CListView* list);
	virtual ~CHandler();

public:
	/* Main Variables Public */
	

public:
	/* Main Variables Private */
	CSession*	session;				//Session of the client;
	CSession*	isession;				//Sesion instance
	CFile*		file;					//File Handler;

public:
	/* Main Functions (Public) */

	void		SetRunning(bool allow);
	bool		GetRunning();

	bool		ExportPacket(int index, const std::string filename);
	bool		ImportPacket(CPacket*& packet, const std::string filename);

private:
	/* Main Functions (Private) */
	static void		StartHookThread(void* param);
	void			HookThread();
	
};
