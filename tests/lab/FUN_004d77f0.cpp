// Differential test: FUN_004d77f0 (0x004D77F0, __thiscall, RET 4). Stream writers mocked (__thiscall on the stream, one stack argument, RET 4): 0x0042BE00 (sites 4D7804, 4D782A, 4D783A),
// 0x0042BDC0 (4D780F, 4D781A, 4D7856), 0x0042BD80 (4D784B). EAX = (last result & ~0xFF) | 1, compared in full. Unaligned fields are read with random bytes.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d77f0.cpp"

LAB_TEST(0x004D77F0, 114, FUN_004d77f0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D77F0;
    lab::CallMocks cm;
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.sites({0x004D7804, 0x004D780F, 0x004D781A, 0x004D782A, 0x004D783A, 0x004D784B, 0x004D7856});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004d77f0(self, nullptr, stream); });
    }
}
