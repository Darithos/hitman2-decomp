// FUN_00428120 -- 0x00428120 (51 bytes) -- geombuffer: slot 5 of the vtable 0x0063F598 (the dword 0x0063F5AC): round p->0xC->0x18 up to 16, hand p and that size
// to 0x00428670 on this->0x18, then to slot 18 of the object in the global 0x006A8C58 with the flags 0x7F0000.
//
//   uint32_t __thiscall FUN_00428120(void* this, void* p);   // RET 4; reads ECX first (`mov ecx,[ecx+0x18]`). Referenced only as data (no direct caller).
//
//   sub = this->0x18 ; n = (p->0xC->0x18 + 15) & ~15 ;
//   0x00428670(sub /*ECX*/, p, n) ;               // __thiscall: `sub [esp+4]... ; jmp 0x00428650` -> `jmp 0x005B06D0` (RET 8): two arguments popped
//   g = [0x006A8C58] ;                            // pointer global, used unchecked
//   return g->vf18(p, n, 0x7F0000) ;              // `call [edx+0x48]`: slot 18 = 0x48/4 of g's vtable (receiver unknown: a loaded global pointer)
// Pop counts (frame evidence, rule (az)): after the slot-18 call only `pop edi ; pop esi ; ret 4` follow; ESI / EDI are restored only when the two calls
// together popped the 5 pushed dwords; 0x00428670's chain ends in 0x005B06D0 `ret 8` (2 dwords), so slot 18 pops 3 (12 bytes).
// EAX = slot 18's result: callee-EAX rule: the call goes through a naked preload thunk that enters the slot with EAX = 0x00428670's result (the original's EAX
// at the call: nothing writes EAX in between) and EDX = the vtable pointer (the original's `mov edx,[ecx]`).
// Global read: 0x006A8C58 (pointer). Verified in the function lab (tests/lab/FUN_00428120.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __thiscall slot 18 (3 stack args, the slot pops them) entered with EAX = eaxIn and EDX = the vtable pointer, like the original.
__declspec(naked) uint32_t __fastcall F428120_Vf18(void* /*self*/, uint32_t /*eaxIn*/, uint32_t, uint32_t, uint32_t) {
    __asm {
        mov eax, edx
        mov edx, dword ptr [ecx]
        jmp dword ptr [edx + 0x48]
    }
}
} // namespace

uint32_t __fastcall FUN_00428120(void* self, void* /*edx*/, uint32_t p) {
    const void* const sub = h2::rdp(self, 0x18);
    const void* const q = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0xC);
    const uint32_t n = (h2::rd<uint32_t>(q, 0x18) + 0xFu) & 0xFFFFFFF0u;
    const uint32_t r = h2::callThis<uint32_t>(0x00428670, sub, p, n);
    void* const g = h2::gp(0x006A8C58);
    return F428120_Vf18(g, r, p, n, 0x007F0000u);
}

} // namespace h2::impl
