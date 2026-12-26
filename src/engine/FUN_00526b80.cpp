// FUN_00526b80 -- 0x00526B80 -- base destructor body of the hitman action classes (ZHitmanActionBite, ZHitmanActionRetrieveSniper, ... : called by their scalar deleting destructors):
// reset the vtable pointer to the base vtable 0x0064B380.
//
//   uint32_t __thiscall FUN_00526b80(void* this);     // plain RET, no stack argument (callers 0x00526B63 etc.: `mov esi,ecx ; call` with nothing pushed)
//
//   this[+0x00] = 0x0064B380;
//
// EAX: the original never writes EAX (`mov [ecx],imm ; ret`), so it returns the CALLER's EAX unchanged: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_00526b80.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00526b80(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x00, 0x0064B380u);
    return entryEax;
}

} // namespace h2::impl
