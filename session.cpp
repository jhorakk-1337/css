/*
	This is the file you're looking for huh? :P
*/
#include "session.h"

/* Instance */
CSession* CSession::instance = 0;

/* Constructor and Destructor */
CSession::CSession(CListView* listview) {
	packetview = listview;
}

CSession::~CSession() {
	for (auto packet : packetlist) {
		delete packet;
	}
	delete blocker;
}


/* Main Functions */
void	CSession::Init() {
	int keyaddr, addr;

	instance = new CSession(packetview);
	instance->send_seq = 0;
	instance->recv_seq = 0;
	instance->hook_send = true;
	instance->hook_recv = true;
	instance->isrunning = false;
	instance->socket = INVALID_SOCKET;
	instance->blocker = new CBlocker();
	instance->filter = new CFilter();
	instance->editor = new CEditor();
	instance->LoadIDs();

	addr = dwFindPattern(0x401000, 0x334000, (PBYTE)"\xB9\x00\x00\x00\x00\xF7\xF1\x57\x8B\xCE\x8B\x3C\xD5\x00\x00\x00\x00\x8B\x1C\xD5\x00\x00\x00\x00", "x????xxxxxxxx????xxx????") + 0xD;
	keyaddr = *(int*)addr;
	memcpy(instance->keytable, (int*)keyaddr, sizeof(instance->keytable));
	std::stringstream str;
	for (int i = 0; i < 14; i++) {
		str << "0x" << std::hex << std::uppercase << instance->keytable[i] << ", " << std::endl;
	}
	FILE* f = fopen("D:\\key.txt", "wb");
	fwrite(str.str().c_str(), sizeof(char), str.str().length(), f);
	fclose(f);
}
void	CSession::HookFunctions() {
	HMODULE socketlib;
	int a_send, a_recv;
	BYTE c_send, c_recv;
	while (true) {
		socketlib = GetModuleHandleA("ws2_32.dll");
		a_send = (int)GetProcAddress(socketlib, "send");
		a_recv = (int)GetProcAddress(socketlib, "recv");
		c_send = *(BYTE*)a_send;
		c_recv = *(BYTE*)a_recv;

		if (c_send != 0xE9) {
			m_send = (t_send)(DetourFunction((PBYTE)a_send, (PBYTE)d_send));
			std::cout << "Had to rehook 'send'" << std::endl;
		}
		if (c_recv != 0xE9) {
			m_recv = (t_recv)(DetourFunction((PBYTE)a_recv, (PBYTE)d_recv));
			std::cout << "Had to rehook 'recv'" << std::endl;
		}
		Sleep(1000);
	}
}

/* Set */
void	CSession::SetSending(bool allow) {
	issending = allow;
}
void	CSession::SetRunning(bool allow) {
	isrunning = allow;
}
void	CSession::SetSendHook(bool allow) {
	hook_send = allow;
}
void	CSession::SetRecvHook(bool allow) {
	hook_recv = allow;
}

void	CSession::SetPacket(int index, CPacket* packet) {
	instance->packetlist.at(index) = packet;
}

/* Get */
bool		CSession::GetSending() {
	return issending;
}
bool		CSession::GetRunning() {
	return isrunning;
}
bool		CSession::GetSendHook() {
	return hook_send;
}
bool		CSession::GetRecvHook() {
	return hook_recv;
}
bool		CSession::GetPacket(CPacket*& packet, int index) {
	if (index >= 0 && index < packetlist.size()) {
		packet = packetlist.at(index);
		return true;
	}
	return false;
}
int			CSession::GetInfoCount() {
	return packetinfo.size();
}
PACKETINFO*	CSession::GetPacketInfo(int index) {
	if (index >= 0 && index < packetinfo.size()) {
		return packetinfo.at(index);
	}
	return NULL;
}
int*		CSession::GetKeyTable() {
	return keytable;
}

/* Send Packets */
void	CSession::SendPacket(CPacket* packet) {
	CPacket* sendpacket;
	int sequence;
	*(int*)send_seq += 1;
	sequence = *(int*)send_seq;
	sendpacket = new CPacket(packet->GetBuffer());
	sendpacket->SetSequence(sequence);
	sendpacket->Encrypt(sequence, keytable);
	send(socket, (char*)sendpacket->GetBuffer(), sendpacket->GetSize(), 0);
	//sendpacket->~CPacket();
	delete sendpacket;
}
void	CSession::SendPacketList() {
	int count = editor->SendGetCount();
	SENDPACK packet;
	for (int i = 0; i < count; i++) {
		if (issending) {
			packet = editor->SendGetPacket(i);
			std::cout << "Waiting: " << packet.second << std::endl;
			Sleep(packet.second); // the timer
			std::cout << "Sending: " << IDToPacket(packet.first->GetID()) << std::endl;
			SendPacket(packet.first); // then send the packet
		}
	}
}

