// Differential test: FUN_005e22f0 (0x005E22F0, __thiscall destructor body, plain RET). this+0 := 0x00661350; when the pointer at this+8 is non-null: 0x005E2310(child) (__thiscall, mocked) and
// 0x005F4400(child) (__cdecl, mocked; logs the argument). EAX = the delete call's result, or the CALLER's EAX when the pointer is null: the original is entered through lab::EaxThunk with a random
// EAX (also passed as entryEax) and all 32 bits are compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005e22f0.cpp"

namespace {
uint32_t __cdecl M5F4400(void* p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E22F0, 32, FUN_005e22f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005E22F0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005E2310, (void*)&lab::MockU32<0x005E2310>::fn);
    cm.mock(0x005F4400, (void*)&M5F4400);
    cm.sites({0x005E2300, 0x005E2306});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 8, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e22f0(self, k); });
    }
}
