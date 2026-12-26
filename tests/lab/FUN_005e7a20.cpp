// Differential test: FUN_005e7a20 (0x005E7A20, __thiscall, no argument, plain RET) against the original code: `push [this] ; call 0x005F4400 ; pop ecx ; ret`. 0x005F4400 is mocked at its call
// site (0x005E7A23) as a __cdecl function with one argument (it ignores ECX and overwrites EAX first thing); the mock logs the argument and returns a random full EAX, which must reach the caller.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e7a20.cpp"

namespace {
uint32_t __cdecl M5F4400(uint32_t p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E7A20, 10, FUN_005e7a20) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E7A20;
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&M5F4400);
    cm.sites({0x005E7A23});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e7a20(self, nullptr); });
    }
}
