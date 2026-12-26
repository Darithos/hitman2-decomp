// ZDiscoMove_Save -- 0x004AE3C0 -- ZDiscoMove::Save(ZSaveGame&) (stdrouts.cpp): the mirror of ZDiscoMove_Load: clear flag bit 6 of [this+8] and write the same fields (vec3s by pointer through 0x0042BE80, the byte this+0xC6 and the dword this+0xC7 as VALUES)
//
//   uint32_t __thiscall ZDiscoMove_Save(void* this, void* stream);      // RET 4; EAX = (last result & 0xFFFFFF00) | 1   (`mov al,1` after the last call)
//
//   [this+8] &= ~0x40;   then 11 calls on the stream in exactly this order, each argument a VALUE loaded right before its call (zero-extended words / bytes; pointers for the 12-byte vectors):
//   0x0042BE80(P@+0x72), 0x0042BE80(P@+0x7e), 0x0042BE80(P@+0x8a), 0x0042BE80(P@+0x96), 0x0042BE80(P@+0xa2), 0x0042BE80(P@+0xae), 0x0042BE80(P@+0xba), 0x0042BE00(B@+0xc6), 0x0042BDC0(D@+0xc7), 0x0042BE80(P@+0xcb), 0x0042BE80(P@+0xd7)
//
// Callees (RET 4 each, __thiscall on the stream, read from their asm; every one ends `mov eax,esi`: the stream, all of EAX whatever EAX they get, so no preload thunk): 0x0042BE80, 0x0042BE00, 0x0042BDC0.
// The upper 24 bits of the last result reach EAX. Verified in the function lab (tests/lab/ZDiscoMove_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZDiscoMove_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    (void)base;
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0x72);
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0x7e);
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0x8a);
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0x96);
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0xa2);
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0xae);
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0xba);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0xc6)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0xc7));
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0xcb);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BE80, stream, base + 0xd7);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
