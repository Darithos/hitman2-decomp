// Differential test: FUN_005b3300 (0x005B3300) against the original code. The callee 0x005FCD20 (mocked at its call site 0x005B3311) is a register-convention function: ECX = [this+4],
// EDX = the first argument, two stack arguments (RET 8, read from its asm). The mock logs ECX, EDX and both stack arguments and returns a random EAX; the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b3300.cpp"

namespace {
uint32_t __fastcall M5FCD20(void* ecxv, uint32_t edxv, uint32_t s1, uint32_t s2) {    // __fastcall(ECX, EDX) + 2 stack args, callee pops 8 (RET 8)
    lab::rec(0x005FCD20, ecxv, edxv, s1, s2);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B3300, 25, FUN_005b3300) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B3300;
    lab::CallMocks cm;
    cm.mock(0x005FCD20, (void*)&M5FCD20);
    cm.sites({0x005B3311});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2); }, [&] { return h2::impl::FUN_005b3300(self, nullptr, a0, a1, a2); });
    }
}
