/*
	Name:
		listview.h

	Description:
		Handles a listview control

	Author:
		Tension

	Note:
		This class is really old, i should update it but i'm too lazy >.<

	Date:
		16/07/2014
*/

#pragma once
#include "stdafx.h"
#include "packet.h"

class CListView {
public:
	/* Constructor and Destructor */
	CListView(HWND list) : hWnd(list) { ListView_SetExtendedListViewStyle(hWnd, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES); };
	virtual ~CListView() { delete hWnd; };
private:
	/* Main Variables (Private) */
	HWND hWnd;

public:
	/* Main Functions (Public) */
	void		AddColumn(std::string Text, int Width, int nSubItem);
	void		SetItem(std::string Text, int nRow, int nCol);
	std::string GetText(int nSubItem);
	int			GetIndex();
	void		RemoveItem(int index);
	void		Clear();
	int			GetCount();
	void		AddPacket(CPacket* packet);
};