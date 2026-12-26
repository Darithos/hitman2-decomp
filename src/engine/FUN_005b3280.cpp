// FUN_005b3280 -- 0x005B3280 -- empty method with five stack arguments: `ret 0x14` and nothing else (vtable slot 7 of the class at 0x0065F328, also referenced from 0x0063B6B4: an ICF-merged stub).
//
//   uint32_t __thiscall FUN_005b3280(void* this, a, b, c, d, e);     // RET 0x14: five 4-byte stack arguments popped; it reads no register and writes none
//
// EAX AT THE RET: never written, so the CALLER's EAX comes back unchanged: the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX) and is returned.
// No direct caller exists (vtable data references 0x0063B6B4 and 0x0065F344 only): the argument count comes from the `ret 0x14` alone (ICF: every class that shares this body pops 20).
// Verified in the function lab (tests/lab/FUN_005b3280.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005b3280(void* /*self*/, uint32_t entryEax, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/, uint32_t /*e*/) {
    return entryEax;
}

} // namespace h2::impl
