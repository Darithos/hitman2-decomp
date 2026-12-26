// ZWINOBJSPRITEHOLDER vtable slot 56 -- 0x005ADFC0 -- the engine's `malloc(this->0x10 * 4 + 0x10)`: ask the allocator object's slot 1 when an allocator exists, else the CRT malloc (0x005A0D7B).
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf056(ZWINOBJSPRITEHOLDER* this);    // plain RET (no stack argument); EAX = the allocation routine's EAX
//
//   n     = this->0x10;                           // mov eax,[ecx+0x10]  (ECX = this is replaced by the allocator below)
//   cell  = [0x006643CC];                         // .rdata constant = 0x006A8C58, the ADDRESS of the allocator-pointer global
//   alloc = [cell];                               // the allocator object (null before the system is up)
//   size  = n * 4 + 0x10;                         // lea eax,[eax*4+0x10]: 32-bit wrap-around, executed BEFORE the jz (the flags of `test ecx,ecx` survive lea)
//   if (alloc) return alloc->slot1(size);         // `mov edx,[ecx]; push eax; call [edx+4]; ret`: __thiscall RET 4 target, ECX = alloc, EAX = size, EDX = the allocator's vtable
//   return 0x005A0D7B(size & 0x1FFFFFFF);         // `and eax,0x1FFFFFFF; push eax; call 0x5A0D7B; add esp,4; ret`: the CRT malloc, __cdecl, EAX = the masked size, ECX = 0 (alloc)
//
// EAX AT THE RET: the result of the last call. The allocator's slot 1 (0x0041B630, RET 4; base class 0x0041A940, RET 4) and the CRT malloc 0x005A0D7B write the full EAX on every path
// (tools/audit_callee_eax.py: not leaky), but the call goes through a helper that loads ECX/EAX/EDX like the original (EAX = size, EDX = vtable) anyway, so a leaky target would
// behave identically.
// Globals: 0x006643CC is .rdata (a constant, read with g<>, not declared); the allocator global 0x006A8C58 is reached THROUGH it (the lab test declares it as a pointer fixture).
// UNCHECKED BY THE LAB: the real allocator/CRT code (mocked); that the allocator object is always of the vtable 0x0063C158/0x0063C078 class (one constructor stores it).
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf056.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4).
__declspec(naked) uint32_t __stdcall ZWINOBJSPRITEHOLDER_vf056_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
// ecx = ecxv ; eax = eaxIn ; push a ; call fn ; add esp,4   -- an original __cdecl callee with ONE stack argument (the caller removes it).
__declspec(naked) uint32_t __stdcall ZWINOBJSPRITEHOLDER_vf056_CallCdecl1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call dword ptr [esp + 8]
        add  esp, 4
        ret  16
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf056(void* self, void* /*edx*/) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x10);
    const uint32_t cell = h2::g<uint32_t>(0x006643CC);
    const void* const alloc = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(cell)), 0);
    const uint32_t size = n * 4u + 0x10u;
    if (alloc != nullptr) {
        const uint32_t vt = h2::rd<uint32_t>(alloc, 0);
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 4);
        return ZWINOBJSPRITEHOLDER_vf056_CallThis1(fn, P(alloc), size, vt, size);
    }
    const uint32_t masked = size & 0x1FFFFFFFu;
    return ZWINOBJSPRITEHOLDER_vf056_CallCdecl1(h2::resolveCall(0x005A0D7B), 0u, masked, masked);
}

} // namespace h2::impl
