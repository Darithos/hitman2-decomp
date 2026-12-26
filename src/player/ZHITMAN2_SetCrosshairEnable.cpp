// ZHITMAN2_SetCrosshairEnable -- 0x0051C410 -- ZHITMAN2::SetCrosshairEnable(bool) (zhitman2.cpp; callers EnterScopeMode, ControlHands, FUN_0051c240, FUN_004f0c10): read the crosshair object's current
// handle from the engine's config store and pass the new enable flag to 0x00563730 on the object it resolves to. ECX is never read (the original starts with `push ecx` only to reserve a stack slot),
// so the receiver is irrelevant.
//
//   uint32_t __fastcall ZHITMAN2_SetCrosshairEnable(void* /*ecx*/, void* /*edx*/, uint32_t a0);   // RET 4; EAX = the result of 0x00563730 in full
//
//   eng = [[g_pSysInterface 0x006A8C64] + 0x98];
//   p   = 0x00422270(eng);                                // __thiscall, no stack argument: `lea eax,[ecx+0x1C4B] ; ret` (returns eng + 0x1C4B, an embedded object)
//   L   = 0;                                              // the stack slot reserved by `push ecx` (4 bytes) receives the output of the next call
//   p->vf34(0x0068F8AC, &L);                              // call [vt+0x88] (vtable read AFTER the slot is zeroed), two stack arguments (0x68F8AC pushed last: C order 0x0068F8AC, &L), RET 8; ECX = p; result dead
//   eng = [[g_pSysInterface (re-read)] + 0x98];
//   obj = 0x00424330(eng, L);                             // __thiscall, RET 4 (jmp 0x00428470: writes EAX first); L re-read after the call above
//   return 0x00563730(obj /*ECX*/, a0);                   // __thiscall, RET 4; EAX at the call = obj; the callee's `mov al,[esp+4] ; ... ret 4` path writes only AL
//
// R2: the original reserves exactly 4 bytes for the output (`push ecx`): the local `L` is a uint32_t. Callee-EAX (R1): 0x00563730 writes only AL on its second path (`mov al,[esp+4] ; test ; jz` -> stores 0
// through [ecx+0x5A1] and returns with EAX = entry EAX & ~0xFF | 0), so the call goes through a naked preload thunk (EAX = ECX = obj); the lab mock is a naked pass-through. 0x00422270 and 0x00424330 write
// EAX fully, plain calls.
// Globals: 0x006A8C64 (pointer, read twice, unchecked).
// Verified in the function lab (tests/lab/ZHITMAN2_SetCrosshairEnable.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl SetCrosshair_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall SetCrosshair_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call SetCrosshair_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov ecx,obj ; (EAX = obj) ; push a0 ; call 0x00563730      (the callee pops 4 bytes)
__declspec(naked) uint32_t __stdcall SetCrosshair_Call563730(void* /*obj*/, uint32_t /*a0*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        push 0x00563730
        call SetCrosshair_ResEdx
        push dword ptr [esp + 8]
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_SetCrosshairEnable(void* /*ecx*/, void* /*edx*/, uint32_t a0) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422270, eng)));
    uint32_t L = 0u;
    h2::vcall<uint32_t>(p, 34, 0x0068F8ACu, &L);
    void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, eng2, L);
    return SetCrosshair_Call563730(reinterpret_cast<void*>(static_cast<uintptr_t>(obj)), a0);
}

} // namespace h2::impl
