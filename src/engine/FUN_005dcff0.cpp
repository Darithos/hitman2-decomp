// FUN_005dcff0 -- 0x005DCFF0 -- pop the top entry of a script-VM value stack and return its dword value (the stack is an array of 8-byte entries {dword value, byte tag}:
// this+0 = array base, this+8 = entry count).
//
//   uint32_t __thiscall FUN_005dcff0(void* this);     // plain RET, no stack argument (callers 0x005D9B40, 0x005D9BE2 ...: `mov ecx,edi ; call`, result read)
//
//   n = [this+8] - 1 ; [this+8] = n ; e = [this] + n*8 ; e.tag = 0 ; return e.value ;           // EAX = the loaded dword, all of EAX; the tag is cleared WITHOUT releasing an object
// Verified in the function lab (tests/lab/FUN_005dcff0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dcff0(void* self, void* /*edx*/) {
    const uint32_t n = h2::rd<uint32_t>(self, 8) - 1u;
    h2::wr<uint32_t>(self, 8, n);
    void* const e = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0) + n * 8u));
    h2::wr<uint8_t>(e, 4, 0);
    return h2::rd<uint32_t>(e, 0);
}

} // namespace h2::impl
