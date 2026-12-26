// Differential test: FUN_005de5e0 (0x005DE5E0, reserve n bytes for a buffer object, __thiscall, one stack argument, RET 4) against the original code. The allocator 0x005D4FD0 (call site
// 0x005DE5E9) is a __cdecl mock (one argument, ECX not read) that logs n and returns a scripted FULL EAX. The object block must receive begin/end/limit/capacity and the cleared flag byte;
// EAX = base + n - 1 is compared in full. n covers 0, 1 and huge values (32-bit wrap).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005de5e0.cpp"

namespace {
uint32_t __cdecl M5D4FD0(uint32_t n) {
    lab::rec(0x005D4FD0, nullptr, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005DE5E0, 42, FUN_005de5e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005DE5E0;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&M5D4FD0);
    cm.sites({0x005DE5E9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t n;
        switch (c.rng.below(5)) {
            case 0: n = 0; break;
            case 1: n = 1; break;
            case 2: n = c.rng.below(100); break;
            case 3: n = 0xFFFFFFFFu; break;
            default: n = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, n); }, [&] { return h2::impl::FUN_005de5e0(self, nullptr, n); });
    }
}
