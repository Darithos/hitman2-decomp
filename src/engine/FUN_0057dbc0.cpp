// FUN_0057dbc0 -- 0x0057DBC0 -- clear the singleton pointer 0x006B5D4C: `mov dword ptr [0x006B5D4C],0 ; ret`.
//
//   uint32_t __thiscall FUN_0057dbc0(void* this);      // plain RET, no stack argument, ECX is not read
//
//   [0x006B5D4C] = 0;
//   return <the caller's EAX>;      // EAX is never written: the caller's EAX comes back unchanged (`entryEax`, the hook stub passes it in EDX)
//
// Callers (direct): 0x0057972A (FUN_00579720), 0x0057DAE5 (FUN_0057DAC0); they do not push anything. Global: 0x006B5D4C (written, a pointer to the singleton object).
// Verified in the function lab (tests/lab/FUN_0057dbc0.cpp; the original is entered through lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0057dbc0(void* /*ecx*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006B5D4C, 0u);
    return entryEax;
}

} // namespace h2::impl
