#pragma once
#include "stdafx.h"

class CComboBox {
private:
	HWND hWnd;

public:
	CComboBox(HWND hCombo) : hWnd(hCombo) {};
	virtual ~CComboBox() { delete hWnd; };

	void		AddItem(std::string Text);
	void		RemoveItem(int Index);
	void		Clear();

	void		SetSelection(int Index);

	int			GetCount();
	int			GetSelection();
	std::string	GetSelectedText();
};