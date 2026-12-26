// ZAttachGeomToBone_Load -- 0x004B2AD0 -- ZAttachGeomToBone::Load(ZLoadGame&) (zattachgeomtobone.cpp): clear flag bit 6 of [this+8], read the geom reference from the save stream and resolve it
// (stored at this+0x83, an unaligned dword), then read the byte this+0x82, three dwords (this+0x76 / 0x7A / 0x7E) and two words (this+0x72 / 0x74).
//
//   uint32_t __thiscall ZAttachGeomToBone_Load(void* this, void* stream);      // RET 4; EAX = (last result & 0xFFFFFF00) | 1   (`mov al,1` after the last call)
//
//   [this+8] &= ~0x40;
//   0x0042BDE0(stream, &ref);                     // dword operator>>; the original reuses its OWN STACK-ARGUMENT SLOT ([esp+0xC]) as `ref`: a local here (nobody reads the slot afterwards)
//   [this+0x83] = 0x00424330([g_pSysInterface+0x98], ref);       // GeomRefToPtr, thiscall, RET 4, all of EAX
//   0x0042BE20(stream, this+0x82);  0x0042BDE0(stream, this+0x76);  0x0042BDE0(stream, this+0x7A);  0x0042BDE0(stream, this+0x7E);       // byte / dwords, RET 4, `mov eax,esi`
//   0x0042BDA0(stream, this+0x72);  last = 0x0042BDA0(stream, this+0x74);                                                                    // words
//   return (last & 0xFFFFFF00) | 1;
//
// The operator>> variants end in `mov eax,esi` (the stream) and write all of EAX whatever EAX they get, so no preload thunk. The global is read once.
// Verified in the function lab (tests/lab/ZAttachGeomToBone_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAttachGeomToBone_Load(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    uint32_t ref;
    h2::callThis<uint32_t>(0x0042BDE0, stream, reinterpret_cast<uint32_t>(&ref));
    h2::wr<uint32_t>(self, 0x83, h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref));
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0x82);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x76);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x7A);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x7E);
    h2::callThis<uint32_t>(0x0042BDA0, stream, base + 0x72);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDA0, stream, base + 0x74);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
