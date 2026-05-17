#pragma once

#include <Windows.h>

extern DWORD_PTR gameBase;

DWORD_PTR FindFreeRegion(DWORD_PTR address);

void WriteHook(DWORD_PTR address, DWORD_PTR pointer, bool isJump, int numBytes);
void WriteBytes(DWORD_PTR address, const char* bytes, int numBytes);

DWORD_PTR SetHook(DWORD_PTR address, LPVOID pointer, bool isJump, int numBytes);
DWORD_PTR SetHook_Scan(const char* pattern, const char* mask, LPVOID pointer, bool isJump, int numBytes);
DWORD_PTR WriteBytes_Scan(const char* pattern, const char* mask, const char* bytes, int numBytes);

DWORD_PTR FindPattern(const char* pattern, const char* mask);