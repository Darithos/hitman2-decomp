// ZActionSwapItems_CallBack -- 0x00485710 -- callback of the swap-items action: asks the actor object for something with (3, 0) and then calls 0x0046FF80 on the member at this+0x10 (+4)
// with a 16-byte parameter block.
//
//   uint32_t __thiscall CallBack(void* this);   // plain RET; EAX = (r & 0xFFFFFF00) (`xor al,al` after the call)
//   [this+8]->vtable[0x2AC/4 = 171](3, 0);                                              // RET 8 (the original's stack is balanced only if the callee pops its two pushes); result ignored
//   r = 0x0046FF80(ECX = [this+0x10] + 4, [this+0xC], 0x3E99999A (0.3f), BLOCK{0, 0, 0, -1});   // RET 0x18 = 6 dwords (2 pushes + the 16-byte block pushed by value); EAX = 0 at the call
//   return r & 0xFFFFFF00;
// The direct call goes through a naked preload thunk (callee-EAX rule: EAX = 0 at the call, the callee may leave it untouched); the thunk receives the lab-resolved callee address (h2::resolveCall)
// so the lab can mock it. Verified in tests/lab/ZActionSwapItems_CallBack.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = this ; push the block {0,0,0,-1} and the two arguments ; eax = 0 ; call target
__declspec(naked) uint32_t __stdcall ZActionSwapItems_CallBack_Call46FF80(void* /*ecx*/, uint32_t /*arg*/, uintptr_t /*target*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push -1
        push 0
        push 0
        push 0
        push 0x3E99999A
        push edx
        mov  edx, eax
        xor  eax, eax
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZActionSwapItems_CallBack(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(h2::rdp(self, 0x08), 171, 3u, 0u);
    const uint32_t r = ZActionSwapItems_CallBack_Call46FF80((uint8_t*)h2::rdp(self, 0x10) + 4, h2::rd<uint32_t>(self, 0x0C), h2::resolveCall(0x0046FF80));
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
