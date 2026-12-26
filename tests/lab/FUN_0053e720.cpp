// Differential test: FUN_0053e720 (0x0053E720, __thiscall, 1 stack arg, RET 4) against the original. Mocked (all __thiscall RET 4, MockU32: log the stream and the value,
// random EAX; the function's EAX is the last one with AL = 1): 0x0042C0B0, 0x0042BDC0, 0x0042BE00. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0053e720.cpp"

LAB_TEST(0x0053E720, 368, FUN_0053e720) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0053E720;
    lab::CallMocks cm;
    cm.mock(0x0042C0B0, (void*)&lab::MockU32<0x0042C0B0, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x0053E746, 0x0053E750, 0x0053E75B, 0x0053E766, 0x0053E771, 0x0053E77C, 0x0053E790, 0x0053E79E, 0x0053E7AC, 0x0053E7BA, 0x0053E7C8, 0x0053E7D6,
              0x0053E7E4, 0x0053E7F2, 0x0053E800, 0x0053E80E, 0x0053E81C, 0x0053E82A, 0x0053E838, 0x0053E846, 0x0053E854, 0x0053E862, 0x0053E872, 0x0053E882});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x130];
    alignas(16) uint8_t strm[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::FUN_0053e720(self, nullptr, strm); });
    }
}
