// ZHITMAN2 vtable slot 373 -- 0x0051F3A0 -- if |a.x| < b.x, |a.y| < b.y and |a.z| < b.z (a, b: three floats each), ask `this` for a game object (virtual 135) and hand a callback
// to it through 0x0047B880.
//
//   uint32_t __thiscall ZHITMAN2_vf373(ZHITMAN2* this, const float* a, const float* b, const uint8_t* c);          // RET 12; EAX: see below
//
// per component i = x, y, z (a, b = the two float triples; |a.i| = the float with the sign bit cleared, compared with FLD / FCOMP m32):
//     FLD |a.i| ; FCOMP b.i ; FNSTSW AX ; TEST AH,5 ; JP exit        -> continue only when ST0 < b.i (C0 set, C2 clear); equal / greater / unordered leave
// this.vf340();                                                      // vtable +0x550, __thiscall, no stack args, result ignored
// E = this.vf135(this->0xDBC, 1);                                    // vtable +0x21C (the vtable is read again after the first call), 2 stack args (RET 8)
// if (E == 0) return 0;                                              // TEST ESI,ESI: EAX = E = 0
// v = 0x00424300(sys->0x98 /*ECX*/, *(uint32_t*)(c + 1));            // __thiscall, 1 stack arg (the dword at c+1 is unaligned); a full-EAX writer (0x428370)
// return 0x0047B880(E /*ECX*/, 0x41F00000 /*30.0f*/, 0x005218F0 /*callback address*/, v);     // __thiscall, 3 stack args (RET 12); SEH function whose only RET is after `sub eax,4`: a full-EAX writer
//
// EAX AT THE EXITS (the first three go through the x87 compare, R1): the compare leaves AX = the live FPU status word and the upper 16 bits of EAX are what the previous instructions left:
//     exit after the x compare: (raw a.x & 0xFFFF0000) | AX      (the original loads EAX = [a] and masks a COPY in EDX)
//     exit after the y compare: (|a.y| & 0xFFFF0000) | AX        (EAX itself is masked: `and eax,0x7fffffff`)
//     exit after the z compare: (|a.z| & 0xFFFF0000) | AX
// The compares run on the same FPU in __asm blocks, in the original's order (the FPU must be empty at entry and is left empty, like the original). The original also overwrites its own first
// stack argument slot with the masked float bits (a scratch store into the callee-owned argument area, which nobody reads); it is not reproduced.
// Callee-EAX: vf135 is called with EAX = the vtable pointer, ECX = this; the method belongs to a `this` hierarchy but its result decides EAX = 0 / the `this` of 0x0047B880, so the call goes
// through a naked thunk that preloads ECX and EAX like the original (EDX at the call is leftover of vf340 and not reproducible): a method that returns without writing EAX makes the original
// continue with E = the vtable pointer. The lab mock is a naked pass-through that sometimes returns its entry EAX unchanged. The result of vf340 and of 0x00424300 never reaches EAX.
// Global read: 0x006A8C64 (pointer, read once). Not a global: 0x005218F0 (a code address, pushed as a constant) and 0x41F00000 (the float 30.0).
// Verified in the function lab (tests/lab/ZHITMAN2_vf373.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// FLD dword [absBits] ; FCOMP dword [bPtr] ; FNSTSW AX  -> the 16-bit x87 status word (zero-extended)
uint32_t ZHITMAN2_vf373_Compare(uint32_t absBits, const void* bPtr) {
    uint32_t sw;
    __asm {
        mov   edx, bPtr
        fld   dword ptr [absBits]
        fcomp dword ptr [edx]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    return sw;
}

// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf373_CallVf135(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1   (each push moves ESP by 4: the arguments now start at esp+8)
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call dword ptr [esp + 12]       // fn (the address is read before the return address is pushed)
        ret  20
    }
}

// TEST AH,5 ; JP exit: the parity flag is set when C0 and C2 are both clear (ST0 >= mem) or both set (unordered): leave. Only C0 alone (ST0 < mem) continues.
inline bool Leaves(uint32_t sw) {
    const uint32_t cc = (sw >> 8) & 5u;
    return cc == 0u || cc == 5u;
}
} // namespace

uint32_t __fastcall ZHITMAN2_vf373(void* self, void* /*edx*/, const void* a, const void* b, const void* c) {
    const uint32_t ax = h2::rd<uint32_t>(a, 0);
    uint32_t sw = ZHITMAN2_vf373_Compare(ax & 0x7FFFFFFFu, b);
    if (Leaves(sw)) return (ax & 0xFFFF0000u) | sw;
    const uint32_t ay = h2::rd<uint32_t>(a, 4) & 0x7FFFFFFFu;
    sw = ZHITMAN2_vf373_Compare(ay, static_cast<const uint8_t*>(b) + 4);
    if (Leaves(sw)) return (ay & 0xFFFF0000u) | sw;
    const uint32_t az = h2::rd<uint32_t>(a, 8) & 0x7FFFFFFFu;
    sw = ZHITMAN2_vf373_Compare(az, static_cast<const uint8_t*>(b) + 8);
    if (Leaves(sw)) return (az & 0xFFFF0000u) | sw;
    h2::vcall<uint32_t>(self, 340);
    const uint32_t ref = h2::rd<uint32_t>(self, 0xDBC);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x21C);
    const uint32_t e = ZHITMAN2_vf373_CallVf135(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), vt, ref, 1u);
    if (e == 0) return 0u;
    const uint32_t val = h2::rd<uint32_t>(c, 1);
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424300, eng, val);
    return h2::callThis<uint32_t>(0x0047B880, reinterpret_cast<const void*>(static_cast<uintptr_t>(e)), 0x41F00000u, 0x005218F0u, r);
}

} // namespace h2::impl