/* Edit Packets */
void	CSession::AddEditPacket(CPacket* packet, int time) {
	if (packet->GetType() == 0) { //Recv
		editor->RecvAddPacket(packet->GetID(), packet);
	}
	else {
		editor->SendAddPacket(packet, time);
	}
}
bool	CSession::RemoveEditPacket(int index, int type) {
	if (type == 0)  { // recv
		return editor->RecvRemovePacket(index);
	}
	else {
		return editor->SendRemovePacket(index);
	}
}
void	CSession::ClearEditPackets(int type) {
	if (type == 0)  {// recv
		editor->RecvClear();
	}
	else {
		editor->SendClear();
	}
}

/* Handle Packets */
void		CSession::AddPacket(CPacket* packet, int seq, int updatepos) {
	int pos;
	std::stringstream id, type, sequence, size, buffer;

	id << IDToPacket(packet->GetID()); //ADD PACKET ID
	if (id.str().c_str()[0] == '[') {//Check if it's a error 
		packet->Encrypt(seq, keytable);
		id.str(std::string());
		id.clear();
		id << "! " << packet->GetID();
	}
	sequence << packet->GetSequence();
	size << packet->GetSize();
	if (packet->GetType() == 0)
		type << "recv";
	else
		type << "send";
	if (updatepos != -1)
		pos = updatepos;
	else
		pos = packetview->GetCount();
	packetview->SetItem(id.str(), pos, 0);
	packetview->SetItem(type.str(), pos, 1);
	packetview->SetItem(size.str(), pos, 2);
	packetview->SetItem(sequence.str(), pos, 3);
}
void		CSession::ClearPackets() {
	for (auto packet : packetlist) {
		delete packet;
	}
	packetlist.clear();
}

/* Parse Packets */
std::string		CSession::IDToPacket(short id) {
	std::stringstream str;
	for (auto pack : packetinfo) {
		if (id == pack->id) {
			return pack->name;
		}
	}
	str << "[C-E]" << id;
	return str.str();
}
short			CSession::PacketToID(std::string name) {
	for (auto pack : packetinfo) {
		if (name == pack->name)
			return pack->id;
	}
	return -1;
}
void			CSession::LoadIDs() {
	std::string path = ".\\Protocol.ini";
	std::string pack, line;
	std::stringstream str, packpart;
	int prot_count, pack_count;
	char* prot_name;
	char* pack_name;
	bool is_name;
	PACKETINFO* info;

	prot_count = GetPrivateProfileIntA("INFO", "Count", -1, path.c_str());
	if (prot_count != -1) {
		for (int i = 0; i < prot_count; i++) {
			prot_name = new char[MAX_PATH];

			str.str(std::string());
			str.clear();
			str << i;

			GetPrivateProfileStringA("INFO", str.str().c_str(), "NotFound", prot_name, MAX_PATH, path.c_str());
			pack_count = GetPrivateProfileIntA(prot_name, "Count", -1, path.c_str());

			for (int j = 0; j < pack_count; j++) {
				is_name = true;
				pack_name = new char[MAX_PATH];
				info = new PACKETINFO;

				str.str(std::string());
				str.clear();
				str << j;

				GetPrivateProfileStringA(prot_name, str.str().c_str(), "NotFound", pack_name, MAX_PATH, path.c_str());

				packpart = std::stringstream(std::string(pack_name));
				while (std::getline(packpart, line, '|')) {
					if (is_name) {
						info->name = line;
						is_name = false;
					}
					else {
						info->id = std::strtol(line.c_str(), (char**)nullptr, 10);
					}
				}
				packetinfo.emplace_back(info);

				delete pack_name;
			}
			delete prot_name;
		}

	}
	std::cout << "Loaded all IDs" << std::endl;
}

