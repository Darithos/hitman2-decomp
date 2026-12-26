// Differential test: FUN_00425130 (0x00425130) against the original code: __thiscall, three stack arguments (RET 0xC). Two direct calls of the allocator 0x004DFA10 (__cdecl, one argument = count*4; the
// callee takes no ECX and its caller does `add esp,8` after both calls), mocked at 0x00425157 and 0x00425167: the mock logs the size and returns a scripted value, which the function stores. EAX = this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00425130.cpp"

namespace {
uint32_t __cdecl MAlloc4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00425130, 87, FUN_00425130) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00425130;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc4DFA10);
    cm.sites({0x00425157, 0x00425167});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_00425130(self, nullptr, a1, a2, a3); });
    }
}
