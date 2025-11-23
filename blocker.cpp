#include "blocker.h"

CBlocker::CBlocker() {
	// ~
}

CBlocker::~CBlocker() {
	// ~
}

bool	CBlocker::AddID(short id) {
	if (!FindID(id)) {
		blocklist.push_back(id);
		return true;
	}
	return false;
}
bool	CBlocker::RemoveID(short id) {
	for (std::vector<short>::iterator it = blocklist.begin(); it != blocklist.end(); it++) {
		if (*it == id) {
			blocklist.erase(it);
			return true;
		}
	}
	return false;
}
bool	CBlocker::RemoveID(int index) {
	if (index >= 0 && index < blocklist.size()) {
		blocklist.erase(blocklist.begin() + index);
		return true;
	}
	return false;
}

bool	CBlocker::FindID(short id) {
	for (auto item : blocklist)
		if (id == item)
			return true;
	return false;
}
short	CBlocker::GetID(int index) {
	if (index >= 0 && index < blocklist.size())
		return blocklist.at(index);
	return -1;
}

void	CBlocker::Clear() {
	blocklist.clear();
}