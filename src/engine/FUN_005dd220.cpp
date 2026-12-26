// FUN_005dd220 -- 0x005DD220 -- initialise a script iterator over a buffer: {owner, cursor, position} (this+0 = owner, this+4 = owner's dword at +8, this+8 = 0).
//
//   void* __thiscall FUN_005dd220(void* this, void* owner);      // RET 4 (the only caller, 0x005DB257: `push ebx ; lea ecx,[esp+0x1E0] ; call`)
//
//   [this] = owner ; [this+8] = 0 ; [this+4] = [owner+8] ;      // in this order: [owner+8] is read AFTER the two stores (it matters when owner overlaps this)
//   return this ;                                                // `mov eax,ecx` first: EAX = this, all of EAX, on the only path
// Verified in the function lab (tests/lab/FUN_005dd220.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005dd220(void* self, void* /*edx*/, void* owner) {
    h2::wr<uint32_t>(self, 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(owner)));
    h2::wr<uint32_t>(self, 8, 0u);
    const uint32_t v = h2::rd<uint32_t>(owner, 8);
    h2::wr<uint32_t>(self, 4, v);
    return self;
}

} // namespace h2::impl
