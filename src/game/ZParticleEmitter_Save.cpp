// ZParticleEmitter::Save -- 0x004B6F50 -- (zparticleemitter.cpp) save-game writer: clear flag 0x40 of this+8 and write the emitter fields to the stream.
//
//   uint32_t __thiscall ZParticleEmitter_Save(void* this, void* stream);   // RET 4; EAX = (result of the last write & 0xFFFFFF00) | 1
//
//   this[8] &= 0xFFFFFFBF;                                     // the flags are read first, the store happens after `mov edi,[esp+0xC]`
//   r1 = 0x0042BDC0(stream, this[0x72]);                        // WriteDword: __thiscall, one stack argument (RET 4); it returns its ECX (= the stream) in full
//   r2 = 0x0042BDC0(r1, this[0x76]);                            // CHAINED: `mov ecx,eax ; call 0x0042BDC0` = the second write goes to the object the first call RETURNED
//   0x0042BDC0(stream, this[0x7A]);  0x0042BDC0(stream, this[0x7E]);
//   0x0042BE00(stream, (uint8_t) this[0x13E]);                  // WriteByte (zero-extended)
//   last = 0x0042BDC0(stream, this[0x82]);
//   return (last & 0xFFFFFF00) | 1;                             // `mov al,1`
//
// Callee-EAX: the writers end in `mov eax,esi` (full EAX on every path, checked in their asm), plain calls are right. The chained call uses the first call's RESULT as its receiver: the lab
// mocks return random values and log ECX, so a reimplementation that re-used `stream` would fail. Unaligned fields. Verified in the function lab (tests/lab/ZParticleEmitter_Save.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZParticleEmitter_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    const uint32_t v72 = h2::rd<uint32_t>(self, 0x72);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    const uint32_t v76 = h2::rd<uint32_t>(self, 0x76);
    const uint32_t r1 = h2::callThis<uint32_t>(0x0042BDC0, stream, v72);
    h2::callThis<uint32_t>(0x0042BDC0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r1)), v76);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7A));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7E));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x13E)));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x82));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
