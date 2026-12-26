// Differential test: ZParticleTemplate_vf006 (0x00446330) against the original code. Lab v2: the three direct calls are mocked (tests/lab/callmock.h):
//   0x0043BC30  __thiscall(this, stream), RET 4, result ignored
//   0x0042BDE0  __thiscall on the stream (stream, int* dest), RET 4: writes a scripted dword through dest (= this+0xE8, so a wrong pointer shows in the post-state), result ignored
//   0x00446360  __thiscall(this), no stack args, plain RET: random full EAX; the original keeps its bits 8..31 (`mov al,1` writes only AL)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleTemplate_vf006.cpp"

namespace {
uint32_t __fastcall Mock42BDE0(void* stream, void*, uint32_t* dest) {
    lab::rec(0x0042BDE0, stream, dest);
    *dest = lab::ret32();
    return lab::ret32();
}
}

LAB_TEST(0x00446330, 42, ZParticleTemplate_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);          // RET 4; EAX = (result of 0x00446360 & 0xFFFFFF00) | 1
    const Fn original = (Fn)0x00446330;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&lab::MockU32<0x0043BC30, void*>::fn);
    cm.mock(0x0042BDE0, (void*)&Mock42BDE0);
    cm.mock(0x00446360, (void*)&lab::MockU32<0x00446360>::fn);
    cm.sites({0x00446339, 0x00446347, 0x0044634E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZParticleTemplate_vf006(self, nullptr, stream); });
    }
}
