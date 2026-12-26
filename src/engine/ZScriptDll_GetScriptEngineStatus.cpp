// ZScriptDll_GetScriptEngineStatus -- 0x005D45E0 -- (scriptdll.h) return the address of a constant string in .data (0x0069C104; the PS2 twin returns "Go AWAY!").
//
//   const char* __thiscall ZScriptDll_GetScriptEngineStatus(void* this);       // plain RET, no stack argument, ECX/EDX not read; referenced only by a vtable (data ref 0x00661024)
//
//   mov eax,0x0069C104 ; ret          -- EAX = the ADDRESS (written in full); nothing is read or written
//
// Verified in the function lab (tests/lab/ZScriptDll_GetScriptEngineStatus.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall ZScriptDll_GetScriptEngineStatus(void* /*self*/, void* /*edx*/) {
    return h2::gaddr(0x0069C104);
}

} // namespace h2::impl
