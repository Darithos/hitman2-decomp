// Differential test: ConstrainedParticleSystem::InitConstraint (0x004DF800) against the original code. Lab v2: the only call (0x004DF0A0, __thiscall, 3 stack args) is mocked:
// it logs `this` (= the constraint record the original computed) and its three arguments (a, b, the particle array pointer), writes scripted bytes into the 12-byte record
// and returns a scripted full EAX, which must come back unchanged. The bounds test is a signed compare on both sides (negative index, index == count, index == count-1,
// INT_MIN / INT_MAX); the early exits return the index itself in EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_InitConstraint.cpp"

namespace {
uint32_t __fastcall InitConsMock(void* cons, void*, uint32_t a, uint32_t b, uint32_t particles) {
    lab::rec(0x004DF0A0, cons, a, b, particles);
    for (int i = 0; i < 3; ++i) lab::put32(cons, 4 * i, lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x004DF800, 44, ConstrainedParticleSystem_InitConstraint) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, int32_t, int32_t);
    const Fn original = (Fn)0x004DF800;
    lab::CallMocks cm;
    cm.mock(0x004DF0A0, (void*)&InitConsMock);
    cm.sites({0x004DF824});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], parts[4 * 0x34], cons[24 * 12];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parts, sizeof parts);
    sc.add(cons, sizeof cons);
    for (int it = 0; it < 6000; ++it) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parts, sizeof parts);
        lab::fill(c.rng, cons, sizeof cons);
        lab::putp(self, 0x0F, parts);
        lab::putp(self, 0x13, cons + 6 * 12);                        // indices -6..17 stay inside the block
        int32_t index, count;
        switch (c.rng.below(6)) {
            case 0: index = (int32_t)c.rng.below(12) - 6; break;
            case 1: index = (int32_t)0x80000000u; break;
            case 2: index = 0x7FFFFFFF; break;
            case 3: index = -1; break;
            case 4: index = 0; break;
            default: index = (int32_t)c.rng.below(18); break;
        }
        switch (c.rng.below(8)) {
            case 0: count = index; break;                            // index == count: out
            case 1: count = (int32_t)((uint32_t)index + 1u); break;                        // index == count - 1: in (when index >= 0)
            case 2: count = (int32_t)((uint32_t)index - 1u); break;
            case 3: count = (int32_t)c.rng.below(20) - 3; break;
            case 4: count = (int32_t)0x80000000u; break;
            case 5: count = 0x7FFFFFFF; break;
            case 6: count = 0; break;
            default: count = 18; break;
        }
        lab::put32(self, 0x2C, (uint32_t)count);
        const int32_t a = (int32_t)c.rng.u32(), b = (int32_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index, a, b); },
                  [&] { return h2::impl::ConstrainedParticleSystem_InitConstraint(self, nullptr, index, a, b); });
    }
}
