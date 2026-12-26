// Differential test: FUN_00405210 (0x00405210) against the original code. The notifier 0x00405830 (__thiscall, RET 8: label address, value) is mocked (logs ECX and both arguments, returns a random
// EAX). The float at this+0xE4 is driven against the argument: equal (also +0 vs -0), next float up/down, NaN (either side), infinities, random. The equal path returns
// (entry EAX & 0xFFFF0000) | x87 status word, so the original is called through lab::EaxThunk and fnclex runs before both calls (the sticky exception bits would differ otherwise).
// FNLAB_PC=24 / 53.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00405210.cpp"

namespace {
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }          // inline asm is not allowed inside a lambda
}

LAB_TEST(0x00405210, 43, FUN_00405210) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00405210);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00405830, (void*)&lab::MockU32<0x00405830, uint32_t, uint32_t>::fn);   // __thiscall RET 8
    cm.sites({0x00405233});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x110];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t field = lab::specialF32(c.rng);
        lab::put32(self, 0xE4, field);
        uint32_t arg;
        switch (c.rng.below(9)) {
            case 0: case 1: case 2: arg = field; break;                      // equal (NaN fields: unordered)
            case 3: arg = field ^ 0x80000000u; break;                        // +0 vs -0 / negated
            case 4: arg = field + 1; break;
            case 5: arg = field - 1; break;
            case 6: arg = lab::specialF32(c.rng); break;
            default: arg = c.rng.u32(); break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); return original(self, arg); },
                  [&] { clearX87Flags(); return h2::impl::FUN_00405210(self, k, arg); });
    }
}
