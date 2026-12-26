// ZGeomSpawn_Load -- 0x004B5090 -- ZGeomSpawn::Load(ZLoadGame&) (zgeomspawn.cpp): clear flag bit 6 of [this+8], call 0x004B4CC0(this, this->vf9()) (vf9 = 0x00422720 = this+0x34, in both vtables 0x0064EB18 / 0x0064EBA0), then read two dwords (this+0x9C / 0xA0) and six bytes (this+0xA5..0xAA) from the load stream through operator>>
//
//   uint32_t __thiscall ZGeomSpawn_Load(void* this, void* stream);      // RET 4; EAX = (last result & 0xFFFFFF00) | 1   (`mov al,1` after the last call)
//
//   [this+8] &= ~0x40;   then 9 calls on the stream in exactly this order, each argument a pointer this+off:
//   0x004B4CC0(R@+0x0), 0x0042BDE0(P@+0x9c), 0x0042BDE0(P@+0xa0), 0x0042BE20(P@+0xa5), 0x0042BE20(P@+0xa6), 0x0042BE20(P@+0xa7), 0x0042BE20(P@+0xa8), 0x0042BE20(P@+0xa9), 0x0042BE20(P@+0xaa)
//
// this->vf9() is slot 9 (+0x24) of the class (0x00422720 `lea eax,[ecx+0x34]` in both vtables 0x0064EB18 / 0x0064EBA0, no stack arg, all of EAX): its result is only the argument of 0x004B4CC0 (thiscall RET 4).
// Callees (RET 4 each, __thiscall on the stream, read from their asm; every one ends `mov eax,esi`: the stream, all of EAX whatever EAX they get, so no preload thunk): 0x004B4CC0, 0x0042BDE0, 0x0042BE20.
// The upper 24 bits of the last result reach EAX. Verified in the function lab (tests/lab/ZGeomSpawn_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGeomSpawn_Load(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    (void)base;
    h2::callThis<uint32_t>(0x004B4CC0, self, h2::vcall<uint32_t>(self, 9));
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x9c);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0xa0);
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0xa5);
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0xa6);
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0xa7);
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0xa8);
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0xa9);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BE20, stream, base + 0xaa);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
