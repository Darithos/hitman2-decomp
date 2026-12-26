// FUN_005b5e30 -- 0x005B5E30 -- operator_delete with the pointer in ECX: free ECX through the global allocator (vtable slot 3), or through the CRT free when there is no allocator.
//
//   uint32_t __fastcall FUN_005b5e30(void* p /*ECX*/);               // plain RET, no stack argument: ECX = the pointer to free (callers 0x005B84CC, 0x005B84D3, 0x005B5BBC, 0x005B5BFD, 0x005B8DA6:
//                                                                    //   `mov ecx,[reg+0xC] ; call` / `mov ecx,esi ; call`); the original pushes its ECX as the argument of the free routine
//
//   a = [[0x006643CC]];                                 // 0x006643CC (.rdata) = the ADDRESS of the allocator global 0x006A8C58; read once
//   if (a != 0) return a->vf3(p);                       // `mov edx,[eax] ; mov ecx,eax ; call [edx+0xC] ; ret`: slot 3 takes one stack argument (RET 4); here EAX = a, ECX = a, EDX = its vtable
//   return 0x005A0D12(p);                               // `call 0x005A0D12 ; pop ecx ; ret`: CRT free, __cdecl (the pushed ECX is its argument); EAX = 0 and ECX = p at the call
//
// EAX AT THE RET (CALLEE-EAX): the result of the free routine, which can leave EAX alone (the allocator slot 3 is 0x0041B8B0 or the leaky 0x0041A9D0, the CRT free returns at once for
// p == 0). So both calls go through naked thunks that load ECX, EAX and EDX like the original (ZWINOBJSPRITEHOLDER_vf025's helpers): a callee that returns without writing EAX hands back
// the original's entry values (alloc, or 0).
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global). 0x005A0D12 does not read ECX (its `push ecx` only reserves a stack slot).
// Verified in the function lab (tests/lab/FUN_005b5e30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4), entered like the original's virtual call.
__declspec(naked) uint32_t __stdcall FUN_005b5e30_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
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
__declspec(naked) uint32_t __stdcall FUN_005b5e30_CallCdecl1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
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

uint32_t __fastcall FUN_005b5e30(void* p, void* /*edx*/) {
    const void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (alloc != nullptr) {
        const uint32_t vt = h2::rd<uint32_t>(alloc, 0);
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0xC);
        return FUN_005b5e30_CallThis1(fn, P(alloc), P(alloc), vt, P(p));
    }
    return FUN_005b5e30_CallCdecl1(h2::resolveCall(0x005A0D12), P(p), 0u, P(p));
}

} // namespace h2::impl
