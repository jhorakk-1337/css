/*
	This is the file you're looking for huh? :P
*/

#include "packet.h"

/* Constructor and Destructor */
CPacket::CPacket(PBYTE pData) {
	short size = *(short*)pData;
	buffer = (LPBYTE)malloc(size);
	memcpy(buffer, pData, size);
	header = (PACKETHEADER*)buffer;
}

CPacket::~CPacket() {
	if (buffer)
	{
		free(buffer);
	}
}

/* Clear */
void	CPacket::ClearHeader() {
	memset(header, 0, sizeof(PACKETHEADER));
}
void	CPacket::ClearBuffer() {
	short size = header->size-sizeof(PACKETHEADER);
	memset(buffer + sizeof(PACKETHEADER), 0, size);
}

/* Get */
PACKETHEADER*	CPacket::GetHeader() {
	return header;
}
short			CPacket::GetSize() {
	return header->size;
}
short			CPacket::GetID() {
	return header->id;
}
int				CPacket::GetSequence() {
	return header->sequence;
}
int64			CPacket::GetCRC() {
	return header->crc;
}
LPBYTE			CPacket::GetBuffer() {
	return buffer;
}
int				CPacket::GetType() {
	return type;
}
bool			CPacket::GetDecrypted() {
	return decrypted;
}

/* Set */
void	CPacket::SetHeader(PACKETHEADER* pNewHeader) {
	memcpy(header, pNewHeader, sizeof(PACKETHEADER));
}
void	CPacket::SetSize(short newSize) {
	header->size = newSize;
	buffer = (LPBYTE)realloc(buffer, newSize);
}
void	CPacket::SetID(short newID) {
	header->id = newID;
}
void	CPacket::SetSequence(int newSequence) {
	header->sequence = newSequence;
}
void	CPacket::SetCRC(int64 newCRC) {
	header->crc = newCRC;
}
void	CPacket::SetBuffer(LPBYTE pNewBuffer, int bufferSize) {
	if (header->size < bufferSize)
		buffer = (BYTE*)realloc(pNewBuffer, bufferSize);
	memcpy(buffer, pNewBuffer, bufferSize);
}
void	CPacket::SetType(int newType) {
	type = newType;
}
void	CPacket::SetDecrypted(bool allow) {
	decrypted = allow;
}

/* Public: Crypto */
void	CPacket::Encrypt(int sequence, int* keytable) {
	int64 key;
	key = MAKEQWORD(keytable[((sequence % 7) * 2) + 1], keytable[(sequence % 7) * 2]);
	header->crc = GenerateCRC();
	CryptBuffer(key);
	CryptHeader(key, true);
	decrypted = false;
}
void	CPacket::Decrypt(int sequence, int* keytable) {
	int64 key;
	key = MAKEQWORD(keytable[((sequence % 7) * 2) + 1], keytable[(sequence % 7) * 2]);
	CryptHeader(key, false);
	CryptBuffer(key);
	decrypted = true;
}
int		CPacket::BruteSequence(int* keytable) {
	int64 key;
	PACKETHEADER* tmp_head = new PACKETHEADER;
	memcpy(tmp_head, header, sizeof(PACKETHEADER));
	for (int i = 0; i < 7; i++) {
		memcpy(header, tmp_head, sizeof(PACKETHEADER));
		key = MAKEQWORD(keytable[((i % 7) * 2) + 1], keytable[(i % 7) * 2]);
		CryptHeader(key, false);
		if (i == (header->sequence % 7) && i != 0) {
			memcpy(header, tmp_head, sizeof(PACKETHEADER));
			Decrypt(i, keytable);
			delete tmp_head;
			std::cout << "ID: " << std::hex << std::uppercase << header->id << std::endl;
			return i ;
		}
	}
	delete tmp_head;
	return -1;
}
int64	CPacket::GenerateCRC() {
	int datasize, c_f, c_s, i;
	int64 crc = 0;
	LPBYTE headerbytes, keybytes, xorbytes;
	int64* data64;
	

	datasize = header->size - sizeof(PACKETHEADER);
	c_f = datasize >> 3;
	c_s = datasize & 7;
	data64 = (int64*)(buffer + sizeof(PACKETHEADER));
	for (i = 0; i < c_f; i++)
		crc ^= data64[i];
	xorbytes = (LPBYTE)&data64[i];
	for (i = 0; i < c_s; i++)
		crc ^= xorbytes[i];

	return crc;
}

/* Private Crypto */
void	CPacket::CryptHeader(int64 key, bool encrypt) {
	short id;
	int xorvalue;
	LPBYTE headerbytes;
	headerbytes = (LPBYTE)(buffer + sizeof(short));
	id = header->id;
	for (int i = 0; i < sizeof(PACKETHEADER) - sizeof(short); i++) {
		if (i >= 2)
			xorvalue = encrypt ? id : header->id;
		else
			xorvalue = header->size;
		headerbytes[i] ^= (BYTE)(key + xorvalue + i);
	}
}
void	CPacket::CryptBuffer(int64 key) {
	int datasize, c_f, c_s, i;
	LPBYTE headerbytes, keybytes, xorbytes;
	int64* data64;

	datasize = header->size - sizeof(PACKETHEADER);
	c_f = datasize >> 3;
	c_s = datasize & 7;
	data64 = (int64*)(buffer + sizeof(PACKETHEADER));
	for (i = 0; i < c_f; i++)
		data64[i] ^= key;
	keybytes = (LPBYTE)&key;
	xorbytes = (LPBYTE)&data64[i];
	for (i = 0; i < c_s; i++)
		xorbytes[i] ^= keybytes[i];
}

/* Buffr Handling */
template<class T>
void CPacket::Read(T& in) {
	int size = sizeof(in);
	memcpy(in, buffer + index, size);
	index += size;
}
template<class T>
void CPacket::ReadArray(T* in, int count) {
	int size = sizeof(in)*count;
	memcpy(in, buffer + index, size);
	index += size;
}
template<class T>
void CPacket::Write(T in) {
	int size = sizeof(in);
	memcpy(buffer + index, in , size);
	index += size;
}
template<class T>
void CPacket::WriteArray(T* in, int arraysize) {
	int size = arraysize;
	memcpy(buffer + index, in, size);
	index += size;
}
void CPacket::ExpandBuffer(int addSize) {
	header->size += addSize;
	buffer = (LPBYTE)realloc(buffer, header->size);
}
void CPacket::SetPointer(int newPos) {
	if (newPos >= 0 && newPos < header->size)
		index = newPos;
}
int	CPacket::GetPointer() {
	return index;
}