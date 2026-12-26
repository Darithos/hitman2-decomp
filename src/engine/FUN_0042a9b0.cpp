// FUN_0042a9b0 -- 0x0042A9B0 -- look a resource up by key in a collection and attach it to an engine-data object (PS2 shape: Lookup / Resource::SetKey / ZEngineDataBase::SetSaveObject).
// Callers: SetLocaleFolder (3 sites), FUN_0057BF20, ShowText (3 sites), FUN_0052F420, 0x0057B94C, 0x0057C6C0, FUN_0042A9F0 0x0042AA00 (`mov ecx,<table> ; push <obj> ; push <key> ; call`).
//
//   void* __thiscall FUN_0042a9b0(void* this, uint32_t a1, void* a2);        // RET 8; EAX = a2 or 0, all of EAX
//
//   k = [this+4];
//   if (k == 0) return 0;
//   r = 0x0042A870(this, a1, k);                                 // __thiscall, RET 8 (2 stack arguments): ECX = this
//   if (r == 0) return 0;
//   0x0042A710(a2, a1);                                          // __thiscall, RET 4: ECX = a2, argument = a1
//   0x004724A0(a2, r);                                           // SetSaveObject, __thiscall, RET 4: ECX = a2, argument = the lookup result
//   return a2;                                                   // `mov eax,edi`
//
// Argument order: `push eax(k) ; push edi(a1) ; call` = (a1, k). The results of 0x0042A710 / 0x004724A0 are dead (EAX is reloaded from EDI). Failure paths `xor eax,eax`: all of EAX = 0.
// Verified in the function lab (tests/lab/FUN_0042a9b0.cpp), the three callees mocked with the RET counts read from their asm. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0042a9b0(void* self, void* /*edx*/, uint32_t a1, void* a2) {
    const uint32_t k = h2::rd<uint32_t>(self, 4);
    if (k == 0u) return nullptr;
    const uint32_t r = h2::callThis<uint32_t>(0x0042A870, self, a1, k);
    if (r == 0u) return nullptr;
    h2::callThis<uint32_t>(0x0042A710, a2, a1);
    h2::callThis<uint32_t>(0x004724A0, a2, r);
    return a2;
}

} // namespace h2::impl
