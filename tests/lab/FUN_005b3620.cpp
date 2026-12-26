// Differential test: FUN_005b3620 (0x005B3620, set a float property from a string) against the original code.
//  * text != 0 (three quarters of the time): atof 0x005A1324 (__cdecl, one stack argument, returns a double in ST0; call site 0x005B362C) is mocked: it logs the pointer, REDIRECTS the
//    dword [this+0x104] to a second target block half of the time (the original re-reads it AFTER the call) and returns a double built from random bits (NaNs, infinities, denormals,
//    float-overflowing values and plain numbers all occur). The stored float and the returned pointer are compared; the x87 stack tag word is checked by the framework.
//  * text == 0: the original calls slot 1 of this (`call [edx+4]`: the real target 0x005B34F0 is `lea eax,[ecx+4]`, no argument; mocked in a MockVT, random result) and then 0x005B3060
//    (__thiscall, no stack argument, call site 0x005B3649; mocked, logs ECX = the slot's result, random EAX). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b3620.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_alt = nullptr;

double __cdecl MAtof(const char* s) {
    lab::rec(0x005A1324, nullptr, s);
    const uint32_t k = lab::ret32();
    if (k & 1) lab::putp(g_self, 0x104, g_alt);
    const uint32_t hi = lab::ret32(), lo = lab::ret32();
    uint64_t bits = ((uint64_t)hi << 32) | lo;
    switch ((k >> 1) & 7) {
        case 0: { double d = (double)(int32_t)lo / 7.0; memcpy(&bits, &d, 8); break; }          // an ordinary number
        case 1: bits = 0x47EFFFFFE0000000ull + (lo & 3); break;                                  // around FLT_MAX (rounds to FLT_MAX or overflows)
        case 2: bits = 0x3810000000000000ull + (lo & 0xFFFF); break;                             // near the float denormal boundary
        case 3: bits = 0x7FF0000000000000ull | (hi & 0x000FFFFF) | (((uint64_t)lo & 1) << 51); break;    // inf / NaN
        default: break;                                                                          // fully random bits
    }
    double d;
    memcpy(&d, &bits, 8);
    return d;
}
} // namespace

LAB_TEST(0x005B3620, 50, FUN_005b3620) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005B3620;
    lab::CallMocks cm;
    cm.mock(0x005A1324, (void*)&MAtof);
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);
    cm.sites({0x005B362C, 0x005B3649});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(1, (void*)&lab::MockU32<1>::fn);
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t tgtA[0x20];
    alignas(16) uint8_t tgtB[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tgtA, sizeof tgtA);
    sc.add(tgtB, sizeof tgtB);
    g_self = self;
    g_alt = tgtB + 1;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tgtA, sizeof tgtA);
        lab::fill(c.rng, tgtB, sizeof tgtB);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x104, tgtA + 3);
        const char* text = (c.rng.below(4) == 0) ? nullptr : reinterpret_cast<const char*>(static_cast<uintptr_t>(c.rng.u32() | 1u));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, text); }, [&] { return h2::impl::FUN_005b3620(self, nullptr, text); });
    }
}
