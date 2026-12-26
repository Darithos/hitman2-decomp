// CGfxHandlerHitman2 vtable slot 111 -- 0x00533BF0 -- copy / assign from another object: the base part (0x004BC130), then the dword at +0xA0.
//
//   uint32_t __thiscall CGfxHandlerHitman2_vf111(CGfxHandlerHitman2* this, const CGfxHandlerHitman2* other);   // RET 4; EAX = other->0xA0 (the value just copied)
//
// 1. callThis(0x004BC130, this, other)          (ZWinGfxHandler part, RET 4; its result is ignored: EAX is overwritten by step 2)
// 2. v = *(uint32_t*)(other + 0xA0);            (read AFTER the call, so a callee that changes `other` is seen)
//    *(uint32_t*)(this + 0xA0) = v;  return v;  (the original leaves the loaded dword in EAX: `mov eax,[edi+0xa0]; ...; mov [esi+0xa0],eax; ret 4`)
// Verified in the function lab (tests/lab/CGfxHandlerHitman2_vf111.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CGfxHandlerHitman2_vf111(void* self, void* /*edx*/, void* other) {
    h2::callThis<uint32_t>(0x004BC130, self, other);
    const uint32_t v = rd<uint32_t>(other, 0xA0);
    wr<uint32_t>(self, 0xA0, v);
    return v;
}

} // namespace h2::impl
