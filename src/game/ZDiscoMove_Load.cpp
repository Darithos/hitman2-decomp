// ZDiscoMove_Load -- 0x004AE470 -- ZDiscoMove::Load(ZLoadGame&) (stdrouts.cpp): clear flag bit 6 of [this+8] and read the disco-move state from the save stream (vec3s at this+0x72 / 0x7E / 0x8A / 0x96 / 0xA2 / 0xAE / 0xBA, a byte this+0xC6, a dword this+0xC7, vec3s at this+0xCB / 0xD7)
//
//   uint32_t __thiscall ZDiscoMove_Load(void* this, void* stream);      // RET 4; EAX = (last result & 0xFFFFFF00) | 1   (`mov al,1` after the last call)
//
//   [this+8] &= ~0x40;   then 11 calls on the stream in exactly this order, each argument a pointer this+off:
//   0x0042BEA0(P@+0x72), 0x0042BEA0(P@+0x7e), 0x0042BEA0(P@+0x8a), 0x0042BEA0(P@+0x96), 0x0042BEA0(P@+0xa2), 0x0042BEA0(P@+0xae), 0x0042BEA0(P@+0xba), 0x0042BE20(P@+0xc6), 0x0042BDE0(P@+0xc7), 0x0042BEA0(P@+0xcb), 0x0042BEA0(P@+0xd7)
//
// Callees (RET 4 each, __thiscall on the stream, read from their asm; every one ends `mov eax,esi`: the stream, all of EAX whatever EAX they get, so no preload thunk): 0x0042BEA0, 0x0042BE20, 0x0042BDE0.
// The upper 24 bits of the last result reach EAX. Verified in the function lab (tests/lab/ZDiscoMove_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZDiscoMove_Load(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    (void)base;
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0x72);
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0x7e);
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0x8a);
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0x96);
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0xa2);
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0xae);
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0xba);
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0xc6);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0xc7);
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0xcb);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0xd7);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
