// Differential test: FUN_005de8a0 (0x005DE8A0, plain RET) against the original code. `this`+4 holds a sub-object pointer, null in a quarter of the cases (then neither call is made and EAX is the
// ENTRY EAX: the original is entered through lab::EaxThunk with a chosen EAX and the same value is passed as entryEax). Mocks: 0x005DE8C0 (__thiscall, no stack argument, ECX = the sub-object;
// its result must not reach EAX) and the free 0x005F4400 (__cdecl, one argument popped by the caller, returns a random full EAX). The vtable store 0x00661208 is in the post-state.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005de8a0.cpp"

namespace {
uint32_t __cdecl FreeMock(void* p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
}

LAB_TEST(0x005DE8A0, 32, FUN_005de8a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005DE8A0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005DE8C0, (void*)&lab::MockU32<0x005DE8C0>::fn);
    cm.mock(0x005F4400, (void*)&FreeMock);
    cm.sites({0x005DE8B0, 0x005DE8B6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x20];
    alignas(16) uint8_t sub[0x20];
    lab::Scene sc;
    for (auto& o : obj) sc.add(o, sizeof o);
    sc.add(sub, sizeof sub);
    for (int i = 0; i < 4000; ++i) {
        for (auto& o : obj) lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, sub, sizeof sub);
        void* const self = obj[c.rng.u32() & 1];
        lab::putp(self, 4, (i & 3) == 0 ? nullptr : (const void*)sub);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005de8a0(self, k); });
    }
}
