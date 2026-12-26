// ZItem vtable slot 185 -- 0x00474650 -- destroy the chain of objects hanging at this+0x50; when name is non-zero, create a fresh one through vf158.
//
//   uint32_t __thiscall ZItem_vf185(ZItem* this, uint32_t name);                // RET 4
//
// while ((p = this->0x50) != 0) { 0x005BA620.thiscall(p);  0x005BDA30.cdecl(p); }     // both callees are expected to unlink p: this+0x50 is RE-READ every round
// if (name == 0) return 0;                                                            // EAX = 0 (xor eax,eax)
// this.vf158(0x00687384 /*"NewObject"*/, name, 0, 1);                                  // slot 0x278/4; its result is ignored
// return this->0x50;                                                                  // EAX = the dword at this+0x50, read AFTER the vf158 call
// Verified in the function lab (tests/lab/ZItem_vf185.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItem_vf185(void* self, void* /*edx*/, uint32_t name) {
    for (uint32_t p = rd<uint32_t>(self, 0x50); p != 0; p = rd<uint32_t>(self, 0x50)) {
        h2::callThis<void>(0x005BA620, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)));
        h2::callCdecl<void>(0x005BDA30, p);
    }
    if (name == 0) return 0u;
    h2::vcall<uint32_t>(self, 158, 0x00687384u, name, 0u, 1u);
    return rd<uint32_t>(self, 0x50);
}

} // namespace h2::impl
