// Differential test: FUN_005b3770 (0x005B3770, set a boolean property from a string) against the original code.
//  * text != 0 (three quarters of the time): atoi 0x005A1371 (__cdecl, one stack argument, result in EAX; call site 0x005B377C) is mocked: it logs the pointer, REDIRECTS the dword
//    [this+0x104] to a second target block half of the time (the original re-reads it AFTER the call) and returns zero or a random value (so the stored byte is 0/1 and EAX keeps the
//    upper 24 bits of the result: a bool return would fail).
//  * text == 0: the original calls slot 1 of this (`call [edx+4]`: the real target 0x005B34F0 is `lea eax,[ecx+4]`, no argument; mocked in a MockVT, random result) and then 0x005B3060
//    (__thiscall, no stack argument, call site 0x005B379E; mocked, logs ECX = the slot's result, random EAX). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b3770.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_alt = nullptr;

uint32_t __cdecl MAtoi(const char* s) {
    lab::rec(0x005A1371, nullptr, s);
    const uint32_t k = lab::ret32();
    if (k & 1) lab::putp(g_self, 0x104, g_alt);
    switch ((k >> 1) & 3) {
        case 0: return 0u;
        case 1: return lab::ret32() & 0xFFFFFF00u;       // non-zero with AL == 0
        case 2: return 1u;
        default: return lab::ret32();
    }
}
} // namespace

LAB_TEST(0x005B3770, 55, FUN_005b3770) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005B3770;
    lab::CallMocks cm;
    cm.mock(0x005A1371, (void*)&MAtoi);
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);
    cm.sites({0x005B377C, 0x005B379E});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, text); }, [&] { return h2::impl::FUN_005b3770(self, nullptr, text); });
    }
}
