// FUN_00413140 -- 0x00413140 (vtable slot 9 of the class at 0x0063BD00) -- `if (a1 == 1) return this->0x00413110(a2); return <entry EAX>`.
//
//   uint32_t __thiscall FUN_00413140(void* this, uint32_t a1, uint32_t a2);    // RET 8
//
// cmp [esp+4],1 ; jnz ret ; mov eax,[esp+8] ; push eax ; call 0x00413110 (thiscall, ECX untouched, RET 4) ; ret 8
// EAX: a1 != 1 -> EAX is never written: the CALLER's EAX (`entryEax`); a1 == 1 -> the result of 0x00413110, which writes all of EAX on its only path (`mov eax,[esp+4]`).
// Verified in the function lab (tests/lab/FUN_00413140.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00413140(void* self, uint32_t entryEax, uint32_t a1, uint32_t a2) {
    if (a1 != 1u) return entryEax;
    return h2::callThis<uint32_t>(0x00413110, self, a2);
}

} // namespace h2::impl
