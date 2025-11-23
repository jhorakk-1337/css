/*
	4S-PE
	4Story Packet Editor coded in C++ by Tension

	Description:
		This editor allows you to log the packets which the client sends
		and receives to/from the server. You can set a filter which
		helps to log only specific files. This is also includes a packet
		exporter so you can edit the packets. But that's not everyting.
		With this tool you can send custom packets to the server, or let
		received packets being replaced by a custom packet ( if the ID is the same )
		It's coded in C++ ( sorry for my style you may know that my main language is
		ASM ) and everything got reversed and coded by Tension

	Profile:
		http://www.elitepvpers.com/forum/members/5337160--tension.html

	Special Thanks:
		nico_w
		Ende!

	Extra words:
		This may be the last version, because i don't know why i should update this,
		i hope you'll understand the code and can learn from it.

	Regards
		Tension
		( Hobby Reverse Engineer from Germany )
*/


/*

	BIG SORRY FOR MY CODING STYLE IN THIS FILE ESPECIALLY BECAUSE
	IDK WHY JUST FUCKED IT SOMEHOW UP.

*/
#include "stdafx.h"
#include "handler.h";

/* Main Variables */
HMODULE MainModule; //Main Module Handle
CHandler* handler;	//Main Handler for the tool
CSession* session;	//Session from the client

bool			IsOpen = true;
bool			IsSend = false;
OPENFILENAMEA 	ofn;
char*			dir = new char[MAX_PATH];
char*			szFileName = new char[MAX_PATH];

/* DlgMain-Vars */
HWND			DlgMain_Window = NULL;
HANDLE			DlgMain_Handle = NULL;
bool			DlgMain_IsEnabled = false;
HICON			DlgMain_FlagIcons[2];
CListView*		DlgMain_PacketList;
HANDLE			DlgMain_FileHandle;

/* DlgSettings-Vars */
HWND			DlgSettings_Window = NULL;
HANDLE			DlgSettings_Handle = NULL;
bool			DlgSettings_IsEnabled = false;
CComboBox*		DlgSettings_Packets;
CComboBox*		DlgSettings_Types;
CListBox*		DlgSettings_FilteredPackets;

/* DlgBlock-Vars */
HWND			DlgBlock_Window = NULL;
HANDLE			DlgBlock_Handle = NULL;
bool			DlgBlock_IsEnabled = false;
CComboBox*		DlgBlock_Packets;
CListBox*		DlgBlock_BlockedPackets;

/* DlgInject-Vars */
HWND			DlgInject_Window = NULL;
HANDLE			DlgInject_Handle = NULL;
bool			DlgInject_IsEnabled = false;
CListView*		DlgInject_SendPackets;
CListView*		DlgInject_RecvPackets;
CComboBox*		DlgInject_SendCombo;
CComboBox*		DlgInject_RecvCombo;
HANDLE			DlgInject_SendHandle;

char*			DlgInject_RecvName = new char[MAX_PATH];
char*			DlgInject_SendName = new char[MAX_PATH];


/* DlgInfo-Vars */
HWND			DlgInfo_Window = NULL;
HANDLE			DlgInfo_Handle = NULL;
bool			DlgInfo_IsEnabled = false;

/* Threads */
DWORD	WINAPI Thread_HotKey(LPVOID);
DWORD	WINAPI Thread_FileDlg(LPVOID);
DWORD	WINAPI Thread_Send(LPVOID);

/* Dialog-Threads */
DWORD	WINAPI Thread_DlgMain(LPVOID);
DWORD	WINAPI Thread_DlgSettings(LPVOID);
DWORD	WINAPI Thread_DlgBlock(LPVOID);
DWORD	WINAPI Thread_DlgInject(LPVOID);
DWORD	WINAPI Thread_DlgInfo(LPVOID);

