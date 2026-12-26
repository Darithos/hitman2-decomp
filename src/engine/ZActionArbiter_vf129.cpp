// ZActionArbiter vtable slot 129 -- 0x004633F0 -- calls the ZLIST method 0x00445240(a1), then asks the embedded list object at this+0x40 for an entry (virtual call, vtable slot 1) and
// initialises that entry's first two dwords to -1.
//
//   uint32_t __thiscall ZActionArbiter_vf129(ZActionArbiter* this, uint32_t a1);    // RET 4; EAX = the entry pointer returned by the virtual call
//
//   0x00445240(this, a1);                        // thiscall, RET 4 (ZLIST_vf129: finds/creates the +0x18 list and adds a1); its result is dead
//   e = ((ZWINOBJSPRITEHOLDER*)(this+0x40))->vf1(a1);   // `mov eax,[esi+0x40]; lea ecx,[esi+0x40]; push a1; call [eax+4]`: the receiver is the sub-object this+0x40
//   [e] = -1;  [e+4] = -1;                       // written unchecked (a null result would crash the original too)
//   return e;                                    // EAX = e (the `mov [eax],..` stores do not change EAX)
//
// The sub-object at this+0x40 is built by 0x005ADE50 in the ZActionArbiter constructor (0x004611F0) = a ZWINOBJSPRITEHOLDER, a class without descendants whose vtable slot 1 is 0x005ADEC0
// (RET 4, writes all of EAX on every path: tools/audit_callee_eax.py "not leaky"). So the result is the real EAX of that target and a plain vcall is exact; no preload thunk is needed.
// 0x00445240 is also non-leaky and its result is dead. Arity: both calls pop ONE argument (0x00445240: RET 4 read in .calls.txt; 0x005ADEC0: RET 4).
// Unchecked by the lab: the real callees (mocked).
// Verified in the function lab (tests/lab/ZActionArbiter_vf129.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZActionArbiter_vf129(void* self, void* /*edx*/, uint32_t a1) {
    h2::callThis<uint32_t>(0x00445240, self, a1);
    void* const sub = static_cast<uint8_t*>(self) + 0x40;
    void* const e = h2::vcall<void*>(sub, 1, a1);
    h2::wr<uint32_t>(e, 0, 0xFFFFFFFFu);
    h2::wr<uint32_t>(e, 4, 0xFFFFFFFFu);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(e));
}

} // namespace h2::impl
