// CHM2Button vtable slot 172 -- 0x00534430 -- forward unchanged to the embedded sub-object at this+0xB4 (0x005340A0).
//
//   uint32_t __thiscall CHM2Button_vf172(CHM2Button* this, uint32_t a, uint32_t b, uint32_t c);   // the callee's RET 0xC: 3 stack arguments; callers read EAX
//
// return 0x005340A0(this + 0xB4, a, b, c);        // `add ecx,0xB4 ; jmp 0x005340A0`: TAIL CALL, the 3 stack arguments pass through untouched
//
// EAX AT THE RET: the result of 0x005340A0, which begins `mov esi,ecx ; mov eax,[esi] ; call [eax]` (a full write of EAX) on every path, so the entry EAX never
// reaches its RET: a plain callThis is exact. (Its own last write on the compare paths is `fnstsw ax`, but EAX was fully written before that.)
// Verified in the function lab (tests/lab/CHM2Button_vf172.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Button_vf172(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    return h2::callThis<uint32_t>(0x005340A0, static_cast<uint8_t*>(self) + 0xB4, a, b, c);
}

} // namespace h2::impl
