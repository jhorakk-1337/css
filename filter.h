/*
	Name:
		filter.h

	Description:
		Contains and handles the filter for the packets

	Author:
		Tension

	Date:
		14/07/2014
*/

#pragma once
#include "stdafx.h"

class CFilter {
public:
	/* Constructor and Destructor */
	CFilter();
	virtual ~CFilter();

private:
	/* Main Variables (Private) */
	int		filter_type;				//0=ignore, 1=allow only
	bool	filter_active;				//If the logger should log the filtered packets or not
	bool	allow_send, allow_recv;		//If the logger should log the sent and received packets


	std::vector<short>		filterlist;

public:
	/* Main Functions */
	bool	AddID(short id);

	bool	RemoveID(short id);
	bool	RemoveID(int index);

	bool	FindID(short id);

	void	Clear();

	/* Set */
	void	SetType(int type);
	void	SetActive(bool allow);
	void	SetSend(bool allow);
	void	SetReceive(bool allow);

	/* Get */
	int		GetType();
	bool	GetActive();
	bool	GetSend();
	bool	GetReceive();
};
