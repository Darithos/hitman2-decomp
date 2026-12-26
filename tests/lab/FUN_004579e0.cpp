// Differential test: FUN_004579e0 (0x004579E0, __thiscall, one stack argument, RET 4) against the original code. The stream writer 0x0042BDC0 (__thiscall on the stream, one stack argument
// = the VALUE, RET 4) is mocked with MockU32 (logs the stream and every value: 3 + 12 calls in order). EAX = the last call's result, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004579e0.cpp"

LAB_TEST(0x004579E0, 86, FUN_004579e0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004579E0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004579EF, 0x004579FE, 0x00457A0D, 0x00457A25});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x90], stream[0x40];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        lab::fill(c.rng, stream, sizeof stream);
        void* const s = self[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s, stream); }, [&] { return h2::impl::FUN_004579e0(s, nullptr, stream); });
    }
}
