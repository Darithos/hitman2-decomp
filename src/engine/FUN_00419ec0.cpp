// FUN_00419ec0 -- 0x00419EC0 (46 bytes) -- sysinterfacewintel: call this's slot 94 with the ADDRESS of the own argument slot a1 (a 4-byte, count-1 transfer
// into it, then a2, a3) and store the (possibly rewritten) a1 at this+0x1948.
//
//   uint32_t __thiscall FUN_00419ec0(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC; reads ECX first (`mov esi,ecx`). Referenced only as data:
//                                                                                          // the table 0x0063BEC0 and the dword 0x0063BFDC (no direct caller).
//
//   r = this->vf94(&a1, 4, 1, a2, a3) ;          // `lea ecx,[esp+0x18]` = the caller's a1 slot; slot 94 = 0x178/4 of this's vtable (receiver unknown: no stored
//                                                // vtable is known for this row)
//   this->0x1948 = a1 ;                           // re-read from the slot AFTER the call (`mov edx,[esp+8]`)
//   return r ;
// Pop count of slot 94: 20 bytes (5 dwords) from the frame (rule (az)): after the call `mov edx,[esp+8]` must read a1's slot and `pop esi ; ret 0xC` must
// restore ESI, both only true when the call popped its 5 pushed dwords.
// EAX = slot 94's result: callee-EAX rule: the call goes through a naked preload thunk that enters the slot with EAX = the vtable pointer (the original's
// `mov eax,[esi]`) and EDX = a2 (the original's `mov edx,[esp+8]` before the call).
// Writes own arg slot only through the callee (rule (ad)): RET 0xC (callee-pop), the hook's plain stub leaves the caller's slots in place, so &a1 is the
// caller's slot as in the original (rule (bb)); __declspec(safebuffers) so no /GS shadow copy of a1 is made (rule (bc)).
// No globals. Verified in the function lab (tests/lab/FUN_00419ec0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// __thiscall slot 94 (5 stack args, the slot pops them) entered with EAX = the vtable pointer and EDX = edxIn, like the original.
__declspec(naked) uint32_t __fastcall F419EC0_Vf94(void* /*self*/, uint32_t /*edxIn*/, uint32_t*, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 0x178]
    }
}
} // namespace

__declspec(safebuffers) uint32_t __fastcall FUN_00419ec0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    const uint32_t r = F419EC0_Vf94(self, a2, &a1, 4u, 1u, a2, a3);
    h2::wr<uint32_t>(self, 0x1948, *static_cast<volatile uint32_t*>(&a1));
    return r;
}

} // namespace h2::impl
