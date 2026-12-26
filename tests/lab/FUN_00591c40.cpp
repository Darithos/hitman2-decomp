// Differential test: FUN_00591c40 (0x00591C40, thiscall, RET 8): [this+8] = count, [this+0x10] = a2, [this] = 0x004DFA10(count*8) (mocked __cdecl, one argument, ECX not read; the logged argument
// proves the multiply, including the 32-bit wrap for big counts), then 0x00591DC0(this) (mocked __thiscall, no stack argument). EAX = this (full, two `this` blocks).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00591c40.cpp"

namespace {
uint32_t __cdecl M4DFA10(uint32_t n) {                      // allocator: plain RET, the caller does `add esp,4`
    lab::rec(0x004DFA10, nullptr, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00591C40, 48, FUN_00591c40) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00591C40;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x00591DC0, (void*)&lab::MockU32<0x00591DC0>::fn);
    cm.sites({0x00591C59, 0x00591C65});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t n = c.rng.u32();
        switch (i & 7) {
            case 0: n = 0; break;
            case 1: n = 1; break;
            case 2: n = 0x20000000u; break;                  // n*8 wraps to 0
            case 3: n = 0xFFFFFFFFu; break;
            case 4: n = c.rng.below(100); break;
            default: break;
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, n, a2); }, [&] { return h2::impl::FUN_00591c40(self, nullptr, n, a2); });
    }
}
