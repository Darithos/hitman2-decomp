// ZActionMap_DeActivateMap -- 0x00409CD0 -- ZActionMap vtable slot 11 (0x0063B830): clear the "active" byte of the action map.
//
//   uint32_t __thiscall ZActionMap_DeActivateMap(ZActionMap* this);    // plain RET; EAX = the caller's EAX on entry (never written)
//
//   [this+0x14] (byte) = 0;
// The original never writes EAX, so it returns the caller's EAX unchanged: second parameter entryEax (the hook stub copies the caller's EAX into EDX), returned.
// Convention: reads ECX, no stack arguments, vtable-only.
// Verified in the function lab (tests/lab/ZActionMap_DeActivateMap.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActionMap_DeActivateMap(void* self, uint32_t entryEax) {
    wr<uint8_t>(self, 0x14, 0);
    return entryEax;
}

} // namespace h2::impl
