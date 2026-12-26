// ZWINOBJSPRITEHOLDER vtable slot 55 -- 0x005ADFA0 -- the engine's `free(p)`: hand p to the allocator object's slot 3 when an allocator exists, else to the CRT free (0x005A0D12).
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf055(void* this /*unused*/, void* p);    // RET 4; EAX = the free routine's EAX (see below)
//
//   cell  = [0x006643CC];                         // .rdata constant = 0x006A8C58, the ADDRESS of the allocator-pointer global (mov eax,[0x6643cc])
//   alloc = [cell];                               // mov ecx,[eax]: the allocator object (the global 0x006A8C58; null before the system is up / after shutdown)
//   if (alloc) return alloc->slot3(p);            // `mov edx,[ecx]; jmp [edx+0xC]`: TAIL jump, ECX = alloc, EAX = cell, EDX = the allocator's vtable, p stays on the stack
//   return 0x005A0D12(p);                         // `mov ecx,[esp+4]; push ecx; call 0x5A0D12; pop ecx; ret 4`: the CRT free, __cdecl, EAX = cell at the call, ECX = p
//
// `this` is never read (the first instruction loads a constant). EAX AT THE RET (CALLEE-EAX): both targets can return WITHOUT writing EAX: the CRT free 0x005A0D12 returns straight away
// for p == 0 (`test esi,esi; jz` -> `pop esi; leave; ret`, tools/audit_callee_eax.py: leaky), and the allocator's slot 3 is 0x0041B8B0 (not leaky) for the object that the
// constructor 0x0041B250 stores in 0x006A8C58 (vtable 0x0063C158; its base class's slot 3 0x0041A9D0 IS leaky, so the preload costs nothing). The original's EAX at both
// calls is `cell` (= 0x006A8C58): the helpers below load EAX = cell (and ECX/EDX like the original) before the call, so a target that leaves EAX alone hands `cell` back.
// ARITY (RET 4): slot 3 of the allocator's vtable 0x0063C158 = 0x0041B8B0 (RET 4) and of its base 0x0063C078 = 0x0041A9D0 (RET 4); the CRT free is __cdecl (the caller pops).
// Globals: 0x006643CC is .rdata (a constant, read with g<>, not declared); the allocator global 0x006A8C58 is reached THROUGH it (the lab test declares it as a pointer fixture).
// UNCHECKED BY THE LAB: the real allocator/CRT code (mocked), and that the allocator object always has vtable 0x0063C158/0x0063C078 (it is created by exactly one constructor).
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf055.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4), entered like the original's tail jump.
__declspec(naked) uint32_t __stdcall ZWINOBJSPRITEHOLDER_vf055_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
// ecx = ecxv ; eax = eaxIn ; push a ; call fn ; pop ecx   -- an original __cdecl callee with ONE stack argument (the caller removes it).
__declspec(naked) uint32_t __stdcall ZWINOBJSPRITEHOLDER_vf055_CallCdecl1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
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

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf055(void* /*self*/, void* /*edx*/, uint32_t p) {
    const uint32_t cell = h2::g<uint32_t>(0x006643CC);
    const void* const alloc = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(cell)), 0);
    if (alloc != nullptr) {
        const uint32_t vt = h2::rd<uint32_t>(alloc, 0);
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0xC);
        return ZWINOBJSPRITEHOLDER_vf055_CallThis1(fn, P(alloc), cell, vt, p);
    }
    return ZWINOBJSPRITEHOLDER_vf055_CallCdecl1(h2::resolveCall(0x005A0D12), p, cell, p);
}

} // namespace h2::impl
