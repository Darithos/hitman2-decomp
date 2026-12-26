// ZWINOBJSPRITEHOLDER vtable slot 25 -- 0x005AE630 -- free a node p unless it is the embedded node at this+0x1C: allocator slot 3 when an allocator exists, else the CRT free (0x005A0D12).
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf025(ZWINOBJSPRITEHOLDER* this, void* p);    // RET 4; EAX = p when p == this+0x1C, else the free routine's EAX (see below)
//
//   if (p == this + 0x1C) return p;                   // `mov eax,[esp+4]; add ecx,0x1C; cmp eax,ecx; jz ret`: EAX = p (the argument), nothing is freed
//   cell  = [0x006643CC];                             // .rdata constant = 0x006A8C58, the ADDRESS of the allocator-pointer global
//   alloc = [cell];                                   // the allocator object (null before the system is up)
//   if (alloc) return alloc->slot3(p);                // `mov edx,[ecx]; mov [esp+4],eax; jmp [edx+0xC]`: TAIL jump, ECX = alloc, EAX = p, EDX = the allocator's vtable
//   return 0x005A0D12(p);                             // `push eax; call 0x5A0D12; pop ecx; ret 4`: the CRT free, __cdecl, EAX = p at the call, ECX = 0 (alloc)
//
// EAX AT THE RET (CALLEE-EAX): in every path the original's EAX is p when it reaches the free routine, and the routine may leave it alone: the CRT free 0x005A0D12 returns straight away
// for p == 0 (leaky, tools/audit_callee_eax.py), and the allocator slot 3 is 0x0041B8B0 (not leaky; the base class's 0x0041A9D0 is leaky). The helpers below load EAX = p, ECX and EDX
// like the original before the call, so a target that returns without writing EAX hands p back, exactly as the original. (p == this+0x1C returns p directly.)
// ARITY (RET 4): slot 3 of the allocator vtables 0x0063C158 / 0x0063C078 (0x0041B8B0 / 0x0041A9D0, both RET 4); the CRT free is __cdecl. `this` is only used for the comparison.
// Globals: 0x006643CC is .rdata (constant, read with g<>); the allocator global 0x006A8C58 is reached THROUGH it (declared as a pointer fixture by the lab test).
// UNCHECKED BY THE LAB: the real allocator/CRT code (mocked), and that the allocator object always has vtable 0x0063C158/0x0063C078.
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf025.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4), entered like the original's tail jump.
__declspec(naked) uint32_t __stdcall ZWINOBJSPRITEHOLDER_vf025_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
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
__declspec(naked) uint32_t __stdcall ZWINOBJSPRITEHOLDER_vf025_CallCdecl1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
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

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf025(void* self, void* /*edx*/, uint32_t p) {
    if (p == P(self) + 0x1Cu) return p;
    const uint32_t cell = h2::g<uint32_t>(0x006643CC);
    const void* const alloc = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(cell)), 0);
    if (alloc != nullptr) {
        const uint32_t vt = h2::rd<uint32_t>(alloc, 0);
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0xC);
        return ZWINOBJSPRITEHOLDER_vf025_CallThis1(fn, P(alloc), p, vt, p);
    }
    return ZWINOBJSPRITEHOLDER_vf025_CallCdecl1(h2::resolveCall(0x005A0D12), 0u, p, p);
}

} // namespace h2::impl
