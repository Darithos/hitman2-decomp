// ZLNKWHANDS vtable slot 276 -- 0x00482BA0 -- "can this action start?" decision for the hands link object: returns 0 (blocked), 1 or 2 (and, on the way, may start one of the hand states via vf271).
//
//   uint32_t __thiscall ZLNKWHANDS_vf276(ZLNKWHANDS* this, ZLNKOBJ* arg);         // RET 4; EAX = 0 / 1 / 2 (always a full write: xor eax,eax / mov eax,imm)
//
// P = this, A = arg;   B(k) = (P->vf239(k) & 0xFF) != 0     // slot 239 (0x3BC), only AL is tested
// if ([[A+8]+0x3C] & 0x200000) { h = [0x006A8C88]; if (h) h(); else INT3; }      // `call eax`: ECX = this, EDX = the caller's EDX, EAX = h; after an INT3 execution carries on
// if (B(4)) return 0;  if (B(3)) return 0;
// A->vf177();                                                                      // 0x2C4, result ignored
// if ((A->vf115(0x1007DA) & 0xFF) != 0) {                                          // 0x1CC, AL
//     if (B(3)) return 0;
//     o = P->vf308();                                                              // 0x4D0
//     if (o == 0) return 1;
//     p = o->vf177();  q = p->vf187();                                             // 0x2C4 / 0x2EC; q is a full EAX value (test eax,eax)
//     if (q == 0) { if (B(5)) return 0; P->vf271(5, 0); return 1; }                // 0x43C, RET 8
//     if (B(9)) return 0;  P->vf271(9, 0);  return 1;
// }
// if (B(4)) return 0;
// o = P->vf309();                                                                  // 0x4D4
// if (o == 0) return 2;
// p = o->vf177();  q = p->vf185();                                                 // 0x2C4 / 0x2E4
// if (q == 2) { if (B(10)) return 0; P->vf271(10, 0); return 2; }
// p = o->vf177();  q = p->vf187();
// if (q != 0) return 2;
// if (B(6)) return 0;  P->vf271(6, 0);  return 2;
//
// EAX AT THE RET: 0 / 1 / 2 at every ret (full writes), so the function's own result never depends on a callee's EAX. BUT several callee RESULTS are used as values inside the function:
// the results of vf177 (an object pointer: `mov edx,[eax]; ... call [edx+..]`), vf187 / vf185 (compared with 0 / 2). Those receivers are pointers loaded from the object (ANY class), and slot 177 has
// leaky targets (they return without writing EAX: then the result is the EAX the original had at the call = the receiver pointer for `mov edx,[eax]; mov ecx,eax; call [edx+0x2C4]` and the VTABLE pointer for
// `mov eax,[edi]; mov ecx,edi; call [eax+0x2C4]`), as do slots 185 / 187. So those six calls go through a naked helper that loads ECX (= receiver) and EAX (= what the original had) before the call
// (VCallEax below; the helper leaves EDX = &vtable[slot] instead of the vtable pointer, nothing reads it: all targets are __thiscall methods). The AL-tested slot 239 (0x004709E0 for the whole
// ZLNKWHANDS hierarchy) writes AL on every path (setnz al / xor al,al / mov al,1), slot 115 (single target 0x0043E880) likewise, slots 308 / 309 (0x00481060 / 0x00481070) tail-jump into the member
// object's slot 4 and are non-leaky per tools/audit_callee_eax.py; their results are used as pointers, so plain calls are right.
// Unchecked by the lab: the real callees (all mocks), the real handler [0x006A8C88] (a mock; it is called through a naked helper with ECX = this, EDX = edx, EAX = h exactly like the original, but the
// handler's visible stack below its return address (the original has ESI/EDI and the return address pushed) is not reproduced), the INT3 path (null handler; under a vectored breakpoint handler of
// the test), and the register state other than ECX/EDX/EAX at the handler call.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf276.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// ECX = self, EDX = edx, EAX = h; h != 0: call h (no arguments); h == 0: INT3.
__declspec(naked) void __stdcall ZLNKWHANDS_vf276_Handler(void* self, uint32_t edx, uint32_t h) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        test eax, eax
        jz   L_int3
        call eax
        ret  12
    L_int3:
        int  3
        ret  12
    }
}
// ECX = obj, EAX = eaxIn, call obj->vtable[byteDisp / 4]() (no stack argument, callee does a plain RET); the callee's EAX is the result as is.
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf276_VCallEax(void* obj, uint32_t byteDisp, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [edx]
        ret  12
    }
}
inline bool ZLNKWHANDS_vf276_B(void* self, uint32_t k) {
    return (h2::vcall<uint32_t>(self, 239, k) & 0xFFu) != 0;
}
inline uint32_t ZLNKWHANDS_vf276_Ptr(void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf276(void* self, void* edx, void* arg) {
    void* const a8 = rdp(arg, 8);
    if (rd<uint32_t>(a8, 0x3C) & 0x00200000u) {
        const uint32_t h = h2::g<uint32_t>(0x006A8C88);
        ZLNKWHANDS_vf276_Handler(self, ZLNKWHANDS_vf276_Ptr(edx), h);
    }
    if (ZLNKWHANDS_vf276_B(self, 4)) return 0u;
    if (ZLNKWHANDS_vf276_B(self, 3)) return 0u;
    h2::vcall<uint32_t>(arg, 177);
    const uint32_t r115 = h2::vcall<uint32_t>(arg, 115, 0x001007DAu);
    if ((r115 & 0xFFu) != 0) {
        if (ZLNKWHANDS_vf276_B(self, 3)) return 0u;
        void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 308)));
        if (o == nullptr) return 1u;
        void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(ZLNKWHANDS_vf276_VCallEax(o, 0x2C4, ZLNKWHANDS_vf276_Ptr(o))));
        const uint32_t q = ZLNKWHANDS_vf276_VCallEax(p, 0x2EC, ZLNKWHANDS_vf276_Ptr(p));
        if (q == 0) {
            if (ZLNKWHANDS_vf276_B(self, 5)) return 0u;
            h2::vcall<uint32_t>(self, 271, 5u, 0u);
            return 1u;
        }
        if (ZLNKWHANDS_vf276_B(self, 9)) return 0u;
        h2::vcall<uint32_t>(self, 271, 9u, 0u);
        return 1u;
    }
    if (ZLNKWHANDS_vf276_B(self, 4)) return 0u;
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 309)));
    if (o == nullptr) return 2u;
    {
        const uint32_t vt = rd<uint32_t>(o, 0);                                       // mov eax,[edi]: EAX = the vtable pointer at the call
        void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(ZLNKWHANDS_vf276_VCallEax(o, 0x2C4, vt)));
        const uint32_t q = ZLNKWHANDS_vf276_VCallEax(p, 0x2E4, ZLNKWHANDS_vf276_Ptr(p));
        if (q == 2u) {
            if (ZLNKWHANDS_vf276_B(self, 10)) return 0u;
            h2::vcall<uint32_t>(self, 271, 10u, 0u);
            return 2u;
        }
    }
    const uint32_t vt2 = rd<uint32_t>(o, 0);                                           // re-read: the previous callees may have changed it
    void* const p2 = reinterpret_cast<void*>(static_cast<uintptr_t>(ZLNKWHANDS_vf276_VCallEax(o, 0x2C4, vt2)));
    const uint32_t q2 = ZLNKWHANDS_vf276_VCallEax(p2, 0x2EC, ZLNKWHANDS_vf276_Ptr(p2));
    if (q2 != 0) return 2u;
    if (ZLNKWHANDS_vf276_B(self, 6)) return 0u;
    h2::vcall<uint32_t>(self, 271, 6u, 0u);
    return 2u;
}

} // namespace h2::impl
