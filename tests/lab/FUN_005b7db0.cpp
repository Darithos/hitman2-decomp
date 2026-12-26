// Differential test: FUN_005b7db0 (0x005B7DB0, __thiscall(ch, count), RET 8) against the original code. The helper 0x005AADC8 (__cdecl, one argument = the SIGN-EXTENDED character, RET 0) is mocked at
// its site 0x005B7DD1: it logs the argument and returns 0 about half of the time, else a random full EAX. The count word (upper half of the stack dword random: masked to 16 bits) is 0 (-> 1 pass),
// 1 .. 5. The text buffer lives at this+0x1007 with the length at this+0x10CF (small, so the writes stay inside the test block). EAX = the new length of the last accepted pass or 0, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b7db0.cpp"

namespace {
uint32_t __cdecl MClass(int32_t a) {
    lab::rec(0x005AADC8, nullptr, (uint32_t)a);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0u : (r | 2u);
}
}

LAB_TEST(0x005B7DB0, 89, FUN_005b7db0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B7DB0;
    lab::CallMocks cm;
    cm.mock(0x005AADC8, (void*)&MClass);
    cm.sites({0x005B7DD1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, 0x1100);
        lab::put32(self, 0x10CF, c.rng.below(0x30));
        const uint32_t ch = (c.rng.below(3) == 0) ? (c.rng.u32() & 0xFFFFFF80u) | 0x80u | c.rng.below(0x80) : c.rng.u32();
        const uint32_t cnt = (c.rng.u32() & 0xFFFF0000u) | ((i % 8 == 0) ? 0u : c.rng.below(6));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ch, cnt); }, [&] { return h2::impl::FUN_005b7db0(self, nullptr, ch, cnt); });
    }
}
