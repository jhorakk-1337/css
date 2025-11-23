/*
	Name:
		packet.h

	Description:
		This is the Packet-Class which contains everything 
		needed for a packet

	Author:
		Tension

	Date:
		13/07/2014
*/
#pragma once
#include "stdafx.h"

struct PACKETHEADER  {
	short		size;		//Size of the Packet (does not get encrypted)
	short		id;			//ID of the Packet 
	int			sequence;	//Encryption/Decryption Sequence
	int64		crc;		//CRC of the Packet
};

class CPacket {
public:
	/* Constructor and Destructor*/
	CPacket(PBYTE pData);
	virtual ~CPacket();

private:
	/* Main Variables */
	PACKETHEADER*		header; //Packet Header ( first 16 Bytes of the Buffer )
	LPBYTE				buffer; //Buffer of the Packet
	int					index;	//Index of the buffer
	int					type; //0=recv, 1= send
	bool				decrypted; //If the packet got decrypted this variable is true

public:
	/* Clear */
	void				ClearHeader();
	void				ClearBuffer();

public:
	/* Get */
	PACKETHEADER*		GetHeader();
	short				GetSize();
	short				GetID();
	int					GetSequence();
	int64				GetCRC();
	LPBYTE				GetBuffer();
	int					GetType();
	bool				GetDecrypted();

	/* Set */
	void				SetHeader(PACKETHEADER* pNewHeader);
	void				SetSize(short newSize);
	void				SetID(short newID);
	void				SetSequence(int newSequence);
	void				SetCRC(int64 newCRC);
	void				SetBuffer(LPBYTE pNewBuffer, int bufferSize);
	void				SetType(int newType);
	void				SetDecrypted(bool allow);

public:
	/* Public Crypto */
	void	Encrypt(int sequence, int* keytable);
	void	Decrypt(int sequence, int* keytable);
	int		BruteSequence(int* keytable);

	/* CRC */
	int64	GenerateCRC();

private:
	/* Private Crypto */
	void	CryptHeader(int64 key, bool encrypt);
	void	CryptBuffer(int64 key);

public:
	/* Buffer Handling */
	template<class T>
	void Read(T& in);
	template<class T>
	void ReadArray(T* in, int count);
	template<class T>
	void Write(T in);
	template<class T>
	void WriteArray(T* in, int arraysize);
	void ExpandBuffer(int addSize);
	void SetPointer(int newPos);
	int	 GetPointer();
};