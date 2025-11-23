#include "file.h"
#include <errno.h>
/* Constructor and Destructor */
CFile::CFile() {
	// ~
}

CFile::~CFile() {
	// ~
}

/* Main Functions (Public) */
bool	CFile::ExportPacket(CPacket* packet, const std::string filename) {
	std::fstream file;
	file.open(filename.c_str(), std::ios::out | std::ios::binary);
	if (file.is_open()) {
		file.write((const char*)packet->GetBuffer(), packet->GetSize());
		file.close();
		return true;
	}
	return false;
}
bool	CFile::ImportPacket(CPacket*& packet, const std::string filename) {
	std::fstream file;
	int size;
	BYTE* buffer;
	file.open(filename.c_str(), std::ios::in | std::ios::binary | std::ios::ate);
	if (file.is_open()) {
		size = (int)file.tellg();
		file.seekg(std::ios::beg);
		buffer = (BYTE*)malloc(size);
		file.read((char*)buffer, size);
		packet = new CPacket(buffer);
		file.close();
		free(buffer);
		return true;
	}
	return false;
}