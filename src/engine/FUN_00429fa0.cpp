// FUN_00429fa0 -- 0x00429FA0 -- geombuffer.cpp (module guess): release an object's slot: virtual slot 4 of this with the object, then give the
// entry [this+0x1D] + [obj+0x6C]*4 back to the allocator [this+0x2D] (0x005C1C00) and clear [obj+0x6C]. A virtual method (tables 0x0063F598 /
// 0x0063F5F8 hold it; no direct caller), census r1225 (no Ghidra function).
//
//   uint32_t __thiscall FUN_00429fa0(void* this, void* obj);      // RET 4; reads ECX first (this)
//
//   this->vf4(obj) ;                                    // call [[this]+0x10]: slot 4 of this's own vtable (the vtable the object holds; the class is
//                                                       // not in classes.json); pops 4: the frame balances only so (after it: one push + a RET 4
//                                                       // callee, then pop edi / pop esi / ret 4 with nothing else on the stack)
//   r = 0x005C1C00([this+0x2D], [this+0x1D] + [obj+0x6C]*4) ;   // __thiscall, RET 4 (reads ECX first); fields read after the virtual call
//   [obj+0x6C] = 0 ; return r ;
// EAX AT THE RET: the result of 0x005C1C00, which writes all of EAX on its only path (`div` quotient), so no preload is needed.
// Verified in the function lab (tests/lab/FUN_00429fa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429fa0(void* self, void* /*edx*/, void* obj) {
    h2::vcall<void>(self, 4, obj);
    const uint32_t idx = h2::rd<uint32_t>(obj, 0x6C);
    const uint32_t entry = h2::rd<uint32_t>(self, 0x1D) + idx * 4u;
    const uint32_t r = h2::callThis<uint32_t>(0x005C1C00, h2::rdp(self, 0x2D), entry);
    h2::wr<uint32_t>(obj, 0x6C, 0u);
    return r;
}

} // namespace h2::impl
