// Differential test: FUN_00429b60 (0x00429B60) against the original code. __thiscall, two stack arguments (RET 8); ECX is handed on to the callee unchanged. The callee 0x00429B90 (__thiscall,
// RET 12: three stack arguments (a1, pointer, count)) is mocked at 0x00429B74. The second argument it receives is the address of the ORIGINAL's own stack argument slot, which differs between the two
// runs, so the mock logs the value BEHIND the pointer (a2) instead of the pointer. It returns 0, 1, 2 or a random value (the function maps exactly 1 to 1, everything else to 0), full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00429b60.cpp"

namespace {
uint32_t __fastcall M9B90(void* self, void*, uint32_t a1, const uint32_t* p, uint32_t n) {
    lab::rec(0x00429B90, self, a1, *p, n);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 0u;
        case 1: return 1u;
        case 2: return 2u;
        default: return lab::ret32();
    }
}
} // namespace

LAB_TEST(0x00429B60, 34, FUN_00429b60) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00429B60;
    lab::CallMocks cm;
    cm.mock(0x00429B90, (void*)&M9B90);
    cm.sites({0x00429B74});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00429b60(self, nullptr, a1, a2); });
    }
}
