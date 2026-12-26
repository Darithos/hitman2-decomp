// ZCutSeqDeleteObj_LoadInit -- 0x00497120 -- load-time init (vtable slot at 0x0064C784): read one flag from the stream argument, then register a message id with the engine object.
//
//   uint32_t __thiscall ZCutSeqDeleteObj_LoadInit(void* this, void* stream);   // RET 4; EAX = the full EAX of 0x004206E0
//
//   r = 0x005C1330(stream /*ECX*/);                       // __thiscall, no stack argument, plain RET (reads ECX first), a stream reader: result in all of EAX (ends `mov eax,edx`)
//   byte[this + 0x74] = (r != 0);                         // `test eax,eax ; setnz al ; mov [esi+0x74],al`
//   eng = [[0x006A8C64] + 0x98];                          // g_pSysInterface (pointer global, read unchecked) -> engine object
//   m   = 0x004206E0(eng /*ECX*/, 0x006887A4, 0, 0x006886C0, 0xE32);   // RegisterZMsg: __thiscall, 4 stack arguments, RET 0x10; pushes 0xE32, 0x6886C0, 0, 0x6887A4
//   word[this + 0x72] = (uint16_t)m;
//   return m;                                             // `mov [esi+0x72],ax ; pop esi ; ret 4` : EAX stays the callee's result
//
// Callee-EAX: 0x004206E0 begins `mov eax,fs:[0]` (its SEH prologue writes EAX before anything else) and ends `mov ax,bx` after an inner call, so what it leaves is its own value, never the
// caller's EAX (here the low byte was SETNZ'd): a plain call result is the original's EAX. 0x005C1330's result only feeds the flag. The string addresses (.data) are passed by address only.
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `mov ecx,[esp+8]` = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/ZCutSeqDeleteObj_LoadInit.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCutSeqDeleteObj_LoadInit(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x005C1330, stream);
    h2::wr<uint8_t>(self, 0x74, static_cast<uint8_t>(r != 0u ? 1u : 0u));
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t m = h2::callThis<uint32_t>(0x004206E0, eng, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006887A4))), 0u,
                                              static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006886C0))), 0xE32u);
    h2::wr<uint16_t>(self, 0x72, static_cast<uint16_t>(m));
    return m;
}

} // namespace h2::impl
