// Differential test: FUN_005e7aa0 (0x005E7AA0, __thiscall, one argument, RET 4) against the original code. The allocator 0x005D4FD0 (__cdecl, one argument; plain RET, ignores ECX, writes EAX
// first thing) is mocked at its call site (0x005E7AAA): it logs the size (= n + 1) and returns a random full EAX, which becomes [this+4] and the base of the sum. Wrapping sizes
// (n = 0xFFFFFFFF) are driven. EAX = p + n + 1 is compared in full, and so are the two stores.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e7aa0.cpp"

namespace {
uint32_t __cdecl M5D4FD0(uint32_t len) {
    lab::rec(0x005D4FD0, nullptr, len);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E7AA0, 31, FUN_005e7aa0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E7AA0;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&M5D4FD0);
    cm.sites({0x005E7AAA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t n = c.rng.u32();
        if (c.rng.below(5) == 0) n = 0xFFFFFFFFu;
        if (c.rng.below(5) == 0) n = c.rng.below(64);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, n); }, [&] { return h2::impl::FUN_005e7aa0(self, nullptr, n); });
    }
}
