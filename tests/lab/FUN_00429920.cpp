// Differential test: FUN_00429920 (0x00429920) against the original code (__thiscall, 2 stack arguments, RET 8). The direct callee 0x00429AA0
// (__thiscall, RET 8, reads ECX first) is mocked at its site 0x0042992E with a __fastcall mock that logs ECX and both arguments and returns a random
// full EAX. `out` points into a separate block or into the object itself (over +0x39, or overlapping it), so the re-read of [this+0x39] after the
// store is visible in EAX. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00429920.cpp"

LAB_TEST(0x00429920, 44, FUN_00429920) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00429920;
    lab::CallMocks cm;
    cm.mock(0x00429AA0, (void*)&lab::MockU32<0x00429AA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0042992E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t outb[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outb, sizeof outb);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outb, sizeof outb);
        void* out;
        switch (c.rng.below(5)) {
            case 0: out = self + 0x39; break;
            case 1: out = self + 0x37; break;
            case 2: out = self + 0x3B; break;
            default: out = outb + c.rng.below(8); break;
        }
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out, key); }, [&] { return h2::impl::FUN_00429920(self, nullptr, out, key); });
    }
}
