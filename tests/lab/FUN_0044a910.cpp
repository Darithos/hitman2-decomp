// Differential test: FUN_0044a910 (0x0044A910) against the original code (__stdcall, three stack arguments, RET 12, ECX unused): v = (a1[0xC] << 3) | a3; a1[0xC] = v;
// r = 0x0044A850(v) (stdcall, one argument; mocked at the call site 0x0044A925, logs its argument, returns a random full EAX); a2[0x18] = r; a2[0x1C] = r >> 16; EAX = r >> 16.
// a1 and a2 are blocks of one arena and are made to alias in some cases (a2+0x18 == a1+0xC, a2+0x1C == a1+0xC, a2 == a1), so the order of the stores shows. ECX / EDX are garbage.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0044a910.cpp"

namespace {
uint32_t __stdcall M44A850(uint32_t a) {
    lab::rec(0x0044A850, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044A910, 43, FUN_0044a910) {
    typedef uint32_t(__stdcall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x0044A910;
    lab::CallMocks cm;
    cm.mock(0x0044A850, (void*)&M44A850);
    cm.sites({0x0044A925});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t arena[0x100];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint8_t* const a1 = arena + 0x40 + 4 * c.rng.below(8);
        uint8_t* a2;
        switch (c.rng.below(5)) {
            case 0: a2 = a1 - 0x0C; break;                           // a2+0x18 == a1+0xC
            case 1: a2 = a1 - 0x10; break;                           // a2+0x1C == a1+0xC
            case 2: a2 = a1; break;
            default: a2 = arena + 0x80 + 4 * c.rng.below(8); break;
        }
        const uint32_t a3 = c.rng.below(3) == 0 ? c.rng.below(8) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a1, a2, a3); }, [&] { return h2::impl::FUN_0044a910(nullptr, nullptr, a1, a2, a3); });
    }
}
