// Differential test: ZSNDOBJ_vf126 (0x00454FE0) against the original code: `mov ecx,[esp+4]; call 0x005B30B0; ret 8`.
//   0x005B30B0 (call site 0x00454FE4, thiscall, plain RET, ECX = a1) is a call mock returning a random EAX. `this` and the second argument are random and must not matter:
//   the mock logs its receiver (= a1), so a reimplementation that forwarded `this` or a2 shows up in the call log; the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSNDOBJ_vf126.cpp"

LAB_TEST(0x00454FE0, 12, ZSNDOBJ_vf126) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00454FE0;
    lab::CallMocks cm;
    cm.mock(0x005B30B0, (void*)&lab::MockU32<0x005B30B0>::fn);
    cm.sites({0x00454FE4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZSNDOBJ_vf126(self, nullptr, a1, a2); });
    }
}
