// ZTRACKLNKHM2 vtable slot 5 -- 0x00509F50 -- serialize the track-link actor to a save stream: ZActor base write, then its own fields, a counted pointer list and a block of ints.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf005(ZTRACKLNKHM2* this, ZSaveGame* stream);   // RET 4; EAX = (result of the last 0x0042BDC0 call & 0xFFFFFF00) | 1
//
// callThis(0x00463D10, this, stream);                                              // ZActor_vf005 (__thiscall, RET 4); result ignored
// stream << this->0x75A, 0x75E, 0x762, 0x766, 0x76A, 0x7A5                          // 0x0042BDC0(stream, value) (__thiscall, RET 4), each field read just before its call
// stream.vf004(this + 0x7A3, 2);                                                   // [eax+0x10], 2 stack args (ptr, byte count)
// stream.vf009(this->0x79F);                                                       // [edx+0x24], 1 stack arg
// stream << (int)((this->0x772 - this->0x76E) >> 2)                                // element count of the pointer vector (arithmetic shift)
// for (p = this->0x76E; p != this->0x772 /* re-read every iteration */; p += 4) {   // the original is a do-while behind an initial `p != end` test
//     rec = *p;  a = rec[0];  b = rec[1];  c = rec[2];                              // all three loaded BEFORE the first call
//     s1 = 0x0042BDC0(stream, a);  s2 = 0x0042BDC0(s1, b);  s3 = 0x0042BDC0(s2, c);   // each call's result (the stream, `mov eax,esi`) is the NEXT call's `this`
// }
// stream << this->0x6CA, 0x6CE, 0x6D2, 0x6D6, 0x6DE, 0x6E2, 0x6E6, 0x6EA            // 0x0042BDC0, each field read just before its call
// return (lastResult & 0xFFFFFF00) | 1;                                            // `mov al,1`: bits 8..31 come from the last 0x0042BDC0 call
//
// 0x0042BDC0 always returns `mov eax,esi` (full EAX = its ECX), so the chained receivers are the stream; the lab mock returns random full values, which the version must pass on as `this` of the next
// call and into the upper 24 bits of EAX. No callee leaks the caller's EAX (0x00463D10's result is overwritten). The vector element pointers are only read, never written.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_vf005(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x00463D10, self, stream);
    static const uint16_t kOffs1[] = {0x75A, 0x75E, 0x762, 0x766, 0x76A, 0x7A5};
    for (unsigned i = 0; i < sizeof kOffs1 / sizeof kOffs1[0]; ++i)
        h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, kOffs1[i]));
    h2::vcall<uint32_t>(stream, 4, static_cast<uint8_t*>(self) + 0x7A3, 2u);
    h2::vcall<uint32_t>(stream, 9, rd<uint32_t>(self, 0x79F));
    h2::callThis<uint32_t>(0x0042BDC0, stream, static_cast<uint32_t>(static_cast<int32_t>(rd<uint32_t>(self, 0x772) - rd<uint32_t>(self, 0x76E)) >> 2));
    uint32_t it = rd<uint32_t>(self, 0x76E);
    if (it != rd<uint32_t>(self, 0x772)) {
        do {
            const void* rec = reinterpret_cast<const void*>(static_cast<uintptr_t>(rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(it)), 0)));
            const uint32_t a = rd<uint32_t>(rec, 0);
            const uint32_t b = rd<uint32_t>(rec, 4);
            const uint32_t c = rd<uint32_t>(rec, 8);
            const uint32_t s1 = h2::callThis<uint32_t>(0x0042BDC0, stream, a);
            const uint32_t s2 = h2::callThis<uint32_t>(0x0042BDC0, reinterpret_cast<const void*>(static_cast<uintptr_t>(s1)), b);
            h2::callThis<uint32_t>(0x0042BDC0, reinterpret_cast<const void*>(static_cast<uintptr_t>(s2)), c);
            it += 4;
        } while (it != rd<uint32_t>(self, 0x772));
    }
    static const uint16_t kOffs2[] = {0x6CA, 0x6CE, 0x6D2, 0x6D6, 0x6DE, 0x6E2, 0x6E6, 0x6EA};
    uint32_t last = 0;
    for (unsigned i = 0; i < sizeof kOffs2 / sizeof kOffs2[0]; ++i)
        last = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, kOffs2[i]));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
