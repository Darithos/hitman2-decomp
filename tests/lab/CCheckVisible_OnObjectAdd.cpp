// Differential test: CCheckVisible_OnObjectAdd (0x0048DF20). __thiscall, one stack argument, RET 4, EAX = 0. 0x0048E7E0 (1 stack arg) and 0x0048E9A0 (2 stack args, called once per used
// record) are mocked. Records (200 x 0x1B0 bytes at +0x6BE) are zeroed in their first dword at random so both branches of the loop test are driven.
// Padding 0x0048DF3A (6 bytes) is executed in the original, not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CCheckVisible_OnObjectAdd.cpp"

LAB_TEST(0x0048DF20, 70, CCheckVisible_OnObjectAdd) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0048DF20;
    lab::CallMocks cm;
    cm.mock(0x0048E7E0, (void*)&lab::MockU32<0x0048E7E0, uint32_t>::fn);
    cm.mock(0x0048E9A0, (void*)&lab::MockU32<0x0048E9A0, uint32_t, uint32_t>::fn);
    cm.sites({0x0048DF2B, 0x0048DF49});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t self[0x15900];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 1500; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (uint32_t r = 0; r < 200; ++r)
            if (c.rng.u32() % 3 == 0) lab::put32(self, 0x6BEu + r * 0x1B0u, 0);
        const uint32_t obj = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::CCheckVisible_OnObjectAdd(self, nullptr, obj); });
    }
}
