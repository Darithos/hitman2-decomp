// Differential test: ZHapticsBase_GetEffectID (0x00410DA0, RET 4, the name pointer is the only argument) against the original. The six calls of the wildcard matcher 0x005B2020 (sites
// 0x00410DAC, DC5, DDE, DF7, E10, E29; ECX = name, EDX = pattern, plain RET) are mocked with a __fastcall(ecx, edx) that logs both and returns 0 about a third of the time (every exit is taken)
// else non-zero. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHapticsBase_GetEffectID.cpp"

namespace {
uint32_t __fastcall tst_Match(uint32_t ecxIn, uint32_t edxIn) {
    lab::rec(0x005B2020u, nullptr, ecxIn, edxIn);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x00410DA0, 156, ZHapticsBase_GetEffectID) {
    typedef uint32_t(__stdcall * Fn)(const void*);
    const Fn original = (Fn)0x00410DA0;
    lab::CallMocks cm;
    cm.mock(0x005B2020, (void*)&tst_Match);
    cm.sites({0x00410DAC, 0x00410DC5, 0x00410DDE, 0x00410DF7, 0x00410E10, 0x00410E29});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t name_[16];
    lab::Scene sc;
    sc.add(name_, sizeof name_);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, name_, sizeof name_);
        const void* s = name_;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s); }, [&] { return h2::impl::ZHapticsBase_GetEffectID(nullptr, nullptr, s); });
    }
}
