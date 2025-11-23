#pragma once
#include "stdafx.h"

class CListBox {
private:
	HWND hWnd;

public:
	CListBox(HWND hList) : hWnd(hList) {};
	virtual ~CListBox() { delete hWnd; };

	void		AddItem(std::string Text);
	void		RemoveItem(int Index);
	void		Clear();

	int			GetCount();
	int			GetSelection();
	std::string	GetSelectedText();
};