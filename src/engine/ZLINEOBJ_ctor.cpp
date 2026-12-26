// ZLINEOBJ_ctor -- 0x004C0670 -- construct a ZLINEOBJ: run the ZCHAROBJ constructor on it, clear the two line fields and install the ZLINEOBJ vtable.
//
//   ZLINEOBJ* __thiscall ZLINEOBJ_ctor(ZLINEOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this (the original returns ESI)
//
// callThis(0x004BB050, this, a1, a2, a3);       // ZCHAROBJ_ctor, __thiscall, RET 12 (result not used: EAX is rewritten right after)
// dword[this+0x128] = 0;  dword[this+0x12C] = 0;  dword[this] = 0x00650EB0;      // stored in this order; 0x00650EB0 = the ZLINEOBJ vtable
// return this;                                  // `mov eax,esi`
// The original loads its three stack arguments before the call and pushes them again unchanged (a3, a2, a1 in push order), so they are passed straight through.
// Verified in the function lab (tests/lab/ZLINEOBJ_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLINEOBJ_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004BB050, self, a1, a2, a3);
    wr<uint32_t>(self, 0x128, 0u);
    wr<uint32_t>(self, 0x12C, 0u);
    wr<uint32_t>(self, 0, 0x00650EB0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
