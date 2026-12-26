// FUN_005e74f0 -- 0x005E74F0 -- lookup with a default: a == 0 -> return [this+0x7A], else tail-jump into 0x005E8450 with ECX = this+0x5E and the same argument.
//
//   uint32_t __thiscall FUN_005e74f0(void* this, uint32_t a);      // RET 4 (two callers, 0x005DBF66 / 0x005DBF76: `push eax ; mov ecx,esi ; call ; mov ebx,eax ; cmp ebx,-1`)
//
//   if (a == 0) return [this+0x7A] ;                                  // full dword (`mov eax,[ecx+0x7A]`)
//   return 0x005E8450(ECX = this + 0x5E, a) ;                         // `jmp` (tail call): __thiscall, one stack argument (RET 4: it pops our argument and returns to our caller); EAX = its result,
//                                                                     //   written in full on every path (`or eax,-1` / `mov eax,[..]`)
//
// Verified in the function lab (tests/lab/FUN_005e74f0.cpp: the tail target is mocked at the jmp site 0x005E74FF). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e74f0(void* self, void* /*edx*/, uint32_t a) {
    if (a == 0u) return h2::rd<uint32_t>(self, 0x7A);
    return h2::callThis<uint32_t>(0x005E8450, static_cast<uint8_t*>(self) + 0x5E, a);
}

} // namespace h2::impl
