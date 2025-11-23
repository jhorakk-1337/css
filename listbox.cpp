#include "listbox.h"

void		CListBox::AddItem(std::string Text) {
	SendMessageA(hWnd, LB_ADDSTRING, 0, (LPARAM)Text.c_str());
}
void		CListBox::RemoveItem(int Index) {
	int Cnt = GetCount();
	if (Index >= 0 && Index < Cnt)
		SendMessageA(hWnd, LB_DELETESTRING, (WPARAM)Index, 0);
}
void		CListBox::Clear() {
	SendMessageA(hWnd, LB_RESETCONTENT, 0, 0);
}

int			CListBox::GetCount() {
	return SendMessageA(hWnd, LB_GETCOUNT, 0, 0);
}
int			CListBox::GetSelection() {
	return SendMessageA(hWnd, LB_GETCURSEL, 0, 0);
}
std::string	CListBox::GetSelectedText() {
	char* Text = new char[MAX_PATH];
	int Index = GetSelection();
	SendMessageA(hWnd, LB_GETTEXT, (WPARAM)Index, (LPARAM)Text);
	return Text;
}