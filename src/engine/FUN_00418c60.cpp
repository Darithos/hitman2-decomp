// FUN_00418c60 -- 0x00418C60 -- system interface (sysinterfacewintel.cpp): set the caption of the game window to the string held by the member at this+0x1E98.
//
//   uint32_t __thiscall FUN_00418c60(void* this);       // plain RET, no stack argument (caller 0x00418F70 calls it with ECX = this)
//
//   text = 0x005B3060(this + 0x1E98);                   // __thiscall, no stack argument: `mov eax,[ecx] ; ret` (the string pointer stored in that member)
//   return SetWindowTextA([this + 0x7D8], text);        // call [0x0063B204] = IAT slot of USER32!SetWindowTextA (__stdcall, 2 arguments, RET 8); hwnd read AFTER the first call
// EAX = SetWindowTextA's result (an API: writes all of EAX).
// The lab maps the exe with unresolved imports: the test points the IAT dword at a logging __stdcall mock and restores it (the real API never runs).
// Verified in the function lab (tests/lab/FUN_00418c60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00418c60(void* self, void* /*edx*/) {
    typedef uint32_t(__stdcall * SetWindowTextFn)(uint32_t, uint32_t);
    const uint32_t text = h2::callThis<uint32_t>(0x005B3060, static_cast<uint8_t*>(self) + 0x1E98);
    const uint32_t hwnd = h2::rd<uint32_t>(self, 0x7D8);
    return reinterpret_cast<SetWindowTextFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B204)))(hwnd, text);
}

} // namespace h2::impl
