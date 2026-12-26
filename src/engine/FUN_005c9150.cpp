// FUN_005c9150 -- 0x005C9150 -- copy three dwords (a vec3: this+4, +8, +0xC) to an output pointer; returns the output pointer.
//
//   void* __thiscall FUN_005c9150(void* this, void* out);     // RET 4 (caller 0x004565A2 in SaveBoundTrees: `push out; mov ecx,..; call`); EAX = out (all of EAX)
//
//   out[0] = this[1] ; out[1] = this[2] ; out[2] = this[3]    // raw dword copies, in this order; each source dword is read right before its store (out may alias this)
//   return out ;
//
// Verified in the function lab (tests/lab/FUN_005c9150.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005c9150(void* self, void* /*edx*/, void* out) {
    const uint32_t a = h2::rd<uint32_t>(self, 4);
    h2::wr<uint32_t>(out, 0, a);
    const uint32_t b = h2::rd<uint32_t>(self, 8);
    h2::wr<uint32_t>(out, 4, b);
    const uint32_t c = h2::rd<uint32_t>(self, 0xC);
    h2::wr<uint32_t>(out, 8, c);
    return out;
}

} // namespace h2::impl
