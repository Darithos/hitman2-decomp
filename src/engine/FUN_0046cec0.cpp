// FUN_0046cec0 -- 0x0046CEC0 -- (vtable slot at 0x0064814C, no direct caller) write one BYTE value into an in-memory stream as a 4-byte record: check that the record fits, store
// the zero-extended byte as a dword at the write cursor and advance the cursor by 4.
//
//   uint32_t __thiscall FUN_0046cec0(void* this, uint32_t v);     // RET 4; EAX = this->cursor + 4 (the `add eax,4` result), or the overflow handler's result
//
//   e = [this+8] + 4 ;                                           // cursor (a pointer), 32-bit wrap-around
//   if (e > [this+0xC]) { h = [0x006A8C88]; if (h) EAX = h() ; else { INT3 ; EAX = 0 } }     // `cmp eax,ecx ; jbe` (unsigned): the stream limit is exceeded
//   [ [this+8] ] = (uint8_t)v ;                                  // `movzx ecx, byte [esp+8]`, the cursor is RE-READ from memory after the handler, a full dword is stored
//   [this+8] += 4 ;                                              // read-modify-write of the memory field
//   return e / the handler's EAX ;
//
// EAX AT THE RET: nothing writes EAX after the check, so it is the add result e on the normal path, and on the overflow path whatever the handler leaves (EAX at the call is the handler
// address, so a handler that returns without writing EAX hands its own address back; with a null handler EAX = 0 and execution continues after the INT3). The handler call therefore
// goes through a naked thunk (EAX = handler address, ECX = [this+0xC] as in the original; EDX is not set up by the original and is whatever the loads left). The handler is the same
// global function pointer other destructors call (g_pInt3Handler, 0x006A8C88): it is assumed to read no register and no stack argument.
// Verified in the function lab (tests/lab/FUN_0046cec0.cpp): the handler is a naked EAX pass-through mock that may also move the cursor. Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,edx ; call eax   (ECX = the stream limit as in the original, EAX = the handler address at the call)
__declspec(naked) uint32_t __fastcall FUN_0046cec0_CallHandler(uint32_t /*ecxIn*/, uint32_t /*handler*/) {
    __asm {
        mov  eax, edx
        call eax
        ret
    }
}
// the overflow path: mov eax,[0x006A8C88] ; test eax,eax ; jz brk ; call eax ; ... brk: int3   (EAX = 0 after the INT3)
uint32_t FUN_0046cec0_Overflow(uint32_t limit) {
    const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
    if (handler == 0u) {
        __debugbreak();
        return 0u;
    }
    return FUN_0046cec0_CallHandler(limit, handler);
}
} // namespace

uint32_t __fastcall FUN_0046cec0(void* self, void* /*edx*/, uint32_t v) {
    uint32_t eax = h2::rd<uint32_t>(self, 8) + 4u;
    const uint32_t limit = h2::rd<uint32_t>(self, 0xC);
    if (eax > limit) eax = FUN_0046cec0_Overflow(limit);
    h2::wr<uint32_t>(h2::rdp(self, 8), 0, v & 0xFFu);
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) + 4u);
    return eax;
}

} // namespace h2::impl
