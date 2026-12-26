// Differential test: FUN_005df380 (0x005DF380, RET 4) against the original code. The allocator 0x005C9380 (__stdcall RET 4, ECX not read; direct call site 0x005DF399; the argument is the
// constant 8) is mocked and returns a pointer to one of two test blocks (the original writes a zero byte at it); the three zeroing stores happen before the call, the three pointer stores after
// (post-state compared). The unused stack argument is random; EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005df380.cpp"

namespace {
uint32_t __stdcall AllocMock(uint32_t n) {
    lab::rec(0x005C9380, nullptr, n);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
}

LAB_TEST(0x005DF380, 50, FUN_005df380) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005DF380;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&AllocMock);
    cm.sites({0x005DF399});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x20];
    alignas(16) uint8_t buf[2][0x10];
    lab::Scene sc;
    for (auto& o : obj) sc.add(o, sizeof o);
    for (auto& b : buf) sc.add(b, sizeof b);
    lab::g_retPtrs = {buf[0], buf[1]};
    for (int i = 0; i < 3000; ++i) {
        for (auto& o : obj) lab::fill(c.rng, o, sizeof o);
        for (auto& b : buf) lab::fill(c.rng, b, sizeof b);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unused); },
                  [&] { return h2::impl::FUN_005df380(self, nullptr, unused); });
    }
    lab::g_retPtrs.clear();
}
