// Differential test: FUN_004d7490 (0x004D7490, __thiscall, RET 4). Stream writers mocked (__thiscall on the stream, one stack argument, RET 4): 0x0042BE00 (sites 4D74A4, 4D74C7, 4D74D7),
// 0x0042BDC0 (4D74AF, 4D74BA), 0x0042BD80 (4D74E5). EAX = (last result & ~0xFF) | 1, compared in full. Unaligned fields (+0x73, +0x77) are read with random bytes.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d7490.cpp"

LAB_TEST(0x004D7490, 97, FUN_004d7490) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D7490;
    lab::CallMocks cm;
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.sites({0x004D74A4, 0x004D74AF, 0x004D74BA, 0x004D74C7, 0x004D74D7, 0x004D74E5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004d7490(self, nullptr, stream); });
    }
}
