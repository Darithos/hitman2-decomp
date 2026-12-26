// Differential test: FUN_00424700 (0x00424700) against the original code: `push 0x424710 ; call 0x005A1CFE ; pop ecx ; ret` (no arguments, plain RET). 0x005A1CFE (atexit, __cdecl, one argument,
// the caller pops it) is mocked: the mock logs the argument and returns a random full EAX, which both sides must return unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00424700.cpp"

namespace {
uint32_t __cdecl MAtexit(uint32_t fn) { lab::rec(0x005A1CFE, nullptr, fn); return lab::ret32(); }
}

LAB_TEST(0x00424700, 12, FUN_00424700) {
    typedef uint32_t(__thiscall * Fn)();
    const Fn original = (Fn)0x00424700;
    lab::CallMocks cm;
    cm.mock(0x005A1CFE, (void*)&MAtexit);
    cm.sites({0x00424705});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[16];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00424700(nullptr, nullptr); });
    }
}
