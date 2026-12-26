// Differential test: CCheckVisible_OnSeerObjectAdd (0x0048DF90, __thiscall, one argument, RET 4) against the original code. Three direct callees, all __thiscall and mocked
// (they log ECX and their arguments, results random): 0x0048E600 (one stack argument, RET 4), 0x0048E7E0 (one stack argument, RET 4), 0x0048E9A0 (two stack arguments, RET 8).
// The original passes the first two results on as arguments of the third (seer result first), so a swapped argument order shows up in the log. EAX must be 0 in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CCheckVisible_OnSeerObjectAdd.cpp"

LAB_TEST(0x0048DF90, 47, CCheckVisible_OnSeerObjectAdd) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0048DF90;
    lab::CallMocks cm;
    cm.mock(0x0048E600, (void*)&lab::MockU32<0x0048E600, uint32_t>::fn);
    cm.mock(0x0048E7E0, (void*)&lab::MockU32<0x0048E7E0, uint32_t>::fn);
    cm.mock(0x0048E9A0, (void*)&lab::MockU32<0x0048E9A0, uint32_t, uint32_t>::fn);
    cm.sites({0x0048DF9F, 0x0048DFA9, 0x0048DFB2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], pair[16];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pair, sizeof pair);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pair, sizeof pair);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pair); }, [&] { return h2::impl::CCheckVisible_OnSeerObjectAdd(self, nullptr, pair); });
    }
}
