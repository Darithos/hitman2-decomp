// Differential test: FUN_005e4d90 (0x005E4D90, free function, plain RET, no stack argument, ECX unused). Global 0x006C7044 (the singleton pointer, read and cleared; declared as a 4-byte global fixture and
// randomised, null a third of the time). When non-null: 0x005E4B80(p) (__thiscall, no stack argument; mocked, logs ECX), 0x005F4400(p) (__cdecl; mocked, logs p and returns EAX), then the global := 0.
// When null the original writes no EAX: the CALLER's EAX comes back (lab::EaxThunk + entryEax, all 32 bits compared).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005e4d90.cpp"

namespace {
uint32_t __cdecl M5F4400(uint32_t p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E4D90, 39, FUN_005e4d90) {
    typedef uint32_t(__cdecl * Fn)();
    lab::EaxThunk th(0x005E4D90);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005E4B80, (void*)&lab::MockU32<0x005E4B80>::fn);
    cm.mock(0x005F4400, (void*)&M5F4400);
    cm.sites({0x005E4D9D, 0x005E4DA3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.global(0x006C7044, 4);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        if (c.rng.below(3) == 0) sc.setG<uint32_t>(0x006C7044, 0u);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_005e4d90(nullptr, k); });
    }
}
