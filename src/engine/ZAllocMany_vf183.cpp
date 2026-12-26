// ZAllocMany vtable slot 183 -- 0x004606A0 -- when the low word of the first argument equals the word at this+0x76, run the update 0x00460600. Always returns 0.
//
//   uint32_t __thiscall ZAllocMany_vf183(ZAllocMany* this, uint32_t a1, uint32_t a2);          // RET 8; EAX = 0 (ALWAYS: xor eax,eax)
//
// if ((uint16_t)a1 == *(uint16_t*)(this + 0x76)) 0x00460600(this);       (mov ax,[esp+4] ; cmp ax,[ecx+0x76] : 16-bit compare; __thiscall, no stack args, plain RET; result ignored)
// return 0;                                                              (`xor eax,eax` after the call: no callee result reaches EAX, all 32 bits are 0 -> uint32_t, not bool)
// a2 (the second stack dword) is ignored.
// Verified in the function lab (tests/lab/ZAllocMany_vf183.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZAllocMany_vf183(void* self, void* /*edx*/, uint32_t a1, uint32_t /*a2*/) {
    if (static_cast<uint16_t>(a1) == rd<uint16_t>(self, 0x76)) h2::callThis<void>(0x00460600, self);
    return 0u;
}

} // namespace h2::impl
