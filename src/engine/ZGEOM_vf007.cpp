// ZGEOM vtable slot 7 -- 0x0043BC70 -- when this->8 has flag bits 0x40040000 set and a non-null field at 0x6C: call 0x005BBFA0 on it with (0x02000000, 0).
//
//   uint32_t __thiscall ZGEOM_vf007(ZGEOM* this);                                     // plain RET; EAX see below (3 different sources)
//
// o = this->8;
// if (!(o->0x3C & 0x40040000)) return <caller's EAX on entry>;          (EAX is never written on this path -> `entryEax`; the hook stub copies the caller's EAX into EDX)
// if (o->0x6C == 0) return 0;                                           (EAX = the loaded 0x6C field = 0)
// return o.0x005BBFA0(0x02000000, 0);                                   (__thiscall, 2 stack args, RET 8; its result stays in EAX)
//
// Verified in the function lab (tests/lab/ZGEOM_vf007.cpp), EAX compared on all three paths (entry EAX supplied through lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf007(void* self, uint32_t entryEax) {
    void* const o = rdp(self, 8);
    if ((rd<uint32_t>(o, 0x3C) & 0x40040000u) == 0) return entryEax;
    if (rd<uint32_t>(o, 0x6C) == 0) return 0u;
    return h2::callThis<uint32_t>(0x005BBFA0, o, 0x02000000u, 0u);
}

} // namespace h2::impl
