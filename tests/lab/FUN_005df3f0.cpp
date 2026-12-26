// Differential test: FUN_005df3f0 (0x005DF3F0, RET 8) against the original code. The allocator 0x005C9380 (__stdcall RET 4, ECX not read; direct call site 0x005DF40C) is mocked and returns a
// random value (never dereferenced). The SECOND stack argument n (`mov edi,[esp+0x10]` after two pushes) is driven through 0 (no allocation), 1, 0xFFFFFFFD, 0xFFFFFFFE (still allocates; p + n wraps), 0xFFFFFFFF (the unsigned JA exit:
// nothing but the three zero stores) and random values; the first stack argument is unused (random). Post-state: the three fields; EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005df3f0.cpp"

namespace {
uint32_t __stdcall AllocMock(uint32_t n) {
    lab::rec(0x005C9380, nullptr, n);
    return lab::ret32();
}
}

LAB_TEST(0x005DF3F0, 50, FUN_005df3f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005DF3F0;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&AllocMock);
    cm.sites({0x005DF40C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    for (auto& o : obj) sc.add(o, sizeof o);
    static const uint32_t special[] = {0, 1, 0xFFFFFFFDu, 0xFFFFFFFEu, 0xFFFFFFFFu, 0x80000000u, 8};
    for (int i = 0; i < 3000; ++i) {
        for (auto& o : obj) lab::fill(c.rng, o, sizeof o);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t n = (i & 1) ? special[(i >> 1) % 7] : c.rng.u32();
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unused, n); },
                  [&] { return h2::impl::FUN_005df3f0(self, nullptr, unused, n); });
    }
}
