// Differential test: FUN_00597ae0 (0x00597AE0) against the original code. __thiscall, no stack argument, plain RET; a 5-state machine on this+0x39 (jump table 0x00597B40). Callees 0x00597B60 (site
// 0x00597AF4) and 0x00597BC0 (sites 0x00597B11, 0x00597B25): __thiscall, no stack arg, plain RET, mocked with full-EAX results that include values whose AL is 0 but whose upper bits are not (the
// function tests AL only and returns the full result). The state is drawn from 0..4 and from values above 4 (5, 0x100, 0x80000000, 0xFFFFFFFF). EAX and the state byte are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00597ae0.cpp"

namespace {
uint32_t __fastcall sri97ae0_M60(void* self, void*) {
    lab::rec(0x00597B60, self);
    const uint32_t k = lab::ret32();
    switch (k % 4) { case 0: return 0u; case 1: return 1u; case 2: return (k & 0xFFFFFF00u); default: return k; }
}
uint32_t __fastcall sri97ae0_MC0(void* self, void*) {
    lab::rec(0x00597BC0, self);
    const uint32_t k = lab::ret32();
    switch (k % 4) { case 0: return 0u; case 1: return 1u; case 2: return (k & 0xFFFFFF00u); default: return k; }
}
} // namespace

LAB_TEST(0x00597AE0, 96, FUN_00597ae0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00597AE0;
    lab::CallMocks cm;
    cm.mock(0x00597B60, (void*)&sri97ae0_M60);
    cm.mock(0x00597BC0, (void*)&sri97ae0_MC0);
    cm.sites({0x00597AF4, 0x00597B11, 0x00597B25});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t big[] = {5u, 6u, 0x100u, 0x80000000u, 0xFFFFFFFFu, 0x12345678u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t s = (c.rng.below(4) == 0) ? big[c.rng.below(6)] : c.rng.below(5);
        lab::put32(self, 0x39, s);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00597ae0(self, nullptr); });
    }
}
