#include "filter.h"

CFilter::CFilter() {
	// ~
}

CFilter::~CFilter() {
	// ~
}

/* Main Functions */
bool	CFilter::AddID(short id) {
	if (!FindID(id)) {
		filterlist.push_back(id);
		return true;
	}
	return false;
}
bool	CFilter::RemoveID(short id) {
	for (std::vector<short>::iterator it = filterlist.begin(); it != filterlist.end(); it++) {
		if (*it == id) {
			filterlist.erase(it);
			return true;
		}
	}
	return false;
}
bool	CFilter::RemoveID(int index) {
	if (index >= 0 && index < filterlist.size()) {
		filterlist.erase(filterlist.begin() + index);
		return true;
	}
	return false;
}

bool	CFilter::FindID(short id) {
	for (auto item : filterlist) {
		if (id == item)
			return true;
	}
	return false;
}
void	CFilter::Clear() {
	filterlist.clear();
}

/* Set */
void	CFilter::SetType(int type) {
	filter_type = type;
}
void	CFilter::SetActive(bool allow) {
	filter_active = allow;
}
void	CFilter::SetSend(bool allow) {
	allow_send = allow;
}
void	CFilter::SetReceive(bool allow) {
	allow_recv = allow;
}

/* Get */
int		CFilter::GetType() {
	return filter_type;
}
bool	CFilter::GetActive() {
	return filter_active;
}
bool	CFilter::GetSend() {
	return allow_send;
}
bool	CFilter::GetReceive() {
	return allow_recv;
}