// Differential test: CElevatorHouse_AddSound (0x004D2710) against the original code. __thiscall, RET 4; EAX = 0 (early exits) or the full result of 0x00441320.
// Mocked: 0x00424330 __thiscall(engine = [sys+0x98], id) RET 4 (site 004D2731) returns the fake object `obj` (2 of 3) or null; slot 9 of obj's vtable (call at 004D2751) takes NO
// stack argument and returns a random pointer value; 0x00441320 __thiscall(h, six stack args) RET 0x18 (site 004D2756) returns a random full EAX. Early-exit cases: [sys+0x189C] == 0,
// this+0x1E2 == 0, null lookup. Global g_pSysInterface (0x006A8C64) is the lab::SysIf fixture.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CElevatorHouse_AddSound.cpp"

namespace {
alignas(16) uint8_t g_obj[0x40];
bool g_null = false;
void* __fastcall MockLookup(void* self, void*, uint32_t id) {
    lab::rec(0x00424330, self, id);
    (void)lab::ret32();
    return g_null ? nullptr : static_cast<void*>(g_obj);
}
} // namespace

LAB_TEST(0x004D2710, 83, CElevatorHouse_AddSound) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004D2710;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&MockLookup);
    cm.mock(0x00441320, (void*)&lab::MockU32<0x00441320, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004D2731, 0x004D2756});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);
    alignas(16) uint8_t self[0x240];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_obj, sizeof g_obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_obj, sizeof g_obj);
        lab::putp(g_obj, 0, vt.slot);
        sys.fill(c.rng);
        if ((i % 5) == 0) lab::put32(sys.blk, 0x189C, 0u);
        if ((i % 7) == 0) { self[0x1E2] = self[0x1E3] = self[0x1E4] = self[0x1E5] = 0; }
        g_null = (i % 3) == 0;
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); },
                  [&] { return h2::impl::CElevatorHouse_AddSound(self, nullptr, a1); });
    }
}
