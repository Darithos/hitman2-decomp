// Differential test: FUN_005ed670 (0x005ED670) against the original. __thiscall, no stack argument, plain RET; entryEax on the early exit (lab::EaxThunk). Mocks: six __thiscall callees
// (no stack args, ECX = a member address; MockU32), 0x005F4400 (cdecl, one stack argument, returns a full random EAX).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ed670.cpp"

namespace {
uint32_t __cdecl s_ed670_M5F4400(uint32_t a) { lab::rec(0x005F4400, nullptr, a); return lab::ret32(); }
}

LAB_TEST(0x005ED670, 111, FUN_005ed670) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005ED670);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00628510, (void*)&lab::MockU32<0x00628510>::fn);
    cm.mock(0x00619620, (void*)&lab::MockU32<0x00619620>::fn);
    cm.mock(0x006199B0, (void*)&lab::MockU32<0x006199B0>::fn);
    cm.mock(0x0061A020, (void*)&lab::MockU32<0x0061A020>::fn);
    cm.mock(0x0061A0C0, (void*)&lab::MockU32<0x0061A0C0>::fn);
    cm.mock(0x006286A0, (void*)&lab::MockU32<0x006286A0>::fn);
    cm.mock(0x005F4400, (void*)&s_ed670_M5F4400);
    cm.sites({0x005ED683, 0x005ED68E, 0x005ED699, 0x005ED6A4, 0x005ED6AF, 0x005ED6BA, 0x005ED6C7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x2400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t sel = c.rng.below(8);
        self[0x2307] = (sel < 2) ? 0 : (uint8_t)(1 + c.rng.below(255));
        if (c.rng.below(3) == 0) lab::put32(self, 0xD, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ed670(self, k); });
    }
}
