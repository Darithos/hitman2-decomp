// Differential test: FUN_0060ed60 (0x0060ED60) against the original code. __thiscall, two stack arguments (RET 8). Three direct calls mocked at their sites:
// 0x00612570 (RET 4), 0x0060EDA0 (RET 8), 0x006124D0 (RET 4), all __thiscall with ECX = this and scripted full-EAX results. The early path (byte this+0x98 == 0) returns the
// ENTRY EAX with AL = 0, so the original is entered through lab::EaxThunk with a random EAX that is also passed as `entryEax`.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0060ed60.cpp"

LAB_TEST(0x0060ED60, 64, FUN_0060ed60) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    lab::EaxThunk th(0x0060ED60);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00612570, (void*)&lab::MockU32<0x00612570, uint32_t>::fn);
    cm.mock(0x0060EDA0, (void*)&lab::MockU32<0x0060EDA0, uint32_t, uint32_t>::fn);
    cm.mock(0x006124D0, (void*)&lab::MockU32<0x006124D0, uint32_t>::fn);
    cm.sites({0x0060ED7C, 0x0060ED89, 0x0060ED93});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) self[0x98] = 0;
        else if (self[0x98] == 0) self[0x98] = 1 + (uint8_t)c.rng.below(255);
        void* const a1 = (void*)(uintptr_t)c.rng.u32();
        void* const a2 = (void*)(uintptr_t)c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_0060ed60(self, k, a1, a2); });
    }
}
