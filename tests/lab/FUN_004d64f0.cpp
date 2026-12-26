// Differential test: FUN_004d64f0 (0x004D64F0, __thiscall, RET 4). Mocked (all __thiscall, one stack argument, RET 4): 0x004D5E80 (site 4D64FD, receiver = this), 0x0042BDC0 (4D650B, 4D6519),
// 0x0042BF00 (4D6527), 0x0042BE00 (4D6537), 0x0042BD80 (4D6545). EAX = (last result & ~0xFF) | 1, compared in full. Unaligned fields are read with random bytes.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d64f0.cpp"

LAB_TEST(0x004D64F0, 97, FUN_004d64f0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D64F0;
    lab::CallMocks cm;
    cm.mock(0x004D5E80, (void*)&lab::MockU32<0x004D5E80, void*>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BF00, (void*)&lab::MockU32<0x0042BF00, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.sites({0x004D64FD, 0x004D650B, 0x004D6519, 0x004D6527, 0x004D6537, 0x004D6545});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004d64f0(self, nullptr, stream); });
    }
}
