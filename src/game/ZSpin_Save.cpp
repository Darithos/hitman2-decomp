// ZSpin_Save -- 0x004AD9F0 -- ZSpin::Save(ZSaveGame&) (stdrouts.cpp): the mirror of ZSpin_Load: clear flag bit 6 of [this+8] and write the same fields through the stream's operator<< (vec3s by pointer through 0x0042BE80 (12 bytes), bytes / words / the dword as zero-extended VALUES)
//
//   uint32_t __thiscall ZSpin_Save(void* this, void* stream);      // RET 4; EAX = (last result & 0xFFFFFF00) | 1   (`mov al,1` after the last call)
//
//   [this+8] &= ~0x40;   then 10 calls on the stream in exactly this order, each argument a VALUE loaded right before its call (zero-extended words / bytes; pointers for the 12-byte vectors):
//   0x0042BE80(P@+0x76), 0x0042BE00(B@+0x82), 0x0042BE00(B@+0x83), 0x0042BE00(B@+0x84), 0x0042BD80(W@+0x72), 0x0042BD80(W@+0x74), 0x0042BDC0(D@+0x85), 0x0042BE80(P@+0x89), 0x0042BE80(P@+0x95), 0x0042BE80(P@+0xa1)
//
// Callees (RET 4 each, __thiscall on the stream, read from their asm; every one ends `mov eax,esi`: the stream, all of EAX whatever EAX they get, so no preload thunk): 0x0042BE80, 0x0042BE00, 0x0042BD80, 0x0042BDC0.
// The upper 24 bits of the last result reach EAX. Verified in the function lab (tests/lab/ZSpin_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSpin_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    (void)base;
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0x76);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x82)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x83)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x84)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x72)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x74)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x85));
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0x89);
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0x95);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BE80, stream, base + 0xa1);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
