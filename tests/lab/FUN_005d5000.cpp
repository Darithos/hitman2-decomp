// Differential test: FUN_005d5000 (0x005D5000) against the original code. TRUE REGISTER CONVENTION: begin in ECX, end in EDX, dest on the stack (`RET 4`); the original is called through a
// __fastcall(begin, end, dest) pointer. The CRT memcpy 0x005A1EF0 (__cdecl, three arguments, the caller pops) is mocked at the call site 0x005D500D: it logs (dest, src, count) and does not
// copy (the pointers are random 32-bit values), so the test compares the argument order, the count end-begin (wrapping) and the full EAX = (end - begin) + dest.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d5000.cpp"

namespace {
uint32_t __cdecl MMemcpy(uint32_t d, uint32_t s, uint32_t n) { lab::rec(0x005A1EF0, nullptr, d, s, n); return lab::ret32(); }
} // namespace

LAB_TEST(0x005D5000, 29, FUN_005d5000) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005D5000;
    lab::CallMocks cm;
    cm.mock(0x005A1EF0, (void*)&MMemcpy);
    cm.sites({0x005D500D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        const uint32_t begin = c.rng.u32();
        uint32_t end = c.rng.u32();
        switch (c.rng.below(4)) { case 0: end = begin; break; case 1: end = begin + c.rng.below(64); break; case 2: end = begin - c.rng.below(64); break; default: break; }
        const uint32_t dest = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(begin, end, dest); }, [&] { return h2::impl::FUN_005d5000(begin, end, dest); });
    }
}
