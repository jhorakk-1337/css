#include "combo.h"

void		CComboBox::AddItem(std::string Text) {
	SendMessageA(hWnd, CB_ADDSTRING, 0, (LPARAM)Text.c_str());
}
void		CComboBox::RemoveItem(int Index) {
	int Cnt = GetCount();
	if (Index >= 0 && Index < Cnt)
		SendMessageA(hWnd, CB_DELETESTRING, (WPARAM)Index, 0);
}
void		CComboBox::Clear() {
	SendMessageA(hWnd, CB_RESETCONTENT, 0, 0);
}

void		CComboBox::SetSelection(int Index) {
	SendMessageA(hWnd, CB_SETCURSEL, Index, 0);
}

int			CComboBox::GetCount() {
	return SendMessageA(hWnd, CB_GETCOUNT, 0, 0);
}
int			CComboBox::GetSelection() {
	return SendMessageA(hWnd, CB_GETCURSEL, 0, 0);
}
std::string	CComboBox::GetSelectedText() {
	char* Text = new char[MAX_PATH];
	GetWindowTextA(hWnd, Text, MAX_PATH);
	return Text;
}