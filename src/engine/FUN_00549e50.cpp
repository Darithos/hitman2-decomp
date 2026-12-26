// FUN_00549e50 -- 0x00549E50 -- (inventorymenu.cpp) resolve the geom reference stored at *ref through the engine object (g_pSysInterface->0x98) and test whether the geom's vf187 (slot at
// +0x2EC) returns 1. Callers: FUN_00549590 (0x005495E4) and FUN_005497B0 (0x0054986B); both `push ref ; mov ecx,<this> ; call` and the second tests only AL afterwards.
//
//   uint32_t __thiscall FUN_00549e50(void* this /*unused: never read*/, const uint32_t* ref);   // RET 4; EAX = see below
//
//   engine = g_pSysInterface->0x98;                        // g_pSysInterface = 0x006A8C64, read once (`mov edx,[g]`)
//   geom = 0x00424330(engine, *ref);                       // GeomRefToPtr: __thiscall, one stack argument (RET 4), writes all of EAX on every path (tail jmp 0x00428470 / 0x00428400, checked)
//   if (geom == 0) return 0;                               // `xor al,al` on EAX = 0
//   r = geom->vf187();                                     // call [vt+0x2EC], ECX = geom, no stack argument, EAX at the call = geom
//   return ((1 - r) & 0xFFFFFF00) | (r == 1);              // `dec eax ; neg eax ; sbb al,al ; inc al`: EAX bits 8..31 = those of -(r-1), AL = (r == 1)
//
// Callee-EAX (R1): the virtual result reaches EAX (bits 8..31 survive) and may be a leaked entry EAX (= geom): naked preload thunk, slot 187 = displacement 0x2EC / 4 (receiver is a
// loaded pointer, any class). The callee's arity (no stack argument) is read from the caller doing no clean-up and pushing nothing.
// Verified in the function lab (tests/lab/FUN_00549e50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,obj ; mov edx,[eax] ; call [edx+0x2EC]   (EAX = ECX = the object at the call)
__declspec(naked) uint32_t __stdcall F9E50_CallVf187(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [eax]
        call dword ptr [edx + 0x2EC]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00549e50(void* /*self*/, void* /*edx*/, const void* ref) {
    const uint32_t refValue = h2::rd<uint32_t>(ref, 0);
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t geom = h2::callThis<uint32_t>(0x00424330, engine, refValue);
    if (geom == 0u) return 0u;
    const uint32_t r = F9E50_CallVf187(reinterpret_cast<void*>(static_cast<uintptr_t>(geom)));
    return ((0u - (r - 1u)) & 0xFFFFFF00u) | (r == 1u ? 1u : 0u);
}

} // namespace h2::impl
