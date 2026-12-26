// Differential test: FUN_005e3910 (0x005E3910, __thiscall (this unused, a0), RET 4): EAX = 0x005D4FD0(a0) (__cdecl, one argument, mocked at its call site; logs it). EAX is compared in full; ECX random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e3910.cpp"

namespace {
uint32_t __cdecl M4FD0(uint32_t a) {
    lab::rec(0x005D4FD0, nullptr, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E3910, 16, FUN_005e3910) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E3910;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&M4FD0);
    cm.sites({0x005E3915});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();
        const uint32_t a0 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, a0); }, [&] { return h2::impl::FUN_005e3910(ecxv, nullptr, a0); });
    }
}
