// ZGeomSpawn_Save -- 0x004B4FF0 -- ZGeomSpawn::Save(ZSaveGame&) (zgeomspawn.cpp): clear flag bit 6 of [this+8] and write the spawner's state to the save stream, each as a VALUE through operator<<: two dwords (this+0x9C / 0xA0) and six bytes (this+0xA5..0xAA)
//
//   uint32_t __thiscall ZGeomSpawn_Save(void* this, void* stream);      // RET 4; EAX = (last result & 0xFFFFFF00) | 1   (`mov al,1` after the last call)
//
//   [this+8] &= ~0x40;   then 8 calls on the stream in exactly this order, each argument a VALUE loaded right before its call (zero-extended words / bytes; pointers for the 12-byte vectors):
//   0x0042BDC0(D@+0x9c), 0x0042BDC0(D@+0xa0), 0x0042BE00(B@+0xa5), 0x0042BE00(B@+0xa6), 0x0042BE00(B@+0xa7), 0x0042BE00(B@+0xa8), 0x0042BE00(B@+0xa9), 0x0042BE00(B@+0xaa)
//
// Callees (RET 4 each, __thiscall on the stream, read from their asm; every one ends `mov eax,esi`: the stream, all of EAX whatever EAX they get, so no preload thunk): 0x0042BDC0, 0x0042BE00.
// The upper 24 bits of the last result reach EAX. Verified in the function lab (tests/lab/ZGeomSpawn_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGeomSpawn_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    (void)base;
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x9c));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0xa0));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0xa5)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0xa6)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0xa7)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0xa8)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0xa9)));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0xaa)));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
