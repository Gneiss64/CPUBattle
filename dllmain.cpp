#include "Game.h"

#include <Windows.h>

DWORD WINAPI Game_Start(LPVOID lpParam)
{
	Initialize();
	return 0;
}
BOOL WINAPI DllMain(HMODULE hModule, DWORD dwReason, LPVOID lpReserved)
{
	switch (dwReason)
	{
		case DLL_PROCESS_ATTACH:
			DisableThreadLibraryCalls(hModule);
			CloseHandle(CreateThread(NULL, NULL, Game_Start, NULL, NULL, NULL));
			break;
	}
	return TRUE;
}