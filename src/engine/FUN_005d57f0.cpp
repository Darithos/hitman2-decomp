// FUN_005d57f0 -- 0x005D57F0 -- vtable method (slot at 0x00661058): given a script object `a` whose field +0x16 is zero, look its handle (field +0x1A) up in the engine object
// (g_pSysInterface->[0x98], through the function pointer 0x006643E4 = GeomRefToPtr 0x00424330) and call slot 0 of the sub-object found at result->[0x10], when that has a non-null field +0x1C.
//
//   uint32_t __stdcall FUN_005d57f0(void* a);                        // RET 4; ECX/EDX are not inputs (EAX = [esp+4] first, ECX is loaded from a global); EAX: see below
//
//   if (a->[0x16] != 0) return a;                                    // `jnz ret`: EAX = a
//   p   = [0x006643D8]                                               // .rdata constant = 0x006A8C64 (&g_pSysInterface)
//   h   = a->[0x1A]                                                  // read before the global is dereferenced
//   sys = [p] ;  eng = sys->[0x98]                                   // two loads, unchecked
//   r   = [0x006643E4](eng, h)                                       // `push h ; call dword ptr [0x6643E4]` = __thiscall(ecx = eng, 1 stack argument; the target, 0x00424330 -> 0x00428470, `RET 4`)
//   if (r == 0) return 0;
//   e   = r->[0x10]            ; if (e == 0) return r;               // EAX = r (non-zero) here
//   if (e->[0x1C] == 0) return 0;                                   // EAX = 0 (`mov eax,[ecx+0x1c] ; test eax,eax ; jz`)
//   return e->vf0();                                                // `mov eax,[ecx] ; call [eax]`: ECX = e, no stack argument, the callee's EAX is returned
//
// Callee-EAX (R1, stricter wave rule): the vf0 receiver is a loaded pointer (any class): the call goes through a naked preload thunk with ECX = e and EAX = e's vtable pointer (what the
// original has in EAX at the call). The lab mocks slot 0 with a naked pass-through that sometimes returns its entry EAX. The pointer 0x006643E4 is a .rdata function pointer that the test
// patches (the way the IAT is patched in tests/lab/FUN_0041ba80.cpp) with a mock; the real GeomRefToPtr never runs. The pointer constants 0x006643D8 / 0x006643E4 are read through h2::g<>.
// Verified in the function lab (tests/lab/FUN_005d57f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,e ; mov eax,[ecx] ; call [eax]   (no stack argument)
__declspec(naked) uint32_t __stdcall F5D57F0_CallVf0(void* /*e*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005d57f0(void* /*ecx*/, void* /*edx*/, void* a) {
    if (h2::rd<uint32_t>(a, 0x16) != 0u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a));
    const uint32_t p = h2::g<uint32_t>(0x006643D8);          // .rdata: &g_pSysInterface
    const uint32_t h = h2::rd<uint32_t>(a, 0x1A);
    void* sys = h2::gp(p);
    void* eng = h2::rdp(sys, 0x98);
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const uint32_t r = reinterpret_cast<Fn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x006643E4)))(eng, h);
    if (r == 0u) return 0u;
    void* const rp = reinterpret_cast<void*>(static_cast<uintptr_t>(r));
    void* e = h2::rdp(rp, 0x10);
    if (e == nullptr) return r;
    if (h2::rd<uint32_t>(e, 0x1C) == 0u) return 0u;
    return F5D57F0_CallVf0(e);
}

} // namespace h2::impl