/* Dialog-Procedures */
LRESULT CALLBACK DlgProc_Main(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK DlgProc_Settings(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK DlgProc_Block(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK DlgProc_Inject(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK DlgProc_Info(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);

/* Functions */
void HideModule(HINSTANCE hModule);
void ListFiles(CComboBox* box);


/* DllMain */
DWORD WINAPI DllMain(HINSTANCE hInst, DWORD dwReason, LPVOID lpUnknown)
{
	if (dwReason == DLL_PROCESS_ATTACH)
	{
		MainModule = hInst;
		CreateThread(0, 0, &Thread_HotKey, 0, 0, 0);
		if (AllocConsole()) {
			freopen("CONOUT$", "w", stdout);
			SetConsoleTitleA("4Story Packet Editor - Infobox");
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_RED);
		}
	}
	else if (dwReason == DLL_PROCESS_DETACH) {
		FreeConsole();
		CloseHandle(DlgMain_Handle);
		CloseHandle(DlgSettings_Handle);
		CloseHandle(DlgBlock_Handle);
		CloseHandle(DlgInject_Handle);
		CloseHandle(DlgInfo_Handle);
		DestroyWindow(DlgMain_Window);
		DestroyWindow(DlgSettings_Window);
		DestroyWindow(DlgBlock_Window);
		DestroyWindow(DlgInject_Window);
		DestroyWindow(DlgInfo_Window);

		delete handler;

	}
	return 1;
}


/* DlgMain */
DWORD	WINAPI Thread_DlgMain(LPVOID)
{
	DialogBoxA(MainModule, MAKEINTRESOURCEA(IDD_DIALOG_MAIN), 0, reinterpret_cast<DLGPROC>(&DlgProc_Main));
	return 1;
}
LRESULT CALLBACK DlgProc_Main(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	int index, seq;
	CPacket* packet = NULL;
	std::stringstream str = std::stringstream();
	switch (Msg)
	{
	case WM_INITDIALOG:
		DlgMain_Window = hWnd;
		DlgMain_FlagIcons[0] = LoadIconA(MainModule, MAKEINTRESOURCEA(IDI_ICON_START));
		DlgMain_FlagIcons[1] = LoadIconA(MainModule, MAKEINTRESOURCEA(IDI_ICON_STOP));
		DlgMain_PacketList = new CListView(GetDlgItem(hWnd, IDC_LIST_PACKETS));
		
		/* Init the ListControl */
		DlgMain_PacketList->AddColumn("Sequence", 64, 0);
		DlgMain_PacketList->AddColumn("Size", 64, 0);
		DlgMain_PacketList->AddColumn("Type", 64,0);
		DlgMain_PacketList->AddColumn("ID", 160,0);
		handler = new CHandler(DlgMain_PacketList);
		session = handler->isession;

		HideModule(MainModule);

		GetCurrentDirectoryA(MAX_PATH, dir);

		ZeroMemory(&ofn, sizeof(ofn));
		ofn.lStructSize = sizeof(ofn);
		ofn.hwndOwner = DlgMain_Window;
		ofn.lpstrFile = szFileName;
		ofn.lpstrFile[0] = '\0';
		ofn.nMaxFile = MAX_PATH;
		ofn.lpstrFilter = "Packet\0*.pck\0";
		ofn.nFilterIndex = 1;
		ofn.lpstrFileTitle = NULL;
		ofn.nMaxFileTitle = 0;
		ofn.lpstrInitialDir = NULL;
		ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
		break;
	case WM_COMMAND:
		switch (LOWORD(wParam)) {

		case IDC_BTN_START:
			handler->SetRunning(!handler->GetRunning());
			SendDlgItemMessageA(hWnd, IDC_BTN_START, STM_SETICON, (WPARAM)DlgMain_FlagIcons[handler->GetRunning()], 0);
			std::cout << (handler->GetRunning() ? "Started" : "Stopped") << " the logger" << std::endl;
			break;
		case IDC_BTN_CLEAR:
			DlgMain_PacketList->Clear();
			session->ClearPackets();
			break;
		case IDC_BTN_SETTINGS:
			if (DlgSettings_Handle == NULL)
			{

				DlgSettings_Handle = CreateThread(0, 0, &Thread_DlgSettings, 0, 0, 0);
				DlgSettings_IsEnabled = true;
				break;
			}
			DlgSettings_IsEnabled = !DlgSettings_IsEnabled;
			ShowWindow(DlgSettings_Window, DlgSettings_IsEnabled ? SW_SHOW : SW_HIDE);
			break;
		case IDC_BTN_BLOCK:
			if (DlgBlock_Handle == NULL)
			{

				DlgBlock_Handle = CreateThread(0, 0, &Thread_DlgBlock, 0, 0, 0);
				DlgBlock_IsEnabled = true;
				break;
			}
			DlgBlock_IsEnabled = !DlgBlock_IsEnabled;
			ShowWindow(DlgBlock_Window, DlgBlock_IsEnabled ? SW_SHOW : SW_HIDE);
			break;
		case IDC_BTN_INJECT:
			if (DlgInject_Handle == NULL)
			{

				DlgInject_Handle = CreateThread(0, 0, &Thread_DlgInject, 0, 0, 0);
				DlgInject_IsEnabled = true;
				break;
			}
			DlgInject_IsEnabled = !DlgInject_IsEnabled;
			ShowWindow(DlgInject_Window, DlgInject_IsEnabled ? SW_SHOW : SW_HIDE);
			break;
		case IDC_BTN_EXPORT:
			index = DlgMain_PacketList->GetIndex();
			if (session->GetPacket(packet,index)) {
				str.str(std::string());
				str.clear();
				str << dir << "\\Packets\\" << session->IDToPacket(packet->GetID()) << ".pck";
				if (handler->ExportPacket(index, str.str())) {
					std::cout << "Exported Packet!" << std::endl;
				}
				else {
					std::cout << "Failed to export Packet!" << std::endl;
				}
			}
			break;
		case IDC_BTN_BRUTEFORCE:
			index = DlgMain_PacketList->GetIndex();
			if (session->GetPacket(packet, index)) {
				if ((seq = packet->BruteSequence(session->GetKeyTable())) != -1) {
					DlgMain_PacketList->RemoveItem(index);
					session->AddPacket(packet, seq, index);
					session->SetPacket(index, packet);
					std::cout << "Sequence found: " << seq << " (" << session->IDToPacket(packet->GetID()) << ")" << std::endl;
				}
				else {
					std::cout << "Bruteforce failed (Packet is broken)" << std::endl;
				}
			}
			break;
		case IDC_BTN_INFO:
			if (DlgInfo_Handle == NULL)
			{

				DlgInfo_Handle = CreateThread(0, 0, &Thread_DlgInfo, 0, 0, 0);
				DlgInfo_IsEnabled = true;
				break;
			}
			DlgInfo_IsEnabled = !DlgInfo_IsEnabled;
			ShowWindow(DlgInfo_Window, DlgInfo_IsEnabled ? SW_SHOW : SW_HIDE);
			break;
		}
		break;
	case WM_CLOSE:
		DlgMain_IsEnabled = false;
		ShowWindow(hWnd, SW_HIDE);
		break;
	}
	return 0;
}

/* DlgSettings */
DWORD	WINAPI Thread_DlgSettings(LPVOID)
{
	DialogBoxA(MainModule, MAKEINTRESOURCEA(IDD_DIALOG_SETTINGS), 0, reinterpret_cast<DLGPROC>(&DlgProc_Settings));
	return 1;
}
LRESULT CALLBACK DlgProc_Settings(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	PACKETINFO* info;
	std::string text;
	short id;
	int index;
	switch (Msg)
	{
	case WM_INITDIALOG:
		DlgSettings_Window = hWnd;
		DlgSettings_Packets = new CComboBox(GetDlgItem(hWnd, IDC_COMBO_FILTER_PACKETS));
		DlgSettings_Types = new CComboBox(GetDlgItem(hWnd, IDC_COMBO_FILTER_TYPES));
		DlgSettings_FilteredPackets = new CListBox(GetDlgItem(hWnd, IDC_LIST_FILTER));

		/* Set the Checkboxes */
		SendDlgItemMessageA(hWnd, IDC_CHECK_HOOK_SEND, BM_SETCHECK, BST_CHECKED, 1);
		SendDlgItemMessageA(hWnd, IDC_CHECK_HOOK_RECV, BM_SETCHECK, BST_CHECKED, 1);
		SendDlgItemMessageA(hWnd, IDC_CHECK_LOG_SEND, BM_SETCHECK, BST_CHECKED, 1);
		SendDlgItemMessageA(hWnd, IDC_CHECK_LOG_RECV, BM_SETCHECK, BST_CHECKED, 1);

		/* Fill the Packet Combo */
		for (int i = 0; i < session->GetInfoCount(); i++) {
			info = session->GetPacketInfo(i);
			DlgSettings_Packets->AddItem(info->name);
		}
		DlgSettings_Packets->SetSelection(0);

		/* Fill the Type Combo */
		DlgSettings_Types->AddItem("Only");
		DlgSettings_Types->AddItem("Ignore");
		DlgSettings_Types->SetSelection(0);
		break;
	case WM_COMMAND:
		switch (LOWORD(wParam)) {
		case IDC_BUTTON_FILTER_ADD:
			text = DlgSettings_Packets->GetSelectedText();
			id = session->PacketToID(text);
			if (session->filter->AddID(id)) {
				DlgSettings_FilteredPackets->AddItem(text);
			}
			break;
		case IDC_BUTTON_FILTER_REMOVE:
			index = DlgSettings_FilteredPackets->GetSelection();
			if (session->filter->RemoveID(index)) {
				DlgSettings_FilteredPackets->RemoveItem(index);
			}
			break;
		case IDC_BUTTON_FILTER_CLEAR:
			session->filter->Clear();
			DlgSettings_FilteredPackets->Clear();
			break;
		case IDC_BUTTON_SETTINGS_OK:
			session->SetSendHook(SendDlgItemMessageA(hWnd, IDC_CHECK_HOOK_SEND, BM_GETCHECK, 0, 0));
			session->SetRecvHook(SendDlgItemMessageA(hWnd, IDC_CHECK_HOOK_RECV, BM_GETCHECK, 0, 0));
			session->filter->SetSend(SendDlgItemMessageA(hWnd, IDC_CHECK_LOG_SEND, BM_GETCHECK, 0, 0));
			session->filter->SetReceive(SendDlgItemMessageA(hWnd, IDC_CHECK_LOG_RECV, BM_GETCHECK, 0, 0));
			session->filter->SetActive(SendDlgItemMessageA(hWnd, IDC_CHECK_FILTER_ENABLER, BM_GETCHECK, 0, 0));
			session->filter->SetType(DlgSettings_Types->GetSelection());
			DlgSettings_IsEnabled = false;
			ShowWindow(hWnd, SW_HIDE);
			break;
		
		}
		break;
	case WM_CLOSE:
		DlgSettings_IsEnabled = false;
		ShowWindow(hWnd, SW_HIDE);
		break;
	}
	return 0;
}

/* DlgBlock */
DWORD	WINAPI Thread_DlgBlock(LPVOID)
{
	DialogBoxA(MainModule, MAKEINTRESOURCEA(IDD_DIALOG_BLOCK), 0, reinterpret_cast<DLGPROC>(&DlgProc_Block));
	return 1;
}
LRESULT CALLBACK DlgProc_Block(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	PACKETINFO* info;
	std::string text;
	short id;
	int index;
	switch (Msg)
	{
	case WM_INITDIALOG:
		DlgBlock_Window = hWnd;
		DlgBlock_Packets = new CComboBox(GetDlgItem(hWnd, IDC_COMBO_BLOCK));
		DlgBlock_BlockedPackets = new CListBox(GetDlgItem(hWnd, IDC_LIST_BLOCK));
		/* Fill the Packet Combo */
		for (int i = 0; i < session->GetInfoCount(); i++) {
			info = session->GetPacketInfo(i);
			DlgBlock_Packets->AddItem(info->name);
		}
		DlgBlock_Packets->SetSelection(0);
		break;
	case WM_COMMAND:
		switch (LOWORD(wParam)) {
		case IDC_BUTTON_BLOCK_ADD:
			text = DlgBlock_Packets->GetSelectedText();
			id = session->PacketToID(text);
			if (session->blocker->AddID(id)) {
				DlgBlock_BlockedPackets->AddItem(text);
			}
			break;
		case IDC_BUTTON_BLOCK_REMOVE:
			index = DlgBlock_BlockedPackets->GetSelection();
			if (session->blocker->RemoveID(index)) {
				DlgBlock_BlockedPackets->RemoveItem(index);
			}
			break;
		case IDC_BUTTON_BLOCK_CLEAR:
			session->blocker->Clear();
			DlgBlock_BlockedPackets->Clear();
			break;
		case IDC_BUTTON_BLOCK_OK:
			DlgBlock_IsEnabled = false;
			ShowWindow(hWnd, SW_HIDE);
			break;
		}
		break;
	case WM_CLOSE:
		DlgBlock_IsEnabled = false;
		ShowWindow(hWnd, SW_HIDE);
		break;
	}
	return 0;
}

/* DlgInject */
DWORD	WINAPI Thread_DlgInject(LPVOID)
{
	DialogBoxA(MainModule, MAKEINTRESOURCEA(IDD_DIALOG_INJECT), 0, reinterpret_cast<DLGPROC>(&DlgProc_Inject));
	return 1;
}
LRESULT CALLBACK DlgProc_Inject(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	int time, index;
	CPacket* packet = NULL;
	char* text = new char[MAX_PATH];
	
	std::stringstream holder = std::stringstream();
	switch (Msg)
	{
	case WM_INITDIALOG:
		DlgInject_Window = hWnd;
		DlgInject_SendPackets = new CListView(GetDlgItem(hWnd, IDC_LIST_SEND_PACKETS));
		DlgInject_RecvPackets = new CListView(GetDlgItem(hWnd, IDC_LIST_RECV_PACKETS));
		DlgInject_SendCombo = new CComboBox(GetDlgItem(hWnd, IDC_COMBO_SEND_NAMES));
		DlgInject_RecvCombo = new CComboBox(GetDlgItem(hWnd, IDC_COMBO_RECV_NAMES));
		SetDlgItemTextA(hWnd, IDC_EDIT_SEND_TIME, "1000");

		DlgInject_SendPackets->AddColumn("Time", 80, 0);
		DlgInject_SendPackets->AddColumn("Name", 124, 0);

		DlgInject_RecvPackets->AddColumn("ID", 102, 0);
		DlgInject_RecvPackets->AddColumn("Name", 102, 0);

		ListFiles(DlgInject_SendCombo);
		ListFiles(DlgInject_RecvCombo);
		break;
	case WM_COMMAND:

		switch (LOWORD(wParam)) {
			/* SEND */
		case IDC_BUTTON_SEND_ADD:
			holder.str(std::string());
			holder.clear();
			holder << dir <<"\\Packets\\" << DlgInject_SendCombo->GetSelectedText();
			DlgInject_SendName =  (char*)holder.str().c_str();
			GetDlgItemTextA(hWnd, IDC_EDIT_SEND_TIME, text, MAX_PATH);
			time = std::strtol(text, (char**)nullptr, 10);
			if (handler->ImportPacket(packet, holder.str())) {
				session->editor->SendAddPacket(packet, time);
				DlgInject_SendPackets->SetItem(session->IDToPacket(packet->GetID()).c_str(), DlgInject_SendPackets->GetCount(), 0);
				DlgInject_SendPackets->SetItem(text, DlgInject_SendPackets->GetCount() - 1, 1);
			}
			break;
		case IDC_BUTTON_SEND_REMOVE:
			index = DlgInject_SendPackets->GetIndex();
			if (session->editor->SendRemovePacket(index)) {
				DlgInject_SendPackets->RemoveItem(index);
			}
			break;
		case IDC_BUTTON_SEND_CLEAR:
			session->editor->SendClear();
			DlgInject_SendPackets->Clear();
			break;
		case IDC_BUTTON_INJECT_SEND:
			if (DlgInject_SendHandle == 0) {
				DlgInject_SendHandle = CreateThread(0, 0, &Thread_Send, 0, 0, 0);
			}
			break;
			/* RECV*/
		case IDC_BUTTON_RECV_ADD:
			holder.str(std::string());
			holder.clear();
			holder << dir << "\\Packets\\" << DlgInject_RecvCombo->GetSelectedText();
			DlgInject_RecvName = (char*)holder.str().c_str();
			if (handler->ImportPacket(packet, holder.str())) {
				if (session->editor->RecvAddPacket(packet->GetID(), packet)) {
					DlgInject_RecvPackets->SetItem(DlgInject_RecvCombo->GetSelectedText(), DlgInject_RecvPackets->GetCount(), 0);
					DlgInject_RecvPackets->SetItem(session->IDToPacket(packet->GetID()).c_str(), DlgInject_RecvPackets->GetCount() - 1, 1);
				}
				delete packet;
			}
			break;
		case IDC_BUTTON_RECV_REMOVE:
			index = DlgInject_RecvPackets->GetIndex();
			if (session->editor->RecvRemovePacket(index)) {
				DlgInject_RecvPackets->RemoveItem(index);
			}
			break;
		case IDC_BUTTON_RECV_CLEAR:
			session->editor->RecvClear();
			DlgInject_RecvPackets->Clear();
			break;

			/* Other */
		case IDC_BUTTON_INJECT_OK:
			DlgInject_IsEnabled = false;
			ShowWindow(hWnd, SW_HIDE);
			break;
		}
		switch (HIWORD(wParam)) {
		case CBN_DROPDOWN:
			switch (LOWORD(wParam)) {
			case IDC_COMBO_SEND_NAMES:
				ListFiles(DlgInject_SendCombo);
				break;
			case IDC_COMBO_RECV_NAMES:
				ListFiles(DlgInject_RecvCombo);
				break;
			}
			break;
		}
		break;

	case WM_CLOSE:
		DlgInject_IsEnabled = false;
		ShowWindow(hWnd, SW_HIDE);
		break;
	}
	return 0;
}

/* DlgInfo*/
DWORD	WINAPI Thread_DlgInfo(LPVOID)
{
	DialogBoxA(MainModule, MAKEINTRESOURCEA(IDD_DIALOG_INFO), 0, reinterpret_cast<DLGPROC>(&DlgProc_Info));
	return 1;
}
LRESULT CALLBACK DlgProc_Info(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	switch (Msg)
	{
	case WM_INITDIALOG:
		DlgInfo_Window = hWnd;
		break;
	case WM_COMMAND:
		switch (LOWORD(wParam)) {
		case IDC_BUTTON_INFO_OK:
			DlgInfo_IsEnabled = false;
			ShowWindow(hWnd, SW_HIDE);
			break;
		}
		break;
	}
	return 0;
}

/*  Other Threads*/
DWORD	WINAPI Thread_HotKey(LPVOID)
{
	while (true)
	{
		if (GetAsyncKeyState(VK_F11))
		{
			if (DlgMain_Handle == NULL)
			{

				DlgMain_Handle = CreateThread(0, 0, &Thread_DlgMain, (LPVOID)1, 0, 0);
				DlgMain_IsEnabled = true;
				continue;
			}
			DlgMain_IsEnabled = !DlgMain_IsEnabled;
			ShowWindow(DlgMain_Window, DlgMain_IsEnabled ? SW_SHOW : SW_HIDE);
			Sleep(1000);
		}
		Sleep(100);
	}
	return 1;
}

DWORD	WINAPI Thread_Send(LPVOID) {
	session->SetSending(true);
	session->SendPacketList();
	DlgInject_SendHandle = 0;
	session->SetSending(false);
	ExitThread(0);
	return 1;
}


void HideModule(HINSTANCE hModule)
{
	DWORD dwPEB_LDR_DATA = 0;
	_asm
	{
		pushad;
		pushfd;
		mov eax, fs:[30h];
		mov eax, [eax + 0Ch];
		mov dwPEB_LDR_DATA, eax;
		mov esi, [eax + 0Ch];
		mov edx, [eax + 10h];
	LoopInLoadOrderModuleList:
		lodsd;
		mov esi, eax;
		mov ecx, [eax + 18h];
		cmp ecx, hModule;
		jne SkipA
			mov ebx, [eax]
			mov ecx, [eax + 4]
			mov[ecx], ebx
			mov[ebx + 4], ecx
			jmp InMemoryOrderModuleList
		SkipA :
		cmp edx, esi
			jne LoopInLoadOrderModuleList
		InMemoryOrderModuleList :
		mov eax, dwPEB_LDR_DATA
			mov esi, [eax + 14h]
			mov edx, [eax + 18h]
		LoopInMemoryOrderModuleList :
									lodsd
									mov esi, eax
									mov ecx, [eax + 10h]
									cmp ecx, hModule
									jne SkipB
									mov ebx, [eax]
									mov ecx, [eax + 4]
									mov[ecx], ebx
									mov[ebx + 4], ecx
									jmp InInitializationOrderModuleList
								SkipB :
		cmp edx, esi
			jne LoopInMemoryOrderModuleList
		InInitializationOrderModuleList :
		mov eax, dwPEB_LDR_DATA
			mov esi, [eax + 1Ch]
			mov edx, [eax + 20h]
		LoopInInitializationOrderModuleList :
											lodsd
											mov esi, eax
											mov ecx, [eax + 08h]
											cmp ecx, hModule
											jne SkipC
											mov ebx, [eax]
											mov ecx, [eax + 4]
											mov[ecx], ebx
											mov[ebx + 4], ecx
											jmp Finished
										SkipC :
		cmp edx, esi
			jne LoopInInitializationOrderModuleList
		Finished :
		popfd;
		popad;
	}
}

void ListFiles(CComboBox* box) {
	WIN32_FIND_DATAA wfd;
	HANDLE hFind;

	box->Clear();
	hFind = FindFirstFileA(".\\Packets\\*.pck", &wfd);
	do {
		box->AddItem(wfd.cFileName);
	} while (FindNextFileA(hFind, &wfd));
	box->SetSelection(0);
}