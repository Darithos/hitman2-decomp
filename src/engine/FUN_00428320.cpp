// FUN_00428320 -- 0x00428320 -- geombuffer.cpp: release the slot of an element `a` in a pointer table: look the element up (0x004282C0), ask the pool object [this+8] (virtual slot 4) whether the
// pointer is valid and, if so, clear its table slot ([[this+0xC] + (([[this+8]+0x10] & ptr) * 4)] = 0).
//
//   uint32_t __thiscall FUN_00428320(void* this, void* a);   // RET 4; EAX = partial: AL = 0 / 1, bits 8..31 as described below
//
//   if ([a+0x3C] & 0x08000000) return a & 0xFFFFFF00;                 // `xor al,al`: EAX = the argument pointer with AL cleared
//   p = 0x004282C0(this, a);                                          // __thiscall (it hands ECX on to 0x00428260), RET 4: one stack argument; a pointer (0 = not found)
//   if (!p) return 0;                                                 // EAX = p = 0, `xor al,al`
//   r = ([this+8])->vf4(p);                                           // call [[o]+0x10], ONE stack argument (RET 4 in the receiver; the original pushes 1 and fixes nothing up afterwards)
//   if (!(r & 0xFF)) return r & 0xFFFFFF00;                           // `test al,al ; jz` -> `xor al,al`: EAX = the virtual call's result with AL cleared
//   t = [this+0xC];  [t + (([[this+8]+0x10] & p) * 4)] = 0;           // [this+8] is RE-READ, then [this+0xC]
//   return ([this+0xC] & 0xFFFFFF00) | 1;                             // `mov al,1`: EAX = the table pointer just loaded with AL = 1
//
// Virtual call (slot 4 = [vtable+0x10]/4, receiver = the object stored at this+0x8, class not visible here: receiver unknown slot 4; the original's own stack balance proves a 1-argument
// pop for its real receivers): its result reaches EAX, so it goes through a naked preload thunk that enters the callee with EAX = the vtable pointer, as the original does (`mov eax,[ecx]`).
// Callee EAX of 0x004282C0: it ends in `mov eax,[eax]` after the call to 0x00428260 (always a full write). Verified in the function lab (tests/lab/FUN_00428320.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; push [esp+8](arg) ; call [eax+0x10] ; ret 8     (EAX = the vtable pointer at the call, ECX = obj)
__declspec(naked) uint32_t __stdcall F8320_V4(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 10h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00428320(void* self, void* /*edx*/, void* a) {
    if (h2::rd<uint32_t>(a, 0x3C) & 0x08000000u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a)) & 0xFFFFFF00u;
    const uint32_t p = h2::callThis<uint32_t>(0x004282C0, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a)));
    if (p == 0u) return 0u;
    const uint32_t r = F8320_V4(h2::rdp(self, 8), p);
    if ((r & 0xFFu) == 0u) return r & 0xFFFFFF00u;
    void* const pool = h2::rdp(self, 8);
    const uint32_t mask = h2::rd<uint32_t>(pool, 0x10);
    void* const table = h2::rdp(self, 0xC);
    h2::wr<uint32_t>(table, static_cast<uintptr_t>((mask & p) * 4u), 0u);
    return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(table)) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
