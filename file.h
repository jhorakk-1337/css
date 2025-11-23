/*
	Name:
		file.h

	Description:
		Exports and imports packets

	Author:
		Tension

	Date:
		14/07/2014
*/


#pragma once
#include "stdafx.h"
#include "packet.h"

class CFile {
public:
	/* Constructor and Destructor */
	CFile();
	virtual ~CFile();

public:
	/* Main Functions (Public) */
	bool		ExportPacket(CPacket* packet, const std::string filename);
	bool		ImportPacket(CPacket*& packet, const std::string filename);

};