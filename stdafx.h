#pragma once
#define WIN32_LEAN_AND_MEAN

#include <WinSock2.h>
#include <Windows.h>
#include <iostream>
#include <sstream>
#include <commdlg.h>
#include <commctrl.h>
#include <cstdint>
#include <vector>
#include <map>
#include <fstream>
#include <Objbase.h>
#include <detours.h>
#include "pattern.h"
#include "resource.h"

#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "Comdlg32.lib")
#pragma comment(lib, "Ole32.lib")
#pragma comment(lib, "detours.lib")

typedef		int64_t		int64;

#define		LODWORD(a)	((DWORD)(a))
#define		HIDWORD(a)	((DWORD)(((a) >> 32) & 0xFFFFFFFF))
#define		MAKEQWORD(a,b) ((int64(DWORD(a) & 0xFFFFFFFF)<<32)|int64(DWORD(b)) & 0xFFFFFFFF)