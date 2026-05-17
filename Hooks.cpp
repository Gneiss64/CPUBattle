#include "Hooks.h"
#include "Game.h"
#include "Util.h"

DWORD_PTR get_sBattleSetting;
DWORD_PTR set_mCpu;
DWORD_PTR set_mCpuLv;

DWORD_PTR setCpu1P_Return;
__attribute__((naked)) void setCpu1P_Hook()
{
	__asm
	{
		mov r8d,[isCpu1P]
		call qword ptr [set_mCpu]
		call qword ptr [get_sBattleSetting]
		mov edx,0xFF
		mov rcx,rax
		call qword ptr [set_mCpuLv]
		call qword ptr [get_sBattleSetting]
		jmp qword ptr [setCpu1P_Return]
	}
}

DWORD_PTR setCpu2P_Return;
__attribute__((naked)) void setCpu2P_Hook()
{
	__asm
	{
		mov r8d,[isCpu2P]
		call qword ptr [set_mCpu]
		call qword ptr [get_sBattleSetting]
		mov edx,0xFF
		mov rcx,rax
		call qword ptr [set_mCpuLv]
		inc r14d
		jmp qword ptr [setCpu2P_Return]
	}
}

void GetGameFunctions()
{
	get_sBattleSetting = gameBase + 0x4700;
	set_mCpu = gameBase + 0x1462E0;
	set_mCpuLv = gameBase + 0x146430;
}
void SetHooks_SetCpu()
{
	setCpu1P_Return = SetHook(gameBase + 0x369B0E, setCpu1P_Hook, true, 0x0A);
	setCpu2P_Return = SetHook(gameBase + 0x369B22, setCpu2P_Hook, true, 0x08);
}