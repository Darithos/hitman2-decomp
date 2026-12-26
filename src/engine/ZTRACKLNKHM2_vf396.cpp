// ZTRACKLNKHM2 vtable slot 396 -- 0x0050CD40 -- create the 0x3FA track record for (a1..a4) when a1 and the vf311 object are set and the object does not refuse (vf239), register it with
// vf240, and return the value the record's constructor wrote through its out-pointer.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf396(ZTRACKLNKHM2* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);        // RET 16; EAX = the out value (0 when nothing was created)
//
// out = 0;                                            // a dword local of the original's frame (the callee writes exactly one dword through its pointer: `mov [edx],ecx`)
// e = this.vf311();                                   // vtable +0x4DC, no stack args; result kept (EDI)
// if (a1 == 0 || e == 0) return out;
// if (AL(this.vf239(-1)) != 0) return out;            // vtable +0x3BC, 1 stack arg; only AL is tested
// p = cdecl 0x004DFA10(0x35);                         // allocator
// obj = p ? __thiscall 0x00523CE0(p, 0x3FA, this, a1, e, a2, &out, a3, a4) : 0;      // RET 32 (8 stack args); the callee stores one dword to *(&out) and returns p
// this.vf240(obj);                                    // vtable +0x3C0, 1 stack arg; result ignored (EAX is reloaded from `out`)
// return out;                                         // mov eax,[esp+0xC]
//
// EAX AT THE RET: always the dword `out` (full EAX). Callee-EAX rule: vf311 (0x00481080, ZTRACKLNKHM2 only) writes EAX on every path (its result is the pointer EDI: tools/audit_callee_eax.py
// finds nothing leaky); vf239 (0x004709E0) is leaky, but only its AL is tested here (it always writes AL), so a plain call is exact; the vf240 result is dead.
// R2: the pointer given to 0x00523CE0 addresses the single dword the original reserved (`push ecx` slot); the callee writes one dword there.
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates. (The original also parks the allocation
// result in its own argument slot a1, which nothing reads afterwards.)
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf396.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZTRACKLNKHM2_vf396(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    volatile uint32_t out = 0u;
    const uint32_t e = h2::vcall<uint32_t>(self, 311);
    if (a1 == 0u || e == 0u) return out;
    if ((h2::vcall<uint32_t>(self, 239, 0xFFFFFFFFu) & 0xFFu) != 0u) return out;
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x35u);
    uint32_t obj = 0u;
    if (p != 0u)
        obj = h2::callThis<uint32_t>(0x00523CE0, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x3FAu, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), a1, e, a2,
                                     reinterpret_cast<volatile uint32_t*>(&out), a3, a4);
    h2::vcall<uint32_t>(self, 240, obj);
    return out;
}

} // namespace h2::impl
