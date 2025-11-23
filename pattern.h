/*
	These functions are not made by me. - Tension
*/
#pragma once
#include <Windows.h>

bool bDataCompare(const BYTE* pData, const BYTE* bMask, const char* szMask);

DWORD dwFindPattern(DWORD dwAddress, DWORD dwLen, BYTE *bMask, char * szMask);