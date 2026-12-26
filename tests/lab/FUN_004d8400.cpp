// Differential test: FUN_004d8400 (0x004D8400) against the original code. __thiscall, two stack arguments (RET 8; a1 ignored, a2 = the stream, passed as ECX of every call). The callee
// 0x005C1630 (four call sites 0x004D840A / 0x004D8414 / 0x004D841E / 0x004D8428: __thiscall, ECX = stream, no stack argument, plain RET, returns a random full EAX: the real one writes all of
// EAX on every path) is mocked; the four results are stored at [this+0x76/+0x7A/+0x7E/+0x82] (odd offsets, post-state) and the last one is the function's EAX (compared in full).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d8400.cpp"

LAB_TEST(0x004D8400, 56, FUN_004d8400) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004D8400;
    lab::CallMocks cm;
    cm.mock(0x005C1630, (void*)&lab::MockU32<0x005C1630>::fn);
    cm.sites({0x004D840A, 0x004D8414, 0x004D841E, 0x004D8428});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, stream); }, [&] { return h2::impl::FUN_004d8400(self, nullptr, a1, stream); });
    }
}
