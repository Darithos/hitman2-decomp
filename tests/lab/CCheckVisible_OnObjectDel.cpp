// Differential test: CCheckVisible_OnObjectDel (0x0048DF80, __thiscall, one argument, RET 4) against the original code. 0x0048E8B0 (__thiscall, one stack argument, RET 4) is mocked: it
// logs ECX and the argument and returns a random value that must NOT reach EAX (the original ends `xor eax,eax`: EAX = 0 in full).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CCheckVisible_OnObjectDel.cpp"

LAB_TEST(0x0048DF80, 15, CCheckVisible_OnObjectDel) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0048DF80;
    lab::CallMocks cm;
    cm.mock(0x0048E8B0, (void*)&lab::MockU32<0x0048E8B0, uint32_t>::fn);
    cm.sites({0x0048DF85});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::CCheckVisible_OnObjectDel(self, nullptr, a1); });
    }
}
