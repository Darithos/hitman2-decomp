// ZIKLNKOBJ vtable slot 252 -- 0x00471FA0 -- predicate: both fields set, flag 0x1000 set on the linked object, and the linked float not above 2000.
//
//   bool __thiscall ZIKLNKOBJ_vf252(ZIKLNKOBJ* this);                        // RET, bool in AL (the rest of EAX is not written)
//
// true iff  this->+0x13B != 0  &&  this->+0x143 != 0  &&  (dword at (this->+0x08)->+0x3C) & 0x1000  &&  !(float at (this->+0x6C)->+0x25B > 2000.0f)
// (the float at 0x00648100 is 2000.0; a NaN is not "greater", so it counts as passing). Verified in the function lab (tests/lab/ZIKLNKOBJ_vf252.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZIKLNKOBJ_vf252(void* self, void* /*edx*/) {
    if (rd<uint32_t>(self, 0x13B) == 0) return false;
    if (rd<uint32_t>(self, 0x143) == 0) return false;
    if (!(rd<uint32_t>(rdp(self, 0x08), 0x3C) & 0x1000u)) return false;
    return !(rd<float>(rdp(self, 0x6C), 0x25B) > 2000.0f);
}

} // namespace h2::impl
