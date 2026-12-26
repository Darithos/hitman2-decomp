// ZROOM vtable slot 209 -- 0x0044EAA0 -- make sure the room has its sprite-holder list object (this+0x9B, created lazily), then register `a1` with it: add_if_absent(a1).
//
//   uint32_t __thiscall ZROOM_vf209(ZROOM* this, uint32_t a1);        // RET 4; EAX = (EAX of the last virtual call & 0xFFFFFF00) | 1  (`mov al,1`: ONLY AL is written)
//
// if (*(uint32_t*)(this + 0x9B) == 0) {                          // test eax,eax / jnz
//     p = cdecl 0x004DFA10(0xAC);                               // the engine allocator (RET plain, the caller pops the 1 argument)
//     r = p ? thiscall 0x005AE590(p) : 0;                       // the ZWINOBJSPRITEHOLDER constructor (RET 0, returns `this`): its EAX is stored, not p
//     *(uint32_t*)(this + 0x9B) = r;                            // when the allocation failed the field becomes 0 and the code below dereferences it (crash in the original too)
// }
// o = *(uint32_t*)(this + 0x9B);                                // read again after the (optional) construction
// eax = o->vf10(a1);       [EAX = o's vtable pointer at the call]   // [vt]+0x28, __thiscall, ONE stack argument (RET 4)
// if (eax == 0) {                                               // test eax,eax / jnz
//     o = *(uint32_t*)(this + 0x9B);                            // RE-READ
//     eax = o->vf1(a1);    [EAX = 0 at the call]                // [vt]+4, __thiscall, ONE stack argument (RET 4)
// }
// return (eax & 0xFFFFFF00) | 1;
// EAX AT THE RET: only AL is written by the original (`mov al,1` after the last call), so bits 8..31 are the result of the last virtual call. The receiver is the object this function itself
// builds (class with the vtable 0x0063B438 = ZWINOBJSPRITEHOLDER, slot 1 = 0x005ADEC0 RET 4, slot 10 = 0x005AE070 RET 4; both write EAX fully per tools/audit_callee_eax.py), but the field can hold
// any object, so both calls go through naked preload thunks (EAX = vtable pointer for vf10, EAX = 0 for vf1) and the lab mocks sometimes return their entry EAX unchanged.
// The MSVC 6 exception frame of the original (push -1 / handler / fs:[0] chain; the unwind handler would release the allocation if a constructor threw) is NOT reproduced: it is only observable
// when an exception propagates out of 0x005AE590 (a plain field initialiser).
// Unchecked by the lab: the null-allocation path (the original then dereferences address 0): only the ORIGINAL was run there (a vectored handler supplies the faulting load), no comparison;
// the real constructor / allocator / slot targets (mocked).
// Verified in the function lab (tests/lab/ZROOM_vf209.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZROOM_vf209_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uintptr_t slotFn(uint32_t vt, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4));
}
} // namespace

uint32_t __fastcall ZROOM_vf209(void* self, void* /*edx*/, uint32_t a1) {
    if (h2::rd<uint32_t>(self, 0x9B) == 0u) {
        const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0xACu);
        uint32_t r = 0u;
        if (p != 0u) r = h2::callThis<uint32_t>(0x005AE590, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)));
        h2::wr<uint32_t>(self, 0x9B, r);
    }
    uint32_t o = h2::rd<uint32_t>(self, 0x9B);
    uint32_t vt = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(o)), 0);
    uint32_t eax = ZROOM_vf209_CallEax1(slotFn(vt, 10), o, vt, a1);
    if (eax == 0u) {
        o = h2::rd<uint32_t>(self, 0x9B);
        vt = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(o)), 0);
        eax = ZROOM_vf209_CallEax1(slotFn(vt, 1), o, eax, a1);
    }
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
