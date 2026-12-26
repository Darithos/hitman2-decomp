// FUN_00413040 -- 0x00413040 -- fetch a float of the object by a packed key (high word = table kind, low word = index) and store it through `out`.
//
//   uint32_t __thiscall FUN_00413040(void* this, uint32_t key, float* out);   // RET 8; EAX = out when the kind is 1..3, else the kind (key >> 16) itself
//
//   kind = key >> 16 ;
//   if (kind == 1) { *out = 0x00413090(this, key) ;           return out ; }     // __thiscall, one stack argument (the whole key), RET 4, float in ST0
//   if (kind == 2) { *out = 0x004130D0(this, key & 0xFFFF) ;  return out ; }     // __thiscall (it reads ECX), one stack argument, RET 4, float in ST0
//   if (kind == 3) { *out = 0x004130F0(this, key & 0xFFFF) ;  return out ; }     // same
//   return kind ;                                                                 // nothing stored; EAX is still `key >> 16`
//
// ECX is never written by the original, so every callee gets the caller's `this`. The callees return their float in ST0 and the original stores it with `fstp float ptr [out]` (the C++ float
// return + store compiles to the same x87 load/store; `out` is read from the stack after the call, like the original). Verified in the function lab (tests/lab/FUN_00413040.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00413040(void* self, void* /*edx*/, uint32_t key, void* out) {
    const uint32_t kind = key >> 16;
    if (kind == 1u) {
        const float v = h2::callThis<float>(0x00413090, self, key);
        h2::wr<float>(out, 0, v);
        return (uint32_t)(uintptr_t)out;
    }
    if (kind == 2u) {
        const float v = h2::callThis<float>(0x004130D0, self, key & 0xFFFFu);
        h2::wr<float>(out, 0, v);
        return (uint32_t)(uintptr_t)out;
    }
    if (kind == 3u) {
        const float v = h2::callThis<float>(0x004130F0, self, key & 0xFFFFu);
        h2::wr<float>(out, 0, v);
        return (uint32_t)(uintptr_t)out;
    }
    return kind;
}

} // namespace h2::impl