/* Hooks */
int WINAPI CSession::d_send(SOCKET s, const char* buf, int len, int flags) {
	CPacket* packet;
	int sequence;
	bool add = false, found = false;

	if (instance->hook_send) {
		/* Get the sequence */
		if (instance->send_seq == 0 || *(int*)instance->send_seq == 0) {
			_asm {
				push ecx
					mov ecx, [ebp]
					add ecx, 0x38
					mov sequence, ecx
					pop ecx
			}
			instance->send_seq = sequence;
		}
		/* Get the socket*/
		if (instance->socket != s)
			instance->socket = s;
		/* Decrypt the packet */
		sequence = *(int*)instance->send_seq;
		packet = new CPacket((BYTE*)buf);
		packet->SetType(1);

		packet->Decrypt(sequence, instance->keytable);

		/* Block Packet */
		if (instance->blocker->FindID(packet->GetID())) {
			*(int*)instance->send_seq -= 1; //have to decrease the sequence because we don't send anything to the server
			delete packet;
			return len;
		}
		/* Log/Filter Packet */
		if (instance->isrunning) {
			if (instance->filter->GetSend()) {
				if (instance->filter->GetActive()) {
					found = instance->filter->FindID(packet->GetID());
					if ((found && instance->filter->GetType() == 1) || (!found && instance->filter->GetType() == 0)) {
						add = true;
					}
				}
				else {
					add = true;
				}
			}
			else {
				add = true;
			}
			if (add) {
				instance->packetlist.emplace_back(packet);
				instance->AddPacket(packet, sequence,-1);
			}
			else {
				delete packet;
			}
		}
		else {
			delete packet;
		}
	}

	return instance->m_send(s, buf, len, flags);
}
int WINAPI CSession::d_recv(SOCKET s, char* buf, int len, int flags) {
	CPacket* packet;
	CPacket* recvpacket;
	BYTE* buffer;
	int sequence, retval, size;
	int sequence_old;
	bool add = false, found = false;
	RECVPACK rpacket;
	if (instance->hook_recv) {
		/* Get the sequence */
		if (instance->recv_seq == 0 || instance->recv_seq == 0x3C || *(int*)instance->recv_seq == 0) {
			_asm {
				mov sequence, esi
			}
			instance->recv_seq = sequence + 0x3C;
		}
	}
	/* Call the real function */
	retval = instance->m_recv(s, buf, len, flags);
	if (instance->hook_recv) {
		/* Decrypt the packet */
		sequence = *(int*)instance->recv_seq;
		packet = new CPacket((PBYTE)buf);
		packet->SetType(0);
		packet->Decrypt(sequence + 1, instance->keytable);
		sequence_old = packet->GetSequence();	

		/* Block Packet */
		if (instance->blocker->FindID(packet->GetID())) {
			*(int*)instance->recv_seq += 1; // still have to increase the sequence since we received something and the server increased his sequence
			delete packet;
			return -1;
		}
		/* Edit the packet */
		for (int i = 0; i < instance->editor->RecvGetCount(); i++) {
			rpacket = instance->editor->RecvGetPacket(i);
			if (rpacket.first == packet->GetID()) {
				recvpacket = rpacket.second;
				if (recvpacket->GetSize() != packet->GetSize()) {
					buf = (char*)realloc(buf, packet->GetSize());
				}
				recvpacket->SetSequence(sequence_old);
				recvpacket->Encrypt(sequence + 1, instance->keytable);
				memcpy(buf, recvpacket->GetBuffer(), recvpacket->GetSize());
				retval = recvpacket->GetSize();
				recvpacket->Decrypt(sequence + 1, instance->keytable);
				packet->SetBuffer(recvpacket->GetBuffer(), recvpacket->GetSize());
				std::cout << "Replaced: " << instance->IDToPacket(packet->GetID()) << std::endl;
			}
		}
		/* Log/Filter Packet */
		if (instance->isrunning) {
			if (instance->filter->GetReceive()) {
				if (instance->filter->GetActive()) {
					found = instance->filter->FindID(packet->GetID());
					if ((found && instance->filter->GetType() == 1) || (!found && instance->filter->GetType() == 0)) {
						add = true;
					}
				}
				else {
					add = true;
				}
			}
			else {
				add = true;
			}
			if (add) {
				instance->packetlist.emplace_back(packet);
				instance->AddPacket(packet, sequence+1,-1);
			}
			else {
				delete packet;
			}
		}
		else {
			delete packet;
		}
	}

	return retval;
}





