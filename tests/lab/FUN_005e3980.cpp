// Differential test: FUN_005e3980 (0x005E3980, __thiscall (this unused, a0, a1), RET 8): EAX = 0x005E21E0(ECX = a0, EDX = a1), a true register convention (no stack argument, plain RET), mocked at its
// call site; the mock logs ECX and EDX. EAX is compared in full; the wrapper's own ECX is random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e3980.cpp"

namespace {
uint32_t __fastcall M21E0(uint32_t ecxv, uint32_t edxv) {
    lab::rec(0x005E21E0, nullptr, ecxv, edxv);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E3980, 16, FUN_005e3980) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005E3980;
    lab::CallMocks cm;
    cm.mock(0x005E21E0, (void*)&M21E0);
    cm.sites({0x005E3988});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, a0, a1); }, [&] { return h2::impl::FUN_005e3980(ecxv, nullptr, a0, a1); });
    }
}
