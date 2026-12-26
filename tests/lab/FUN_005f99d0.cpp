// Differential test: FUN_005f99d0 (0x005F99D0, destroy the 4 embedded elements) against the original code (__thiscall, no argument, plain RET). The callee 0x005A1483 (__stdcall, four stack
// arguments, RET 0x10) is mocked; its result is scripted and must come back in all of EAX; the log shows the four arguments (this+0x10, 0x5B, 4, 0x005FAAF0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f99d0.cpp"

namespace {
uint32_t __stdcall MVecDtor(uint32_t a, uint32_t b, uint32_t n, uint32_t fn) {
    lab::rec(0x005A1483, nullptr, a, b, n, fn);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005F99D0, 19, FUN_005f99d0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F99D0;
    lab::CallMocks cm;
    cm.mock(0x005A1483, (void*)&MVecDtor);
    cm.sites({0x005F99DD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f99d0(self, nullptr); });
    }
}
