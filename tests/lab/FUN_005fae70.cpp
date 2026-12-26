// Differential test: FUN_005fae70 (0x005FAE70) against the original code: __thiscall, no stack argument. One direct call of 0x005A1577 (__stdcall, five arguments, RET 0x14, ECX not read) at 0x005FAE85,
// mocked: the mock logs all five arguments (this+0x10, 0x5B, 4, and the two function-pointer constants). The stores into the object are compared in the post-state; EAX = this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005fae70.cpp"

namespace {
uint32_t __stdcall MArr5A1577(uint32_t a, uint32_t b, uint32_t cc, uint32_t d, uint32_t e) {
    lab::rec(0x005A1577, nullptr, a, b, cc, d, e);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005FAE70, 74, FUN_005fae70) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FAE70;
    lab::CallMocks cm;
    cm.mock(0x005A1577, (void*)&MArr5A1577);
    cm.sites({0x005FAE85});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fae70(self, nullptr); });
    }
}
