#include "Game.h"
#include "Hooks.h"

#include <Windows.h>
#include <stdio.h>

int isCpu1P;
int isCpu2P;

void Initialize()
{
	char key[0x20];
	const char* iniPath = ".\\CPUBattle.ini";
	GetPrivateProfileStringA("Battle", "1P", "Player", key, sizeof(key), iniPath);
	isCpu1P = _stricmp(key, "CPU") == 0 ? true : false;
	GetPrivateProfileStringA("Battle", "2P", "Player", key, sizeof(key), iniPath);
	isCpu2P = _stricmp(key, "CPU") == 0 ? true : false;
	GetGameFunctions();
	SetHooks_SetCpu();
}