// CCutSequenceSoundEnvironment_LoadInit -- 0x00495C30 -- load-time init of the "sound environment" cut-sequence event: run the base loader 0x00493F50 on the script record `a`, read three
// dwords (this+0x7E, +0x82, +0x86 via 0x005C1330) and one (this+0x8E via 0x005C1430) from it, then clear this+0x7A and return its address.
//
//   uint32_t __thiscall CCutSequenceSoundEnvironment_LoadInit(void* this, void* a);   // RET 4; EAX = this + 0x7A (the `lea eax,[esi+0x7a]`), on every path
//
//   0x00493F50(this, a);                                    // __thiscall, RET 4; result ignored
//   [this+0x7E] = 0x005C1330(a);  [this+0x82] = 0x005C1330(a);  [this+0x86] = 0x005C1330(a);  [this+0x8E] = 0x005C1430(a);   // __thiscall (ECX = a), plain RET, all of EAX written
//   p = this + 0x7A;
//   if (p != &a) *p = 0;                                    // `lea ecx,[esp+0xc] ; cmp eax,ecx ; jz`: compares with the ADDRESS of the stack argument (never equal in the game: heap object
//                                                           // vs stack slot; the equal path cannot be driven in the lab)
//   return p;
//
// Callee-EAX: every result is stored, the return value is the `lea`, no callee result reaches EAX.
// Verified in the function lab (tests/lab/CCutSequenceSoundEnvironment_LoadInit.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceSoundEnvironment_LoadInit(void* self, void* /*edx*/, void* a) {
    h2::callThis<uint32_t>(0x00493F50, self, a);
    h2::wr<uint32_t>(self, 0x7E, h2::callThis<uint32_t>(0x005C1330, a));
    h2::wr<uint32_t>(self, 0x82, h2::callThis<uint32_t>(0x005C1330, a));
    h2::wr<uint32_t>(self, 0x86, h2::callThis<uint32_t>(0x005C1330, a));
    h2::wr<uint32_t>(self, 0x8E, h2::callThis<uint32_t>(0x005C1430, a));
    const uintptr_t p = reinterpret_cast<uintptr_t>(self) + 0x7Au;
    if (p != reinterpret_cast<uintptr_t>(&a)) h2::wr<uint32_t>(self, 0x7A, 0u);
    return static_cast<uint32_t>(p);
}

} // namespace h2::impl
