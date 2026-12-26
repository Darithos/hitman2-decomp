// ZHM2MovementBaseMove_GetActiveWalkDefsList -- 0x00529C30 -- pick which of four walk-definition lists of a ZHM2MovementBaseMove is active (zhitman2movements.cpp; vtable-only, data xrefs 0x00659718,
// 0x006598B8): returns a pointer INTO the object: this+0x20 (default), this+0x4E0 (alternative), this+0x94 or this+0x108.
//
//   uint32_t __thiscall ZHM2MovementBaseMove_GetActiveWalkDefsList(void* this);        // plain RET, no stack argument; EAX = one of the four pointers, always written in full
//
//   owner = [this+0x44C];  list = this+0x20;
//   if ((byte)[owner+0xB61] & 0x20  ||  (byte)[owner+0xB69] & 1)  list = this+0x4E0;           // the second byte is read only when the first test fails
//   if (owner2 = [this+4], owner2.vf319() has AL == 0)                                          // `call [vtable+0x4FC]`, no argument; only AL is tested
//       if ([[this+4]+0x440] & 0x400  ||  (byte)[[this+0x44C]+0xB69] & 2)  list = this+0x94;   // `test ah,4`; [this+4] and [this+0x44C] are re-read
//   return ([[this+4]+0x440] & 0x800) ? this+0x108 : list;                                      // `test ch,8`; [this+4] re-read
//
// The virtual call's result is only tested in AL and never reaches EAX (so no preload thunk): the receiver [this+4] is the owner object (ZHITMAN2 family: slot 319 = 0x4FC is 0x0045B790 `ret`
// in ZHITMAN2 0x00658B60 and in ZPlayer 0x006468A0, no argument pushed, nothing left over; rule (m) not applicable). Verified in tests/lab/ZHM2MovementBaseMove_GetActiveWalkDefsList.cpp.
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2MovementBaseMove_GetActiveWalkDefsList(void* self, void* /*edx*/) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    uint32_t list = base + 0x20u;
    void* const owner = h2::rdp(self, 0x44C);
    if ((h2::rd<uint8_t>(owner, 0xB61) & 0x20u) != 0u || (h2::rd<uint8_t>(owner, 0xB69) & 1u) != 0u) list = base + 0x4E0u;
    // slot 319 = 0x4FC of the owner's vtable (ZHITMAN2 vtable 0x00658B60), no argument; only AL is tested
    const uint32_t r = h2::vcall<uint32_t>(h2::rdp(self, 4), 319);
    if ((r & 0xFFu) == 0u) {
        if ((h2::rd<uint32_t>(h2::rdp(self, 4), 0x440) & 0x400u) != 0u || (h2::rd<uint8_t>(h2::rdp(self, 0x44C), 0xB69) & 2u) != 0u) list = base + 0x94u;
    }
    return (h2::rd<uint32_t>(h2::rdp(self, 4), 0x440) & 0x800u) != 0u ? base + 0x108u : list;
}

} // namespace h2::impl
