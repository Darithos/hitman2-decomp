// Differential test: ConstrainedParticleSystem::InitParticle (0x004DF880) against the original code. Lab v2: the only call (0x004DF050, __thiscall, 3 stack args) is mocked:
// it logs `this` (= the particle record the original computed) and its three arguments (position pointer, vector pointer, the mass float's raw bits), writes scripted bytes
// into rec+0x0C..0x33 (what the real callee writes) and returns a scripted full EAX, which must come back unchanged. The bounds test is a SIGNED `index >= count` with no
// lower bound (negative indices go through); the early exit returns `this` in EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_InitParticle.cpp"

namespace {
uint32_t __fastcall InitPartMock(void* rec, void*, uint32_t p2, uint32_t p3, uint32_t massBits) {
    lab::rec(0x004DF050, rec, p2, p3, massBits);
    for (int i = 0; i < 12; ++i) lab::put32(rec, 0x0C + 4 * i, lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x004DF880, 40, ConstrainedParticleSystem_InitParticle) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, const void*, const void*, uint32_t);
    const Fn original = (Fn)0x004DF880;
    lab::CallMocks cm;
    cm.mock(0x004DF050, (void*)&InitPartMock);
    cm.sites({0x004DF8A0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x40], parts[16 * 0x34], va[0x20], vb[0x20];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(parts, sizeof parts);
    sc.add(va, sizeof va);
    sc.add(vb, sizeof vb);
    for (int it = 0; it < 6000; ++it) {
        for (auto& s : self) lab::fill(c.rng, s, sizeof s);
        lab::fill(c.rng, parts, sizeof parts);
        lab::fill(c.rng, va, sizeof va);
        lab::fill(c.rng, vb, sizeof vb);
        uint8_t* const obj = self[c.rng.u32() & 1];                  // `this` is returned on the early exit: two different objects
        lab::putp(obj, 0x0F, parts + 6 * 0x34);                      // indices -6..9 stay inside the block
        int32_t index, count;
        switch (c.rng.below(5)) {
            case 0: index = (int32_t)c.rng.below(8) - 6; break;      // negative: no lower bound check, the call is made when index < count
            case 1: index = -1; break;
            case 2: index = 0; break;
            default: index = (int32_t)c.rng.below(10); break;
        }
        switch (c.rng.below(7)) {
            case 0: count = index; break;                            // index == count: out
            case 1: count = (int32_t)((uint32_t)index + 1u); break;  // index == count - 1: in
            case 2: count = (int32_t)((uint32_t)index - 1u); break;
            case 3: count = (int32_t)c.rng.below(14) - 4; break;
            case 4: count = (int32_t)0x80000000u; break;             // INT_MIN: every index is "out" (signed)
            case 5: count = 0x7FFFFFFF; break;                       // INT_MAX: every index but INT_MAX is "in"
            default: count = 10; break;
        }
        lab::put32(obj, 0x28, (uint32_t)count);
        const uint32_t massBits = (c.rng.below(3) == 0) ? c.rng.u32() : lab::specialF32(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, index, va, vb, massBits); },
                  [&] { return h2::impl::ConstrainedParticleSystem_InitParticle(obj, nullptr, index, va, vb, massBits); });
    }
}
