// FUN_00428220 -- 0x00428220 -- vtable method (data ref 0x0063F5CC): if the slot index/pointer `a1` lies inside the table range [base, base + count) look it up with 0x00428260 and clear it.
//
//   uint32_t __thiscall FUN_00428220(void* this, uint32_t a1);     // RET 4 (no direct caller); EAX = the pointer returned by 0x00428260 (after the store), or 0
//
//   if (!this->0x24) return 0;                                      // `xor eax,eax`: all of EAX
//   t = 0x00472240(this->0x14) + this->0x28;                        // __thiscall, no stack argument: `mov eax,[ecx+4] ; ret` (full EAX); the field is re-read here, the sum is unsigned
//   if (t > a1) return 0;                                           // `cmp ecx,eax ; ja`: UNSIGNED
//   p = 0x00428260(this, a1);                                       // __thiscall, RET 4, returns a pointer (a non-null element address on this path: it is dereferenced right away)
//   *p = 0;  return p;
//
// 0x00428260 writes the full EAX on both its paths (a pointer, or 0 for a flagged argument which the original would dereference: a crash there, not driven in the lab), so a plain call returns
// the original's EAX. 0x00472240 likewise.
// Verified in the function lab (tests/lab/FUN_00428220.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00428220(void* self, void* /*edx*/, uint32_t a1) {
    if (h2::rd<uint32_t>(self, 0x24) == 0u) return 0u;
    const uint32_t base = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
    const uint32_t t = base + h2::rd<uint32_t>(self, 0x28);
    if (t > a1) return 0u;
    void* const p = h2::callThis<void*>(0x00428260, self, a1);
    h2::wr<uint32_t>(p, 0, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}

} // namespace h2::impl
