// ZTRACKLNKHM2 vtable slot 6 -- 0x0050A0C0 -- load the track-link actor from a load stream: ZActor base read, then its own fields, the pointer vector and a block of ints.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf006(ZTRACKLNKHM2* this, ZLoadGame* stream);   // RET 4; EAX = (result of the last 0x0042BDE0 call & 0xFFFFFF00) | 1
//
// callThis(0x00464120, this, stream);                                              // ZActor_vf006 (__thiscall, RET 4); result ignored
// stream >> (int*)(this + 0x75A, 0x75E, 0x762, 0x766, 0x76A, 0x7A5)                  // 0x0042BDE0(stream, ptr) (__thiscall, RET 4)
// stream.vf006(this + 0x7A3, 2);                                                   // [eax+0x18], 2 stack args (ptr, byte count); result ignored
// this->0x79F = stream.vf011();                                                    // [edx+0x2c], no stack args; the result is stored right after the call
// callThis(0x0050A1B0, this + 0x76E, stream);                                      // vector load (__thiscall, 1 stack arg, RET 4); result ignored
// stream >> (int*)(this + 0x6CA, 0x6CE, 0x6D2, 0x6D6, 0x6DE, 0x6E2, 0x6E6, 0x6EA)    // 0x0042BDE0
// return (lastResult & 0xFFFFFF00) | 1;                                            // `mov al,1`: bits 8..31 come from the last 0x0042BDE0 call
//
// 0x0042BDE0 always returns `mov eax,esi` (its ECX, the stream); the lab mock returns random full EAX values, which the version must pass into the upper 24 bits of EAX. The stored vf011
// result is memory-visible: the stream is a ZLoadGame (no subclass) whose slot 11 is ZLoadGame::GetSafePointer 0x0042BCC0; it starts with `mov eax,[esi]`, so nothing of the caller's EAX
// reaches its result and the plain vcall result is exact. (The stream classes are not in data/vtables_raw.json, which is why this was checked by hand.)
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_vf006(void* self, void* /*edx*/, void* stream) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00464120, self, stream);
    static const uint16_t kOffs1[] = {0x75A, 0x75E, 0x762, 0x766, 0x76A, 0x7A5};
    for (unsigned i = 0; i < sizeof kOffs1 / sizeof kOffs1[0]; ++i)
        h2::callThis<uint32_t>(0x0042BDE0, stream, base + kOffs1[i]);
    h2::vcall<uint32_t>(stream, 6, base + 0x7A3, 2u);
    wr<uint32_t>(self, 0x79F, h2::vcall<uint32_t>(stream, 11));
    h2::callThis<uint32_t>(0x0050A1B0, base + 0x76E, stream);
    static const uint16_t kOffs2[] = {0x6CA, 0x6CE, 0x6D2, 0x6D6, 0x6DE, 0x6E2, 0x6E6, 0x6EA};
    uint32_t last = 0;
    for (unsigned i = 0; i < sizeof kOffs2 / sizeof kOffs2[0]; ++i)
        last = h2::callThis<uint32_t>(0x0042BDE0, stream, base + kOffs2[i]);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
