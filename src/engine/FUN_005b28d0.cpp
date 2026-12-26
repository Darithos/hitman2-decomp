// FUN_005b28d0 -- 0x005B28D0 -- destructor of a small list object (an intrusive list head: this->[0] points at the first node, this+4 is the empty marker): free the first node.
// Also reached through the 5-byte thunk at 0x00403D70 (thunk_FUN_005b28d0) and called directly (FUN_00403cf0, FUN_00413c30, ...).
//
//   uint32_t __thiscall FUN_005b28d0(void* this);     // plain RET, no stack argument
//
//   node = this->[0];
//   if (node == this + 4) return node;                 // empty: `mov eax,[ecx] ; add ecx,4 ; cmp eax,ecx ; jz ret` -> EAX = node
//   a = [[0x006643CC]];                                // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58
//   if (a != 0) return a->vf3(node);                   // call [vt+0xC], ECX = a, one stack argument (target 0x0041B8B0: RET 4)
//   else        return 0x005A0D12(node);               // CRT free: __cdecl, the argument was pushed before the test (`push eax ; jz`), `add esp,4` after
//
// EAX AT THE RET: the result of the free call, or `node`. The original's EAX at BOTH calls is `node` and never changes before them; 0x005A0D12 returns straight away (`jz ret`) for a null
// argument, so it hands back the entry EAX = node; the allocator slot (0x0041B8B0) writes EAX itself (the vf56 result with `mov al,bl`). To keep the null-pointer path exact, both
// calls go through naked thunks that load EAX = node first (like the original), the second one resolving 0x005A0D12 through h2::resolveCall so the lab can mock it.
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global). Verified in the function lab (tests/lab/FUN_005b28d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_005b28d0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall FUN_005b28d0_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call FUN_005b28d0_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov ecx, alloc ; mov eax, node ; push eax ; mov edx,[ecx] ; call [edx+0xC] ; ret 8   -- the original's sequence: EAX = node at the call
__declspec(naked) uint32_t __stdcall FUN_005b28d0_CallAllocFree(void* /*alloc*/, uint32_t /*node*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push eax
        mov  edx, [ecx]
        call dword ptr [edx + 0xC]
        ret  8
    }
}
// mov eax, node ; push eax ; call 0x005A0D12 ; add esp,4 ; ret 4   -- cdecl free with EAX = node at the call
__declspec(naked) uint32_t __stdcall FUN_005b28d0_CallCrtFree(uint32_t /*node*/) {
    __asm {
        push 0x005A0D12
        call FUN_005b28d0_ResEdx
        mov  eax, [esp + 4]
        push eax
        call edx
        add  esp, 4
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005b28d0(void* self, void* /*edx*/) {
    const uint32_t node = h2::rd<uint32_t>(self, 0);
    if (node == static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 4u) return node;
    void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (alloc != nullptr) return FUN_005b28d0_CallAllocFree(alloc, node);
    return FUN_005b28d0_CallCrtFree(node);
}

} // namespace h2::impl
