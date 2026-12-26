// FUN_005c17b0 -- 0x005C17B0 -- destructor body of the abstract message hash-map base class (vtable 0x0065F618): install the base vtable and free the buffer at this+4 through the global allocator.
//
//   uint32_t __thiscall FUN_005c17b0(void* this);        // plain RET, no stack argument; EAX = the free routine's EAX / the caller's EAX (CALLEE-EAX, see below)
//
//   p = this->4;                                          // `mov eax,[ecx+4]`
//   this[0] = 0x0065F618;                                 // vtable
//   alloc = [[0x006643CC]];                               // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58; the original reads that global once
//   if (alloc != 0) return alloc->vf3(p);                 // `mov edx,[ecx] ; call [edx+0xC]`: __thiscall, ONE stack argument (popped by the callee), ECX = alloc, EAX = p, EDX = the vtable
//   return 0x005A0D12(p);                                 // `call 0x005A0D12 ; pop ecx ; ret`: the CRT free, __cdecl, one argument (`push eax` before the test), EAX = p at the call, ECX = 0
//
// CALLEE-EAX: in every path EAX is p (the value read from this+4) when the free routine is entered, and the routine may leave it alone: the CRT free 0x005A0D12 returns straight away for p == 0 (leaky,
// tools/audit_callee_eax.py) and the allocator's slot 3 is 0x0041B8B0 (not leaky) or the base class's 0x0041A9D0 (leaky) (as in src/ui/ZWINOBJSPRITEHOLDER_vf025.cpp, which has the same free tail). The helpers
// below load ECX, EAX and EDX like the original before the call, so a target that returns without writing EAX hands p back, exactly as the original; the function's EAX is the call's EAX in both paths.
// ARITY (RET 4): slot 3 of the allocator vtables 0x0063C158 / 0x0063C078 (both RET 4); the CRT free is __cdecl (`push eax ; call ; pop ecx`).
// Callers (the chain of destructors: FUN_00424CA0 0x00424CE1, FUN_004250D0 0x00425111, the SEH unwinders 0x0062B974 ...): `mov ecx,<this> ; call`, nothing pushed: __thiscall, no stack arguments.
// Globals: 0x006643CC is .rdata (constant, read with g<>); the allocator global 0x006A8C58 is reached THROUGH it (a pointer fixture in the lab test), read once.
// UNCHECKED BY THE LAB: the real allocator / CRT code (mocked), and that the allocator object always has vtable 0x0063C158 / 0x0063C078.
// Verified in the function lab (tests/lab/FUN_005c17b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4), entered like the original.
__declspec(naked) uint32_t __stdcall FUN_005c17b0_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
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
__declspec(naked) uint32_t __stdcall FUN_005c17b0_CallCdecl1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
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

uint32_t __fastcall FUN_005c17b0(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 4);
    h2::wr<uint32_t>(self, 0, 0x0065F618u);
    const void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (alloc != nullptr) {
        const uint32_t vt = h2::rd<uint32_t>(alloc, 0);
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0xC);
        return FUN_005c17b0_CallThis1(fn, P(alloc), p, vt, p);
    }
    return FUN_005c17b0_CallCdecl1(h2::resolveCall(0x005A0D12), 0u, p, p);
}

} // namespace h2::impl
