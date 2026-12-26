// FUN_005d6070 -- 0x005D6070 -- SDL script engine setter (vtable data reference 0x0066101C only): copy field +4 of the object at this+0xc into a1+4 (when a1 is non-null), then hand the same
// field to 0x005DCE40 as ECX with a1 as its argument.
//
//   uint32_t __thiscall FUN_005d6070(void* this, void* a1);    // RET 4; vtable slot only, no direct caller
//
//   if (a1) [a1+4] = [[this+0xc]+4] ;                          // the store comes BEFORE the next read of [this+0xc] (a1+4 may alias this+0xc: the re-read sees the stored value)
//   return 0x005DCE40(/*ECX*/ [[this+0xc]+4], a1) ;            // `mov [esp+4],eax ; mov eax,[ecx+0xc] ; mov ecx,[eax+4] ; jmp 0x005DCE40`: a direct tail jump, the target is __thiscall with one
//                                                              //   stack argument (`mov eax,[esp+4] ; mov [ecx+0x3c],eax ; ret 4`) and returns its argument a1 in EAX (writes all of EAX)
//
// Direct tail jump (constant target, arity known from its `RET 4`): written as a call; it pops the argument it was given, this function pops its own (RET 4) -- the same stack effect.
// Verified in the function lab (tests/lab/FUN_005d6070.cpp), full EAX compared, the alias of a1+4 with this+0xc driven. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d6070(void* self, void* /*edx*/, uint32_t a1) {
    if (a1 != 0u) {
        const void* p = h2::rdp(self, 0xC);                                         // mov edx,[ecx+0xc]
        const uint32_t f = h2::rd<uint32_t>(p, 4);                                  // mov edx,[edx+4]
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(a1)), 4, f); // mov [eax+4],edx
    }
    const void* q = h2::rdp(self, 0xC);                                             // mov eax,[ecx+0xc]  (re-read after the store)
    const void* target = h2::rdp(q, 4);                                             // mov ecx,[eax+4]
    return h2::callThis<uint32_t>(0x005DCE40, target, a1);
}

} // namespace h2::impl
