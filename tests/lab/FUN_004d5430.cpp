// Differential test: FUN_004d5430 (0x004D5430, constructor body of HM2CheckInsideMulti) against the original code. The base constructor 0x0048AF30 (__thiscall, no stack argument, plain RET)
// is mocked (logs ECX). The post-state of the object (+0, +8, +0x6E, +0x7C, +0x180) and EAX = this (full) are compared; the object is random, so the |= 0x20 on a random dword is checked.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d5430.cpp"

LAB_TEST(0x004D5430, 36, FUN_004d5430) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004D5430;
    lab::CallMocks cm;
    cm.mock(0x0048AF30, (void*)&lab::MockU32<0x0048AF30>::fn);
    cm.sites({0x004D5433});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004d5430(self, nullptr); });
    }
}
