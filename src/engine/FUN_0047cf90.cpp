// FUN_0047cf90 -- 0x0047CF90 -- forward to 0x00613880 with the object as its stack argument and the object's field +0x6C as ECX: `push ecx ; mov ecx,[ecx+0x6c] ; call 0x00613880 ; ret`.
// Called from GetBoneFromPoint (0x0047CDD0) at 0x0047CDDC (`mov ecx,[ebp-0x58] ; call`; the result is stored in a local).
//
//   uint32_t __thiscall FUN_0047cf90(void* this);     // plain RET, no stack argument; EAX = the result of 0x00613880 (all of EAX)
//
//   return 0x00613880(ECX = [this+0x6C], this);      // callee: RET 4, one stack argument (this), ECX is set by us but never read by the callee (it reloads ECX before every use); __thiscall form keeps ECX = [this+0x6C]
//
// Callee-EAX: 0x00613880 loads EAX from [stack arg + 8] as its first act and every path ends in a `ret 4` after a write of EAX or in a tail `jmp [edx+0x94]` of a virtual method with EAX loaded
// ([eax+0x68]); the callee's EAX does not depend on the EAX it is entered with, so no preload thunk is needed (the lab mocks write EAX in full).
// Verified in the function lab (tests/lab/FUN_0047cf90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0047cf90(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00613880, h2::rdp(self, 0x6C), self);
}

} // namespace h2::impl
