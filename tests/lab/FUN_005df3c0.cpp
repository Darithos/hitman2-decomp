// Differential test: FUN_005df3c0 (0x005DF3C0, RET 4) against the original code. The allocator 0x005D4FD0 (__cdecl, one argument popped by the caller; direct call site 0x005DF3D5) is mocked
// and returns a random value (never dereferenced); the argument n is driven through 0, 1, 0x3FFFFFFF, 0x40000000 (n*4 wraps), 0x80000000, 0xFFFFFFFF and random values. Post-state: the
// three fields written; EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005df3c0.cpp"

namespace {
uint32_t __cdecl AllocMock(uint32_t n) {
    lab::rec(0x005D4FD0, nullptr, n);
    return lab::ret32();
}
}

LAB_TEST(0x005DF3C0, 37, FUN_005df3c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005DF3C0;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&AllocMock);
    cm.sites({0x005DF3D5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    for (auto& o : obj) sc.add(o, sizeof o);
    static const uint32_t special[] = {0, 1, 0x3FFFFFFFu, 0x40000000u, 0x80000000u, 0xFFFFFFFFu, 10};
    for (int i = 0; i < 3000; ++i) {
        for (auto& o : obj) lab::fill(c.rng, o, sizeof o);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t n = (i & 1) ? special[(i >> 1) % 7] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, n); }, [&] { return h2::impl::FUN_005df3c0(self, nullptr, n); });
    }
}
