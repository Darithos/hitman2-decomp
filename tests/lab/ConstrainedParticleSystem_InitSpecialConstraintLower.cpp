// Differential test: ConstrainedParticleSystem::InitSpecialConstraintLower (0x004DF830) against the original code. Lab v2: both calls are mocked.
//   0x004E0C80 (distance, __thiscall, 2 stack args, float in ST0): the mock returns a value with MORE precision than a float (a double, sometimes NaN/inf/denormal/huge), so the
//     FSTP m32 rounding (and the inexact flag in the FPU status word, which is compared) must be the original's; it logs `this` and both particle indices;
//   0x004DF160 (store into the 12-byte constraint, __thiscall, 3 stack args): the mock logs `this` (= the constraint record the original computed from the array pointer that
//     is read AFTER the distance call - the distance mock sometimes switches that pointer to a second array) and its arguments (the third is the float's raw bits),
//     writes scripted bytes into the record and returns a scripted full EAX, which must come back unchanged.
//   The early exits (signed compares: negative index, index == count, INT_MIN/INT_MAX) never write EAX: the original is called through lab::EaxThunk with a random entry EAX K
//   and ours gets K as `entryEax`; all 32 bits are compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ConstrainedParticleSystem_InitSpecialConstraintLower.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_alt = nullptr;

double __fastcall DistMock(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x004E0C80, self, a, b);
    const uint32_t pick = lab::ret32();
    double r;
    switch (pick % 8) {
        case 0: { const uint32_t bits = lab::specialF32(lab::g_env.ret); float f; memcpy(&f, &bits, 4); r = f; break; }
        case 1: r = (double)lab::retF() * 1.0000001192092896; break;          // needs more than 24 bits
        case 2: r = 1e300; break;
        case 3: r = -1e-300; break;
        case 4: r = 3.4028236e38; break;                                      // just above FLT_MAX: rounds to infinity
        default: r = (double)lab::retF() + 0.1234567890123; break;
    }
    if ((lab::ret32() & 7) == 0) lab::putp(g_self, 0x17, g_alt);
    return r;
}
uint32_t __fastcall StoreMock(void* rec, void*, uint32_t a, uint32_t b, uint32_t distBits) {
    lab::rec(0x004DF160, rec, a, b, distBits);
    for (int i = 0; i < 3; ++i) lab::put32(rec, 4 * i, lab::ret32());
    return lab::ret32();
}
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }
__declspec(noinline) uint32_t readStatusWord() {
    uint32_t r;
    __asm {
        fnstsw ax
        movzx eax, ax
        mov r, eax
    }
    return r;
}
}

LAB_TEST(0x004DF830, 66, ConstrainedParticleSystem_InitSpecialConstraintLower) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, int32_t, int32_t);
    lab::EaxThunk th(0x004DF830);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004E0C80, (void*)&DistMock);
    cm.mock(0x004DF160, (void*)&StoreMock);
    cm.sites({0x004DF84D, 0x004DF866});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], consA[24 * 12], consB[24 * 12];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(consA, sizeof consA);
    sc.add(consB, sizeof consB);
    g_self = self;
    g_alt = consB + 6 * 12;
    for (int it = 0; it < 8000; ++it) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, consA, sizeof consA);
        lab::fill(c.rng, consB, sizeof consB);
        lab::putp(self, 0x17, consA + 6 * 12);                       // indices -6..17 stay inside both blocks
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
            case 1: count = (int32_t)((uint32_t)index + 1u); break;  // index == count - 1: in (when index >= 0)
            case 2: count = (int32_t)((uint32_t)index - 1u); break;
            case 3: count = (int32_t)c.rng.below(20) - 3; break;
            case 4: count = (int32_t)0x80000000u; break;
            case 5: count = 0x7FFFFFFF; break;
            case 6: count = 0; break;
            default: count = 18; break;
        }
        lab::put32(self, 0x30, (uint32_t)count);
        const int32_t a = (int32_t)c.rng.u32(), b = (int32_t)c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        uint32_t swo = 0, swm = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); const uint32_t r = original(self, index, a, b); swo = readStatusWord(); return r; },
                  [&] { clearX87Flags(); const uint32_t r = h2::impl::ConstrainedParticleSystem_InitSpecialConstraintLower(self, k, index, a, b); swm = readStatusWord(); return r; });
        c.eq32(swo, swm, "x87 status word after the call");
    }
}
