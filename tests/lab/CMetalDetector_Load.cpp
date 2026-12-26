// Differential test: CMetalDetector_Load (0x004FF540) against the original code. __thiscall, one stack argument (the stream, RET 4). The stream helper 0x0042BDE0 (__thiscall on the STREAM, one
// stack argument, RET 4) is mocked and logs ECX = the stream and the pointer it receives (this+0x72). Its result is random; EAX = (result & 0xFFFFFF00) | 1 is compared in full. The flags dword at
// this+8 (bit 6 cleared) is part of the compared post-state; bit 6 is driven both ways.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CMetalDetector_Load.cpp"

LAB_TEST(0x004FF540, 22, CMetalDetector_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004FF540;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.sites({0x004FF54C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        if (c.rng.below(3) == 0) lab::put32(self, 0x8, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CMetalDetector_Load(self, nullptr, stream); });
    }
}
