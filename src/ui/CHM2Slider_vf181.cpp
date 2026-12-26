// CHM2Slider vtable slot 181 -- 0x005345B0 -- when bit 0 of the byte at this+0x6C is set, forward to the embedded sub-object at this+0xE9 (0x00533E70).
//
//   uint32_t __thiscall CHM2Slider_vf181(CHM2Slider* this, uint32_t arg);       // RET 4; callers read EAX: see below
//
// if (!(byte[this+0x6C] & 1)) return <caller's EAX on entry>;                       // `ret 4` without writing EAX
// return 0x00533E70(this + 0xE9, arg);                                              // `add ecx,0xE9 ; jmp 0x00533E70`: TAIL CALL, 1 stack argument (the callee's RET 4)
//
// EAX AT THE RET: bit clear -> EAX is never written, so it is the CALLER's EAX on entry (`entryEax`; the hook stub copies it into EDX for functions whose second
// parameter is so named). Bit set -> the result of 0x00533E70, which starts with `mov esi,ecx ; mov eax,[esi]` (a full write of EAX) on every path, so the entry EAX
// never reaches its RET and a plain callThis is exact.
// Verified in the function lab (tests/lab/CHM2Slider_vf181.cpp), full EAX compared on both paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2Slider_vf181(void* self, uint32_t entryEax, uint32_t arg) {
    if ((rd<uint8_t>(self, 0x6C) & 1u) == 0u) return entryEax;
    return h2::callThis<uint32_t>(0x00533E70, static_cast<uint8_t*>(self) + 0xE9, arg);
}

} // namespace h2::impl
