// ZSTDOBJ vtable slot 82 -- 0x00455290 -- when bit 30 of the dword at (this->0x08)+0x3C is set, call 0x005BBFA0 on the this->0x08 object with (0x2000000, 0).
//
//   uint32_t __thiscall ZSTDOBJ_vf082(ZSTDOBJ* this);        // plain RET; callers may read EAX (see below)
//
// inner = this->0x08;
// if (inner->0x3C & 0x40000000) return 0x005BBFA0(inner, 0x02000000, 0);        (__thiscall, RET 8; the original pushes 0 then 0x2000000, so the C order is (0x2000000, 0))
// return <caller's EAX on entry>;
// EAX at return (eax_task.md audit):
//   bit set   : the result of the 0x005BBFA0 call (the original passes it straight through);
//   bit clear : EAX is never written (the `jz` goes straight to the RET), so it is the CALLER's EAX on entry -> `entryEax` (the hook stub copies the caller's EAX
//               into EDX for the functions whose second parameter is named `entryEax`).
// Verified in the function lab (tests/lab/ZSTDOBJ_vf082.cpp), EAX compared on both paths (entry EAX supplied through lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSTDOBJ_vf082(void* self, uint32_t entryEax) {
    void* const inner = rdp(self, 0x08);
    if ((rd<uint32_t>(inner, 0x3C) & 0x40000000u) == 0) return entryEax;
    return h2::callThis<uint32_t>(0x005BBFA0, inner, 0x02000000u, 0u);
}

} // namespace h2::impl
