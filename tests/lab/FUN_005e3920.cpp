// Differential test: FUN_005e3920 (0x005E3920, __thiscall (this unused, p), RET 4): p == 0 -> EAX = 0 (p itself); else EAX = 0x005F4400(p) (__cdecl, one argument, mocked at its call site; logs it).
// p is null a third of the time; EAX is compared in full; ECX random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e3920.cpp"

namespace {
uint32_t __cdecl M5F4400(uint32_t p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E3920, 18, FUN_005e3920) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E3920;
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&M5F4400);
    cm.sites({0x005E3929});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();
        const uint32_t p = (c.rng.below(3) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, p); }, [&] { return h2::impl::FUN_005e3920(ecxv, nullptr, p); });
    }
}
