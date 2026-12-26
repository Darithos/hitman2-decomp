// Differential test: FUN_00413e00 (0x00413E00) against the original code. Four stack arguments (the first is ignored), the caller pops them (plain RET): __cdecl.
// The callee 0x005A16FB (vsprintf) is mocked as a __cdecl function that logs (buf, fmt, ap) and returns a scripted full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00413e00.cpp"

namespace {
uint32_t __cdecl M5A16FB(uint32_t buf, uint32_t fmt, uint32_t ap) {      // __cdecl, 3 arguments, reads no ECX
    lab::rec(0x005A16FB, nullptr, buf, fmt, ap);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00413E00, 24, FUN_00413e00) {
    typedef uint32_t(__cdecl * Fn)(uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00413E00;
    lab::CallMocks cm;
    cm.mock(0x005A16FB, (void*)&M5A16FB);
    cm.sites({0x00413E0F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        const uint32_t a1 = c.rng.u32(), buf = c.rng.u32(), fmt = c.rng.u32(), ap = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a1, buf, fmt, ap); }, [&] { return h2::impl::FUN_00413e00(a1, buf, fmt, ap); });
    }
}
