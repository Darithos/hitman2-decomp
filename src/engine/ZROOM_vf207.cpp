// ZROOM vtable slot 207 -- 0x0044EE70 -- make sure the room has its list object (this+0x97, created lazily), add `a1` to it when it is not already there, then walk the room chain
// (this, this->vf9(), ...) and apply 0x005BBFA0(0x400000, 0) to the object at +8 of every element.
//
//   uint32_t __thiscall ZROOM_vf207(ZROOM* this, uint32_t a1);        // RET 4; EAX: see below
//
// o = *(uint32_t*)(this + 0x97);
// if (o == 0) {
//     p = cdecl 0x004DFA10(0x1C);                               // engine allocator (RET plain, the caller pops the 1 argument)
//     r = p ? thiscall 0x005ADE50(p, 0x20, 0) : 0;              // list constructor (RET 8, returns `this`): its EAX is stored, not p
//     *(uint32_t*)(this + 0x97) = r;  eax = r;                  // a failed allocation stores 0 and the code below dereferences it (crash in the original too)
// } else {
//     eax = o->vf10(a1);       [EAX = o's vtable pointer at the call]    // [vt]+0x28, __thiscall, ONE stack argument (RET 4)
//     if (eax != 0) return eax;                                // `jnz` straight to the exit: the vf10 result (its full EAX) is returned
// }
// o = *(uint32_t*)(this + 0x97);                                // RE-READ (also after the construction)
// o->vf1(a1);                  [result ignored: the walk below overwrites EAX]   // [vt]+4, __thiscall, ONE stack argument (RET 4)
// e = this;
// do {
//     thiscall 0x005BBFA0(*(uint32_t*)(e + 8), 0x400000, 0);    // __thiscall, TWO stack arguments (RET 8); ECX = the dword at e+8, read fresh each round; result ignored
//     e = e->vf9();            [EAX = e's vtable pointer at the call]    // [vt]+0x24, RET 0 (ZROOM slot 9 = 0x0043EDE0 -> 0x005BDA20; same target in 114 of 115 vtables)
// } while (e != 0);            // `mov esi,eax; test esi,esi; jnz`
// return 0;                    // the loop ends with EAX == 0 (the value that ended it)
// EAX AT THE RET: the vf10 result when it is non-zero, otherwise 0 (the failing vf9 result that ended the loop: an exact 0, `test esi,esi`). No `mov al` anywhere.
// Callee-EAX: vf10's result reaches EAX, the receiver is the object this function builds (0x005AE070, RET 4, writes EAX completely) but the field may hold any list class, so the call uses a naked
// preload thunk (EAX = vtable pointer) and the lab mock sometimes returns its entry EAX unchanged. vf1's result is overwritten; vf9's result is the next element (an object pointer tested as a whole:
// 0x0043EDE0 and 0x005AE0D0 both write EAX completely, audit_callee_eax: not leaky), so a plain vcall is exact for both.
// The MSVC 6 exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: only observable when an exception propagates out of 0x005ADE50.
// Unchecked by the lab: the null-allocation path (the original dereferences address 0 afterwards): only the ORIGINAL was run there; the real callees (mocked); long element chains.
// Verified in the function lab (tests/lab/ZROOM_vf207.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZROOM_vf207_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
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

uint32_t __fastcall ZROOM_vf207(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t o0 = h2::rd<uint32_t>(self, 0x97);
    if (o0 == 0u) {
        const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
        uint32_t r = 0u;
        if (p != 0u) r = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x20u, 0u);
        h2::wr<uint32_t>(self, 0x97, r);
    } else {
        const uint32_t vt = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(o0)), 0);
        const uint32_t eax = ZROOM_vf207_CallEax1(slotFn(vt, 10), o0, vt, a1);
        if (eax != 0u) return eax;
    }
    h2::vcall<uint32_t>(h2::rdp(self, 0x97), 1, a1);
    void* e = self;
    do {
        h2::callThis<uint32_t>(0x005BBFA0, h2::rdp(e, 8), 0x400000u, 0u);
        e = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(e, 9)));
    } while (e != nullptr);
    return 0u;
}

} // namespace h2::impl
