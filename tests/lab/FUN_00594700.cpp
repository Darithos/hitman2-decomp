// Differential test: FUN_00594700 (0x00594700, __thiscall, no stack argument, plain RET) against the original code. The divisions are real `idiv`s: [this+0x88] and [this+0x8C] are never 0
// (the CPU would trap in both versions) and the INT_MIN / -1 overflow is avoided; they take the values -3..-1 (the loop is skipped, signed `jle`) and 1..4 (loops of 1 to 4 wheels), the
// cursors [this+0x40] / [this+0x44] get random values, boundary ones (0, -1, n-1, INT_MAX) included. The wheel call 0x00598080 (__thiscall, three stack arguments, RET 12; sites 0x0059473C,
// 0x00594770) is mocked; it logs ECX and the three arguments ([this+0x68], 1, [this+0x64]). EAX = the last read of [this+0x8C], compared in full; post-state: the whole object.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00594700.cpp"

LAB_TEST(0x00594700, 138, FUN_00594700) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00594700;
    lab::CallMocks cm;
    cm.mock(0x00598080, (void*)&lab::MockU32<0x00598080, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0059473C, 0x00594770});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    auto count = [&]() -> uint32_t {
        const int32_t k = (int32_t)c.rng.below(7) - 3;                // -3..3
        return (uint32_t)(k >= 0 ? k + 1 : k);                          // -3,-2,-1,1,2,3,4
    };
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t n1 = count(), n2 = count();
        lab::put32(self, 0x88, n1);
        lab::put32(self, 0x8C, n2);
        uint32_t cur0, cur1;
        switch (c.rng.below(5)) {
            case 0: cur0 = 0; cur1 = 0; break;
            case 1: cur0 = 0xFFFFFFFFu; cur1 = 0xFFFFFFFFu; break;
            case 2: cur0 = n1 - 1; cur1 = n2 - 1; break;
            case 3: cur0 = 0x7FFFFFFFu; cur1 = 0x7FFFFFFEu; break;
            default: cur0 = c.rng.u32(); cur1 = c.rng.u32(); break;
        }
        if (cur0 + 1u == 0x80000000u && n1 == 0xFFFFFFFFu) cur0 = 5;     // INT_MIN % -1 traps
        if (cur1 + 1u == 0x80000000u && n2 == 0xFFFFFFFFu) cur1 = 5;
        lab::put32(self, 0x40, cur0);
        lab::put32(self, 0x44, cur1);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00594700(self, nullptr); });
    }
}
