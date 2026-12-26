// ZSpin_Load -- 0x004ADAA0 -- ZSpin::Load(ZLoadGame&) (stdrouts.cpp): clear flag bit 6 of [this+8] and read the spin routine's state from the save stream through the stream's operator>> (a vec3 at this+0x76, three bytes this+0x82..0x84, two words this+0x72 / 0x74, a dword this+0x85, vec3s at this+0x89 / 0x95 / 0xA1)
//
//   uint32_t __thiscall ZSpin_Load(void* this, void* stream);      // RET 4; EAX = (last result & 0xFFFFFF00) | 1   (`mov al,1` after the last call)
//
//   [this+8] &= ~0x40;   then 10 calls on the stream in exactly this order, each argument a pointer this+off:
//   0x0042BEA0(P@+0x76), 0x0042BE20(P@+0x82), 0x0042BE20(P@+0x83), 0x0042BE20(P@+0x84), 0x0042BDA0(P@+0x72), 0x0042BDA0(P@+0x74), 0x0042BDE0(P@+0x85), 0x0042BEA0(P@+0x89), 0x0042BEA0(P@+0x95), 0x0042BEA0(P@+0xa1)
//
// Callees (RET 4 each, __thiscall on the stream, read from their asm; every one ends `mov eax,esi`: the stream, all of EAX whatever EAX they get, so no preload thunk): 0x0042BEA0, 0x0042BE20, 0x0042BDA0, 0x0042BDE0.
// The upper 24 bits of the last result reach EAX. Verified in the function lab (tests/lab/ZSpin_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSpin_Load(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    (void)base;
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0x76);
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0x82);
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0x83);
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0x84);
    h2::callThis<uint32_t>(0x0042BDA0, stream, base + 0x72);
    h2::callThis<uint32_t>(0x0042BDA0, stream, base + 0x74);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x85);
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0x89);
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0x95);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0xa1);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
