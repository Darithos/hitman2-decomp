// ZActivateBinoculars_Init -- 0x004AE9B0 -- script-object init (vtable slot at 0x0064E5A0): register a message id with the engine object and store its low word at this->0x72.
//
//   uint32_t __thiscall ZActivateBinoculars_Init(void* this, uint32_t a1, uint32_t a2);   // RET 8 (a1, a2 are never read); EAX = the full EAX of 0x004206E0
//
//   eng = [[0x006A8C64] + 0x98];                                   // g_pSysInterface (pointer global, read unchecked) -> engine object
//   r   = 0x004206E0(eng /*ECX*/, 0x00687268, 0, 0x00689C70, 0x2CF);   // RegisterZMsg: __thiscall, 4 stack arguments, RET 0x10; pushes: 0x2CF, 0x689C70, 0, 0x687268
//   word[this + 0x72] = (uint16_t)r;
//   return r;                                                      // `mov [esi+0x72],ax ; pop esi ; ret 8` : EAX stays the callee's result
//
// Callee-EAX: 0x004206E0 begins `mov eax,fs:[0]` (its SEH prologue writes EAX before anything else) and ends `mov ax,bx` after an inner call, so the upper 16 bits it leaves are its own
// (never the caller's EAX, which here is the g_pSysInterface pointer): a plain call result is the original's EAX. The string addresses 0x00687268 / 0x00689C70 (.data) are passed by address only.
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `ret 8`).
// Verified in the function lab (tests/lab/ZActivateBinoculars_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZActivateBinoculars_Init(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, eng, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00687268))), 0u,
                                              static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00689C70))), 0x2CFu);
    h2::wr<uint16_t>(self, 0x72, static_cast<uint16_t>(r));
    return r;
}

} // namespace h2::impl
