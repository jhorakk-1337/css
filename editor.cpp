#include "editor.h"

CEditor::CEditor() {
	// ~
}
CEditor::~CEditor() {
	for (auto item : sendpackets) {
		delete item.first;
	}
	for (auto item : recvpackets) {
		delete item.second;
	}
	sendpackets.clear();
	recvpackets.clear();
}

/* Main Functions */
void		CEditor::SendAddPacket(CPacket* packet, int time) {
	SENDPACK packpair;
	packpair = SENDPACK(packet, time);
	sendpackets.push_back(packpair);
}
bool		CEditor::SendRemovePacket(int index) {
	if (index >= 0 && index < sendpackets.size()) {
		sendpackets.erase(sendpackets.begin() + index);
		return true;
	}
	return false;
}
SENDPACK	CEditor::SendGetPacket(int index) {
	if (index >= 0 && index < sendpackets.size()) {
		SENDPACK pack = sendpackets.at(index);
		return pack;
	}
	return SENDPACK(0, 0);
}
int			CEditor::SendGetCount() {
	return sendpackets.size();
}
void		CEditor::SendClear() {
	for (auto item : sendpackets) {
		delete item.first;
	}
	sendpackets.clear();
}

bool		CEditor::RecvAddPacket(short id, CPacket* packet) {
	RECVPACK packpair;
	CPacket* pack;
	for (auto item : recvpackets) {
		if (item.first == id)
			return false;
	}
	pack = new CPacket(packet->GetBuffer());
	packpair = RECVPACK(id, pack);
	recvpackets.push_back(packpair);
	return true;
}
bool		CEditor::RecvRemovePacket(int index) {
	if (index >= 0 && index < recvpackets.size()) {
		recvpackets.erase(recvpackets.begin() + index);
		return true;
	}
	return false;
}
RECVPACK	CEditor::RecvGetPacket(int index) {
	if (index >= 0 && index < recvpackets.size()) {
		return recvpackets.at(index);
	}
	return RECVPACK(0, 0);
}
RECVPACK	CEditor::RecvFindID(short id) {
	for (auto item : recvpackets) {
		if (item.first == id) {
			return item;
		}
	}
	return RECVPACK(0, 0);
}
int			CEditor::RecvGetCount() {
	return recvpackets.size();
}
void		CEditor::RecvClear() {
	recvpackets.clear();
}