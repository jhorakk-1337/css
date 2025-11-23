#include "listview.h"

void CListView::AddColumn(std::string Text, int Width, int nSubItem) {
	LVCOLUMN lvc;
	wchar_t* wcBuffer = new wchar_t[MAX_PATH];
	mbstowcs(wcBuffer, Text.c_str(), MAX_PATH);
	lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT | LVCF_SUBITEM;
	lvc.fmt = LVCFMT_LEFT;
	lvc.cx = Width;
	lvc.cchTextMax = MAX_PATH;
	lvc.pszText = wcBuffer;
	lvc.iSubItem = nSubItem;
	SendMessage(hWnd, LVM_INSERTCOLUMN, 0, (WPARAM)&lvc);
}

void CListView::SetItem(std::string Text, int nRow, int nCol) {
	LVITEM lvi;
	wchar_t* wcBuffer = new wchar_t[MAX_PATH];
	mbstowcs(wcBuffer, Text.c_str(), MAX_PATH);
	lvi.mask = LVIF_TEXT;
	lvi.iItem = nRow;
	lvi.cchTextMax = MAX_PATH;
	lvi.pszText = wcBuffer;
	lvi.iSubItem = nCol;
	if (nCol > 0)
		SendMessage(hWnd, LVM_SETITEM, 0, (WPARAM)&lvi);
	else
		SendMessage(hWnd, LVM_INSERTITEM, 0, (WPARAM)&lvi);
}

std::string CListView::GetText(int nSubItem) {
	LVITEM lvi;
	wchar_t* wcBuffer = new wchar_t[MAX_PATH];
	char* cBuffer = new char[MAX_PATH];
	int nItem = (int)SendMessage(hWnd, LVM_GETNEXTITEM, (WPARAM)-1, (LPARAM)LVNI_SELECTED);
	lvi.mask = LVIF_TEXT;
	lvi.iItem = nItem;
	lvi.iSubItem = nSubItem;
	lvi.cchTextMax = MAX_PATH;
	lvi.pszText = wcBuffer;
	ListView_GetItem(hWnd, &lvi);
	wcstombs(cBuffer, wcBuffer, MAX_PATH);
	return std::string(cBuffer);
}

int	CListView::GetIndex() {
	return (int)SendMessage(hWnd, LVM_GETNEXTITEM, (WPARAM)-1, (LPARAM)LVNI_SELECTED);
}

void CListView::RemoveItem(int index) {
	ListView_DeleteItem(hWnd, index);
}

void CListView::Clear() {
	ListView_DeleteAllItems(hWnd);
}

int CListView::GetCount() {
	return ListView_GetItemCount(hWnd);
}
