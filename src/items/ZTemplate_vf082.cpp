// ZTemplate vtable slot 82 -- 0x004422A0 -- base update (0x00425D50), then a TAIL JUMP to the global handler [0x006A8C88] (g_pInt3Handler), or INT3 when the handler is null.
//
//   uint32_t __thiscall ZTemplate_vf082(ZTemplate* this);    // RET 0; EAX = whatever the handler leaves in EAX (tail jump: the handler returns to our caller)
//
//   thiscall 0x00425D50(this);                   // `jmp 0x00404C80`, which is a bare RET (changes neither EAX nor ECX); the result is dead (EAX is overwritten by `mov eax,[g]`)
//   h = [0x006A8C88];                            // g_pInt3Handler (read once, after the call)
//   if (h) jmp h;                                // `jmp eax` with EAX = h and ECX = this at the transfer; the handler's EAX is the function's result
//   else   INT3;                                 // last instruction of the function: what follows is the padding / the next function (ZTemplate_vf083), i.e. unobservable
//
// The handler's type is `void (__fastcall *)(void)`: it takes no arguments, so a CALL from a helper instead of the original's JMP is equivalent for it (it only sees a different return
// address). The tail part is a naked helper (`mov eax,edx; test; jz int3; jmp eax`) called with ECX = this, EDX = h: EAX = h and ECX = this at the transfer exactly like the original,
// and the handler's EAX (a handler that returns without writing EAX hands h back) reaches our caller unchanged. After the INT3 the helper returns EAX = 0 (= h): the original would
// run on into the padding / the next function, which no caller can observe (without a debugger the INT3 kills the process).
// EAX AT THE RET: the handler's EAX (callee-EAX rule: preloaded with h like the original). 0x00425D50 is dead in EAX.
// Unchecked by the lab: the real callee 0x00425D50 -> 0x00404C80 (mocked by a register-preserving logger), the real handler (a mock), EDX at the handler (the original passes its
// own entry EDX through, we pass h; irrelevant for a void(void) handler) and what runs after an INT3.
// Verified in the function lab (tests/lab/ZTemplate_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = this, EDX = handler. mov eax,h ; if h==0 INT3 ; else tail jump (the handler returns to our caller).
__declspec(naked) uint32_t __fastcall ZTemplate_vf082_Tail(void* /*self*/, uint32_t /*h*/) {
    __asm {
        mov  eax, edx
        test eax, eax
        jz   L_int3
        jmp  eax
    L_int3:
        int  3
        ret
    }
}
} // namespace

uint32_t __fastcall ZTemplate_vf082(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00425D50, self);
    return ZTemplate_vf082_Tail(self, h2::g<uint32_t>(0x006A8C88));
}

} // namespace h2::impl
