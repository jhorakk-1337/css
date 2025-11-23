/*
	Name:
		blocker.h

	Description:
		Containts the list with the blocket packets and handles it

	Author:
		Tension

	Date:
		14/07/2014
*/

#pragma once
#include "stdafx.h"
#include "packet.h"


class CBlocker {
public:
	/* Constructor and Destructor*/
	CBlocker();
	virtual ~CBlocker();

private:
	/* Main Variables (Private) */
	std::vector<short>		blocklist;

public:
	/* Main Functions */
	bool		AddID(short id);
	
	bool		RemoveID(short id);
	bool		RemoveID(int index);

	bool		FindID(short id);
	short		GetID(int index);

	void		Clear();
};