#include "Util.h"

#include <Psapi.h>

DWORD_PTR gameBase = (DWORD_PTR)GetModuleHandle(NULL);
DWORD_PTR vTable = FindFreeRegion(gameBase - 0xF0000);
int numHooks = 0;

DWORD_PTR FindFreeRegion(DWORD_PTR address)
{
	DWORD_PTR region = NULL;
	int boundary = 0x10000;
	do
	{
		region = (DWORD_PTR)VirtualAlloc((LPVOID)(address - boundary), 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
		if (!region) boundary += 0x10000;
	} while (!region);
	return region;
}

void WriteHook(DWORD_PTR address, DWORD_PTR pointer, bool isJump, int numBytes)
{
	DWORD oldProtection;
	VirtualProtect((LPVOID)address, numBytes, PAGE_EXECUTE_READWRITE, &oldProtection);
	memset((LPVOID)address, 0x90, numBytes);
	*(WORD*)address = isJump ? 0x25FF : 0x15FF;
	*(DWORD*)(address + 0x02) = (DWORD_PTR)pointer - address - 0x06;
	VirtualProtect((LPVOID)address, numBytes, oldProtection, &oldProtection);
}
void WriteBytes(DWORD_PTR address, const char* bytes, int numBytes)
{
	DWORD oldProtection;
	VirtualProtect((LPVOID)address, numBytes, PAGE_EXECUTE_READWRITE, &oldProtection);
	if (bytes) memcpy_s((LPVOID)address, numBytes, bytes, numBytes);
	else memset((LPVOID)address, 0x90, numBytes);
	VirtualProtect((LPVOID)address, numBytes, oldProtection, &oldProtection);
}
DWORD_PTR SetHook(DWORD_PTR address, LPVOID pointer, bool isJump, int numBytes)
{
	DWORD_PTR hook = vTable + (0x08 * numHooks++);
	*(DWORD_PTR*)hook = (DWORD_PTR)pointer;
	WriteHook(address, hook, isJump, numBytes);
	return address + numBytes;
}
DWORD_PTR SetHook_Scan(const char* pattern, const char* mask, LPVOID pointer, bool isJump, int numBytes)
{
	DWORD_PTR address = FindPattern(pattern, mask);
	if (address)
	{
		DWORD_PTR hook = vTable + (0x08 * numHooks++);
		*(DWORD_PTR*)hook = (DWORD_PTR)pointer;
		WriteHook(address, hook, isJump, numBytes);
		address += numBytes;
	}
	return address;
}
DWORD_PTR WriteBytes_Scan(const char* pattern, const char* mask, const char* bytes, int numBytes)
{
	DWORD_PTR address = FindPattern(pattern, mask);
	if (address) WriteBytes(address, bytes, numBytes);
	return address;
}
DWORD_PTR FindPattern(const char* pattern, const char* mask)
{
	MODULEINFO modInfo;
	HMODULE hModule = GetModuleHandle(NULL);
	GetModuleInformation(GetCurrentProcess(), hModule, &modInfo, sizeof(MODULEINFO));
	DWORD_PTR base = (DWORD_PTR)modInfo.lpBaseOfDll;
	DWORD size = modInfo.SizeOfImage;
	int patternLen = strlen(mask);
	for (int i = 0; i < size - patternLen; i++)
	{
		bool found = true;
		for (int j = 0; j < patternLen; j++)
		{
			found &= mask[j] == '?' || pattern[j] == *(char*)(base + i + j);
		}
		if (found) return base + i;
	}
	return NULL;
}