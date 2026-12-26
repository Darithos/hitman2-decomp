// Differential test: ZParticleTemplate_vf005 (0x00446300) against the original code. Lab v2: both direct calls are mocked (tests/lab/callmock.h):
//   0x0043BBF0  __thiscall(this, stream), RET 4, result ignored; the mock also rewrites this+0xE8 (the original reads the field AFTER this call)
//   0x0042BDC0  __thiscall on the stream (stream, int value), RET 4: returns a random full EAX; the original keeps its bits 8..31 (`mov al,1` writes only AL)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleTemplate_vf005.cpp"

namespace {
uint32_t __fastcall Mock43BBF0(void* self, void*, void* stream) {
    lab::rec(0x0043BBF0, self, stream);
    lab::put32(self, 0xE8, lab::ret32());                     // changes the field that is read afterwards
    return lab::ret32();
}
}

LAB_TEST(0x00446300, 35, ZParticleTemplate_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);          // RET 4; EAX = (result of 0x0042BDC0 & 0xFFFFFF00) | 1
    const Fn original = (Fn)0x00446300;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&Mock43BBF0);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x00446309, 0x00446317});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZParticleTemplate_vf005(self, nullptr, stream); });
    }
}
