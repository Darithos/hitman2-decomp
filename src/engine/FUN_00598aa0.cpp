// FUN_00598aa0 -- 0x00598AA0 -- CMoveAlongPath setter (a1, a2): this[0x24] = a1 ; this[0x28] = a2 ; return this->0x00598A00().
//
//   uint32_t __thiscall FUN_00598aa0(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the result of 0x00598A00
//
//   mov eax,[esp+4] ; mov edx,[esp+8] ; mov [ecx+0x24],eax ; mov [ecx+0x28],edx ; call 0x00598A00 (thiscall, no stack argument, ECX unchanged) ; ret 8
//
// Callee-EAX: 0x00598A00 calls 0x00598A70 first, whose first instruction is `mov eax,[ecx+0x24]`, so the callee never returns the caller's EAX unchanged (a plain call suffices).
// Verified in the function lab (tests/lab/FUN_00598aa0.cpp, 0x00598A00 mocked). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00598aa0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::wr<uint32_t>(self, 0x24, a1);
    h2::wr<uint32_t>(self, 0x28, a2);
    return h2::callThis<uint32_t>(0x00598A00, self);
}

} // namespace h2::impl
