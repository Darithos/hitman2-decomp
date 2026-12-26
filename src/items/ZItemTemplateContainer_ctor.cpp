// ZItemTemplateContainer constructor -- 0x00478AB0 -- derived-from-ZItemTemplate constructor: base constructor, vtable, and one sub-object (a 0x1C-byte list object).
//
//   ZItemTemplateContainer* __thiscall ZItemTemplateContainer_ctor(ZItemTemplateContainer* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
//   callThis(0x004729F0, this, a1, a2, a3);                    // ZItemTemplate_ctor (RET 12, result ignored)
//   [0x00] = 0x0064A040;                                       // vtable
//   p = cdecl 0x004DFA10(0x1C);                                // allocate the list object (the original keeps it in a register across the next call)
//   p = p ? thiscall 0x005ADE50(p, 8, 0) : 0;                  // list constructor (RET 8): args (8, 0); its result (= its ECX) is what is stored
//   [0x7C] = p;  return this;
// EAX AT THE RET: `mov eax,esi` -- the object pointer (single ret). Callee-EAX: 0x005ADE50 always ends with EAX = ECX (MOV EAX,ECX at its start, never overwritten);
// 0x004DFA10 is the allocator (EAX = its result, zero test). The result of 0x005ADE50 is read from EAX (not re-derived from p) exactly like the original.
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZItemTemplateContainer_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplateContainer_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004729F0, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x00, 0x0064A040u);
    uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    if (p != 0u) {
        p = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 8u, 0u);
    }
    h2::wr<uint32_t>(self, 0x7C, p);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
