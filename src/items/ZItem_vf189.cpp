// ZItem vtable slot 189 -- 0x00473A90 -- walk the entries of the list object at this+0x78 and hand each one that is old enough to the geometry object resolved from this+0x60.
//
//   uint32_t __thiscall ZItem_vf189(ZItem* this);            // plain RET; EAX: see below (callers may read it)
//
// frame (0x10 bytes, `sub esp,0x10`):  fr.l0 = the time stamp [sys+0x38] (kept on the stack), fr.it = a 12-byte iterator (the original hands `&fr.it`, i.e. ESP+0x14 .. the end of the frame, to the list)
// sys = [g_pSysInterface];  fr.l0 = sys->0x38;                                             (ONE read of the global: +0x38 and +0x98 come from the same register)
// r330 = 0x00424330(sys->0x98, this->0x60);                                                 (GeomRefToPtr, __thiscall, RET 4; EBP in the original, tested later)
// l = this->0x78;  if (l == 0) return r330;                                                 (EAX = the result of 0x00424330)
// l->vf18(&fr.it);  e = this->0x78->vf21(&fr.it);  if (e == 0) return 0;                    (slot 0x48 / 0x54, one argument; EAX = e = 0)
// loop {
//     t = 0x0040D7D0(*(uint32_t*)e /*ECX*/);  b = *(uint32_t*)(t + 0x6E);                  (unaligned dword)
//     f = __ftol( this->0x74->vf33(e) * [0x0063BC20] );                                     (slot 0x84 returns a float in ST0; x87 FMUL + 0x005A145C in a naked thunk so ST0 never leaves the FPU)
//     if ((int)fr.l0 < (int)f) return f;                                                    (`cmp [esp+0x10],eax ; jl exit`: signed; EAX = the __ftol result)
//     this->0x78->vf17(&fr.it);                                                             (slot 0x44)
//     if (r330 != 0) r330->vf179(this, b);                                                  (slot 0x2CC, two arguments: pushes EBX then ESI)
//     e = this->0x78->vf21(&fr.it);  if (e == 0) return 0;                                  (`mov edi,eax ; test edi,edi ; jnz`: EAX = 0)
// }
// EAX AT THE RET: r330 (list empty / absent), 0 (list exhausted), the __ftol result (stop). Callee-EAX: 0x00424330 (-> 0x00428470) writes the full EAX on every path; 0x0040D7D0 too (xor eax,eax /
//   mov eax,[...]); slot 21 (all 3 targets) and slot 9 are not leaky (the audit_callee_eax logic), its result is a pointer or 0 (`edi = eax ; test edi,edi`); 0x005A145C writes EAX; the slot 18/17/179/33
//   results are not returned and the 0x0040D7D0 result is used as a pointer.
// R2: only `&fr.it` is handed to the game: the original's iterator slot is [S0-0xC, S0): 12 bytes, the same room here (a 12-byte member after the time stamp).
// Global read: 0x006A8C64 (g_pSysInterface, pointer, ONCE, unchecked). 0x0063BC20 is a .rdata float constant.
// Verified in the function lab (tests/lab/ZItem_vf189.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// push arg ; mov ecx,obj ; call fn (vf33: __thiscall, one argument, RET 4, float in ST0) ; fmul dword [0x63BC20] ; call ftol (0x005A145C: ST0 -> EAX)
__declspec(naked) uint32_t __stdcall ZItem_vf189_Vf33Ftol(uintptr_t fn, uintptr_t ftol, const void* obj, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]       // arg
        mov  ecx, [esp + 16]            // obj (one push later)
        call dword ptr [esp + 8]        // fn
        fmul dword ptr ds:[0x0063BC20]
        call dword ptr [esp + 8]        // ftol (the callee popped its argument: the 4 argument slots are back where they were)
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZItem_vf189(void* self, void* /*edx*/) {
    struct Frame { uint32_t l0; uint8_t it[12]; } fr;
    const void* const sys = h2::gp(0x006A8C64);
    fr.l0 = rd<uint32_t>(sys, 0x38);
    const uint32_t r330 = h2::callThis<uint32_t>(0x00424330, h2::rdp(sys, 0x98), rd<uint32_t>(self, 0x60));
    if (rdp(self, 0x78) == nullptr) return r330;
    h2::vcall<uint32_t>(rdp(self, 0x78), 18, static_cast<void*>(fr.it));
    uint32_t e = h2::vcall<uint32_t>(rdp(self, 0x78), 21, static_cast<void*>(fr.it));
    if (e == 0u) return 0u;
    for (;;) {
        const void* const ep = reinterpret_cast<const void*>(static_cast<uintptr_t>(e));
        const uint32_t t = h2::callThis<uint32_t>(0x0040D7D0, h2::rdp(ep, 0));
        const void* const o74 = rdp(self, 0x74);
        const uint32_t b = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(t)), 0x6E);
        void** const vt74 = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(o74, 0)));
        const uint32_t f = ZItem_vf189_Vf33Ftol(reinterpret_cast<uintptr_t>(vt74[33]), h2::resolveCall(0x005A145C), o74, e);
        if (static_cast<int32_t>(fr.l0) < static_cast<int32_t>(f)) return f;
        h2::vcall<uint32_t>(rdp(self, 0x78), 17, static_cast<void*>(fr.it));
        if (r330 != 0u) h2::vcall<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r330)), 179, static_cast<const void*>(self), b);
        e = h2::vcall<uint32_t>(rdp(self, 0x78), 21, static_cast<void*>(fr.it));
        if (e == 0u) return 0u;
    }
}

} // namespace h2::impl
