// FUN_005fa120 -- 0x005FA120 -- init of a small descriptor: point this+0x8021 at the global 0x006CB068 and fill that global with (0x10000, 8).
//
//   uint32_t __thiscall FUN_005fa120(void* this);        // plain RET, no stack argument (direct caller 0x005F989F: `mov ecx,esi ; call`, then `mov eax,esi`); vtable slots too
//
//   [this+0x8021] = 0x006CB068 ;  (unaligned dword store)
//   [0x006CB068]  = 0x10000 ;  [0x006CB06C] = 8 ;
// EAX AT THE RET: never written, so the CALLER's EAX comes back unchanged: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Globals written (declared in the lab test): 0x006CB068, 0x006CB06C. 0x006CB068 is also stored as a pointer value (address-of).
// Verified in the function lab (tests/lab/FUN_005fa120.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fa120(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x8021, 0x006CB068u);
    h2::gset<uint32_t>(0x006CB068, 0x10000u);
    h2::gset<uint32_t>(0x006CB06C, 8u);
    return entryEax;
}

} // namespace h2::impl
