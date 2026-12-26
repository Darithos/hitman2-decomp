// Differential test: ConstrainedParticleSystem::SetParticleVel (0x004DF7E0) against the original code. Lab v2: the only call (0x004DF030, __thiscall, 1 stack arg = the
// vector pointer) is mocked: it logs `this` (= the particle record the original computed) and the argument, writes scripted bytes into rec+0x24..0x2F (what the real callee
// writes) and returns a scripted full EAX, which must come back unchanged (the original returns the callee's EAX).
// Negative indices are covered by pointing the array field into the middle of the block.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_SetParticleVel.cpp"

namespace {
uint32_t __fastcall SetVelMock(void* rec, void*, uint32_t vec) {
    lab::rec(0x004DF030, rec, vec);
    for (int i = 0; i < 3; ++i) lab::put32(rec, 0x24 + 4 * i, lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x004DF7E0, 27, ConstrainedParticleSystem_SetParticleVel) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, const void*);
    const Fn original = (Fn)0x004DF7E0;
    lab::CallMocks cm;
    cm.mock(0x004DF030, (void*)&SetVelMock);
    cm.sites({0x004DF7F3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], arr[10 * 0x34], vec[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    sc.add(vec, sizeof vec);
    for (int it = 0; it < 4000; ++it) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, vec, sizeof vec);
        const int k = (int)c.rng.below(4);
        const int rno = (int)c.rng.below(6);
        lab::putp(self, 0x0F, arr + (k + 1) * 0x34);
        const int32_t index = rno - k - 1;                           // -4..4
        const void* v = (c.rng.below(4) == 0) ? (const void*)(arr + 0x34 + 4 * c.rng.below(8)) : (const void*)vec;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index, v); },
                  [&] { return h2::impl::ConstrainedParticleSystem_SetParticleVel(self, nullptr, index, v); });
    }
}
