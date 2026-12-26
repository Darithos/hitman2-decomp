// ZPANEL_ctor -- 0x004C0DD0 -- constructor of ZPANEL: runs the ZWINGROUP constructor (0x004B9010) with the three arguments, then installs the ZPANEL vtable.
//
//   uint32_t __thiscall ZPANEL_ctor(ZPANEL* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this
//
// callThis(0x004B9010, this, a1, a2, a3);          // base constructor (RET 12); its result is not used (EAX is overwritten by `mov eax,esi`)
// *(uint32_t*)(this + 0) = 0x00651128;             // ZPANEL vtable (written AFTER the base constructor, which sets its own vtable)
// return this;
// Verified in the function lab (tests/lab/ZPANEL_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPANEL_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004B9010, self, a1, a2, a3);
    wr<uint32_t>(self, 0, 0x00651128u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
