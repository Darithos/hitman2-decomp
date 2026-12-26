// ZGROUP::vf154 -- 0x00440250 -- set flag 0x8000 on this object and on every object reached through vf9 ("next").
//
//   void* __thiscall ZGROUP_vf154(ZGROUP* this);                                                      // RET; returns the last vf9 result = 0 (a null `this` does nothing)
//
// while (obj) { obj->0x30 |= 0x8000;  obj = obj.vf9(); }
// Verified in the function lab (tests/lab/ZGROUP_vf154.cpp). Not hooked into the game.
//
// EAX AUDIT: for a non-null `this` the original leaves EAX == 0 (the last vf9 result, the one that ended the loop): returned here. A null `this` returns without
// writing EAX (the CALLER's entry EAX stays: not reproducible; a null `this` cannot come through a vtable call, so this is accepted).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZGROUP_vf154(void* self, void* /*edx*/) {
    while (self != nullptr) {
        wr<uint32_t>(self, 0x30, rd<uint32_t>(self, 0x30) | 0x8000u);
        self = h2::vcall<void*>(self, 9);
    }
    return self;
}

} // namespace h2::impl
