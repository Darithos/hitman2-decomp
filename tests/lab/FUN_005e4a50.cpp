// Differential test: FUN_005e4a50 (0x005E4A50, __thiscall, no stack argument, plain RET): EAX = 0x005F4400(*(void**)this) (__cdecl, one argument, mocked at its call site; logs the argument).
// EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e4a50.cpp"

namespace {
uint32_t __cdecl M5F4400(uint32_t p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E4A50, 10, FUN_005e4a50) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E4A50;
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&M5F4400);
    cm.sites({0x005E4A53});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e4a50(self, nullptr); });
    }
}
