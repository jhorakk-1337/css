#include "handler.h"

CHandler::CHandler(CListView* list){
	session = new CSession(list);
	session->Init();
	isession = session->instance;
	file = new CFile();
	CreateThread(0, 0, (LPTHREAD_START_ROUTINE)StartHookThread, (void*)this,0, 0);
}
CHandler::~CHandler() {
	delete isession;
	delete session;
}

/* Main Functions (Public) */
void	CHandler::SetRunning(bool allow) {
	isession->SetRunning(allow);
}
bool	CHandler::GetRunning() {
	return isession->GetRunning();
}

bool		CHandler::ExportPacket(int index, const std::string filename) {
	CPacket* packet;
	if (isession->GetPacket(packet, index)) {
		file->ExportPacket(packet, filename);
		return true;
	}
	return false;
}
bool		CHandler::ImportPacket(CPacket*& packet, const std::string filename) {
	return file->ImportPacket(packet, filename);
}

/* Main Functions (Private) */
void	CHandler::StartHookThread(void* param) {
	CHandler* _this = (CHandler*)param;
	_this->HookThread();
}
void	CHandler::HookThread() {
	isession->HookFunctions();
}
