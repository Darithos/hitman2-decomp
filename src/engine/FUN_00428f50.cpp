// FUN_00428f50 -- 0x00428F50 (54 bytes) -- geombuffer: slot 2 of the vtable 0x0063F598: look a2 up with 0x00422C00(a2, 0) (on the engine object
// g_pSysInterface->0x98) and forward to this's own slot 1: this->vf1(a1, found, a3, a4).
//
//   uint32_t __thiscall FUN_00428f50(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; reads ECX first (`mov esi,ecx`). Referenced
//                                                                                                       // only as data: the dword 0x0063F5A0 (no direct caller).
//
//   r = 0x00422C00(a2, 0) ;                       // ECX = [[0x006A8C64]+0x98] (the callee itself reads no ECX first), RET 8: two arguments
//   return this->vf1(a1, r, a3, a4) ;             // `call [edx+4]`: slot 1 = 4/4 of this's vtable (the table 0x0063F598 holds 0x00428F90 there, RET 0x10)
// Pop count of slot 1: 16 from the frame (rule (az)): after the call only `pop esi ; ret 0x10` follow, which restore ESI and return correctly only when the
// call popped its 4 pushed dwords. EAX = slot 1's result: callee-EAX rule: the call goes through a naked preload thunk that enters the slot with EAX = a1 (the
// original's `mov eax,[esp+0x14]` just before the call) and EDX = the vtable pointer (the original's `mov edx,[esi]`).
// Global read: 0x006A8C64 (pointer, used unchecked). Verified in the function lab (tests/lab/FUN_00428f50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __thiscall slot 1 (4 stack args, the slot pops them) entered with EAX = eaxIn and EDX = the vtable pointer, like the original.
__declspec(naked) uint32_t __fastcall F428F50_Vf1(void* /*self*/, uint32_t /*eaxIn*/, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        mov eax, edx
        mov edx, dword ptr [ecx]
        jmp dword ptr [edx + 4]
    }
}
} // namespace

uint32_t __fastcall FUN_00428f50(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00422C00, engine, a2, 0u);
    return F428F50_Vf1(self, a1, a1, r, a3, a4);
}

} // namespace h2::impl
