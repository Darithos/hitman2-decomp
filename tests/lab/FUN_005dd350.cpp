// Differential test: FUN_005dd350 (0x005DD350) against the original code: TRUE REGISTER CONVENTION (ECX = a, EDX = b, stack p1, p2, RET 8): l1 = b - a, l2 = p2 - p1, n = min(l1, l2) (signed), the
// __cdecl compare 0x006191A0(a, p1, n) is mocked at 0x005DD37A (three arguments, RET 0): it returns 0 half of the time, else a random non-zero value; with 0 the lengths decide (-1 / 0 / 1 in all
// of EAX: `or eax,-1` / `xor eax,eax ; setg al`). The pointers are random 32-bit values (never dereferenced); lengths are small, equal, negative or random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005dd350.cpp"

namespace {
uint32_t __cdecl M6191A0(uint32_t a, uint32_t b, uint32_t n) {
    lab::rec(0x006191A0, nullptr, a, b, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
}

LAB_TEST(0x005DD350, 80, FUN_005dd350) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005DD350;
    lab::CallMocks cm;
    cm.mock(0x006191A0, (void*)&M6191A0);
    cm.sites({0x005DD37A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    alignas(16) uint8_t dummy[16];
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 6000; ++i) {
        const uint32_t a = c.rng.u32(), p1 = c.rng.u32();
        uint32_t l1, l2;
        switch (c.rng.below(6)) {
            case 0: l1 = l2 = c.rng.below(4); break;                                  // equal
            case 1: l1 = c.rng.below(4); l2 = l1 + 1 + c.rng.below(3); break;          // l1 < l2
            case 2: l2 = c.rng.below(4); l1 = l2 + 1 + c.rng.below(3); break;          // l1 > l2
            case 3: l1 = (uint32_t)(-(int32_t)c.rng.below(5)); l2 = c.rng.below(4); break;   // negative lengths
            case 4: l1 = c.rng.below(4); l2 = (uint32_t)(-(int32_t)c.rng.below(5)); break;
            default: l1 = c.rng.u32(); l2 = c.rng.u32(); break;
        }
        const uint32_t b = a + l1, p2 = p1 + l2;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b, p1, p2); }, [&] { return h2::impl::FUN_005dd350(a, b, p1, p2); });
    }
}
