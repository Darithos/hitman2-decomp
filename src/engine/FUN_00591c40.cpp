// FUN_00591c40 -- 0x00591C40 -- (car.cpp) initialise a small array container: store the element count (this+8) and a second argument (this+0x10), allocate count*8 bytes through
// 0x004DFA10 into this+0, then reset the iterator state with 0x00591DC0. Returns this.
//
//   void* __thiscall FUN_00591c40(void* this, uint32_t count, uint32_t a2);   // RET 8; EAX = this (`mov eax,esi`, all of EAX)
//
//   [this+8] = count;  [this+0x10] = a2;
//   [this] = 0x004DFA10(count * 8);    // __cdecl, one stack argument (`push edx ; call ; add esp,4`), ECX not read; the result is stored, not dereferenced
//   0x00591DC0(this);                  // __thiscall, no stack argument, plain RET: [this+4] = [this]; [this+0xC] = 0
//   return this;
//
// Verified in the function lab (tests/lab/FUN_00591c40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00591c40(void* self, void* /*edx*/, uint32_t count, uint32_t a2) {
    h2::wr<uint32_t>(self, 8, count);
    h2::wr<uint32_t>(self, 0x10, a2);
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, count * 8u);
    h2::wr<uint32_t>(self, 0, p);
    h2::callThis<uint32_t>(0x00591DC0, self);
    return self;
}

} // namespace h2::impl
