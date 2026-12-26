// ZHITMAN2 vtable slot 160 -- 0x0051E560 -- a "bool" request that either forwards to the base handler (0x0047E320) or, while this+0x11F0 == 2, replays it through the
// system objects: ask g_pSysInterface->0x170C for a reference, resolve it to an object, call vf33 on it and vf38 on this, then add 10.0f to the float a3 points at.
//
//   uint32_t __thiscall ZHITMAN2_vf160(ZHITMAN2* this, uint32_t a1, uint32_t a2, float* a3);      // RET 0xC; AL = 1 / 0 with the upper EAX bytes from the last call, see below
//
// if (this->0x11F0 != 2) {
//     r = 0x0047E320(this, a1, a2, a3);                    // __thiscall, 3 stack args (RET 0xC)
//     return (r & 0xFF) ? (r & 0xFFFFFF00) | 1 : r;       // `test al,al; jnz L; ret` / `L: mov al,1; ret`: only AL is written, EAX bits 8..31 stay the callee's
// }
// sys = [g_pSysInterface];                                 // read once; ECX = [sys + 0x170C] (an object, any class); EAX = sys at the call
// ref = ([sys + 0x170C]).vf33(0);                          // call [vtable+0x84], 1 stack arg (the result is the geometry reference)
// obj = 0x00424330([[g_pSysInterface (re-read)] + 0x98] /*ECX*/, ref);   // GeomRefToPtr, 1 stack arg; result dereferenced UNCHECKED
// obj.vf33(a2, a3);                                        // call [vtable+0x84], 2 stack args, result ignored
// r = this.vf38(a2, a3);                                   // call [vtable+0x98], 2 stack args (RET 8); EAX at the call = the vtable pointer
// *a3 = *a3 + 10.0f;                                       // fld [a3]; fadd [0x0063FEE4]; fstp [a3]  (x87 on the live FPU, executed in __asm; the constant is .rdata)
// return (r & 0xFFFFFF00) | 1;                             // mov al,1
//
// Callee-EAX: the receiver of the first vf33 call is a loaded pointer (any class) and slot-33 targets (0x005AEF80) can return without writing EAX: the original enters the call with
// EAX = sys (the value of the global), so then ref = sys. The vf38 target of ZHITMAN2 (0x0043D110 -> 0x005BCCD0, tools/audit_callee_eax.py: leaky) may also leave EAX alone: the original
// enters it with EAX = the vtable pointer of this, and its upper 24 bits reach the return value through `mov al,1`. Both calls therefore go through naked preload thunks. The vf33 call on
// `obj` is ignored (`mov eax,[edi]` follows), 0x0047E320 is not leaky.
// Global read: 0x006A8C64 (pointer, twice, used unchecked). Verified in the function lab (tests/lab/ZHITMAN2_vf160.cpp), also under FNLAB_PC=24/53/64.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; mov edx, [ecx] ; push 0 ; call [edx+0x84]   -- vf33(0) on a loaded pointer: EAX enters the call as the caller's value
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf160_CallVf33Eax(uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0
        call dword ptr [edx + 0x84]
        ret  8
    }
}
// push a3 ; push a2 ; mov ecx, ecxv ; mov eax, eaxIn (= the vtable pointer) ; call [eax+0x98]   -- vf38(a2, a3) on this
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf160_CallVf38Eax(uint32_t ecxv, uint32_t eaxIn, uint32_t a2, uint32_t a3) {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call dword ptr [eax + 0x98]
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZHITMAN2_vf160(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    if (rd<uint32_t>(self, 0x11F0) != 2u) {
        const uint32_t r = h2::callThis<uint32_t>(0x0047E320, self, a1, a2, a3);
        if ((r & 0xFFu) == 0) return r;
        return (r & 0xFFFFFF00u) | 1u;
    }
    const void* const sys = h2::gp(0x006A8C64);
    const uint32_t ref = ZHITMAN2_vf160_CallVf33Eax(rd<uint32_t>(sys, 0x170C), ptrBits(sys));
    const void* const engine = rdp(h2::gp(0x006A8C64), 0x98);
    const void* const obj = h2::callThis<const void*>(0x00424330, engine, ref);
    h2::vcall<uint32_t>(obj, 33, a2, a3);
    const uint32_t r = ZHITMAN2_vf160_CallVf38Eax(ptrBits(self), rd<uint32_t>(self, 0), a2, a3);
    // fld [a3] ; fadd [0x63FEE4] ; fstp [a3]: the same x87 instructions on the live FPU (the precision control and an SNaN in *a3 behave as in the original)
    const uint32_t kv = h2::g<uint32_t>(0x0063FEE4);
    __asm {
        mov   eax, a3
        fld   dword ptr [eax]
        fadd  dword ptr [kv]
        fstp  dword ptr [eax]
    }
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
