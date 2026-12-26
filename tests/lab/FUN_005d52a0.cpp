// Differential test: FUN_005d52a0 (0x005D52A0, __thiscall, no stack args, plain RET). Direct callees 0x005D7A30 and 0x005B2B40 (both thiscall RET 0) mocked; the virtual call [[this]+0x84]
// (one stack argument) is mocked through a fake vtable and returns a small value so the countdown loop stays short. LIMIT: the real callees never run; the counter starts below 40.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d52a0.cpp"

namespace {
uint32_t __fastcall mvt(void* s, void*, uint32_t a) {
    lab::rec(33, s, a);
    return lab::ret32() & 15;
}
}

LAB_TEST(0x005D52A0, 95, FUN_005d52a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005D52A0;
    lab::CallMocks cm;
    cm.mock(0x005D7A30, (void*)&lab::MockU32<0x005D7A30>::fn);
    cm.mock(0x005B2B40, (void*)&lab::MockZ<0x005B2B40>::fn);
    cm.sites({0x005D52AA, 0x005D52B7});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(33, (void*)&mvt);
    alignas(16) uint8_t self[0x40], sub[0xC0], inner[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    sc.add(inner, sizeof inner);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, inner, sizeof inner);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0xc, sub);
        lab::putp(sub, 4, inner);
        const uint32_t cnt = c.rng.u32() % 40;
        memcpy(sub + 0x98, &cnt, 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005d52a0(self, nullptr); });
    }
}
