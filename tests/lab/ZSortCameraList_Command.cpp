// Differential test: ZSortCameraList_Command (0x004C5D60) against the original code. __thiscall, two stack arguments (cmd, arg), RET 8, EAX = 0 always.
// Mocked: 0x004C5CA0, 0x004C5D20, 0x004C5CE0 (thiscall, RET 4, sites 004C5D73 / 004C5D8E / 004C5DE4), 0x00424330 (thiscall RET 4, site 004C5DB2, returns the geometry block),
// vtable slot 70 of the geometry block (3 stack arguments, RET 12). Paths: the four word matches (the stored words are set equal to the low word of cmd in turn, the high half of cmd
// is random junk) and the no-match path. g_pSysInterface = the lab::SysIf fixture.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZSortCameraList_Command.cpp"

namespace {
alignas(16) uint8_t g_geom[0x40];
}

LAB_TEST(0x004C5D60, 143, ZSortCameraList_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C5D60;
    lab::CallMocks cm;
    cm.mock(0x004C5CA0, (void*)&lab::MockU32<0x004C5CA0, uint32_t>::fn);
    cm.mock(0x004C5D20, (void*)&lab::MockU32<0x004C5D20, uint32_t>::fn);
    cm.mock(0x004C5CE0, (void*)&lab::MockU32<0x004C5CE0, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x004C5D73, 0x004C5D8E, 0x004C5DB2, 0x004C5DE4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::MockVT gvt;
    gvt.set(70, (void*)&lab::MockU32<70, uint32_t, uint32_t, uint32_t>::fn);
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(g_geom);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_geom, sizeof g_geom);
    sys.declare(sc);
    static const uint32_t offs[4] = {0x7E, 0x80, 0x84, 0x8A};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_geom, sizeof g_geom);
        lab::putp(g_geom, 0, gvt.slot);
        sys.fill(c.rng);
        const uint32_t cmd = c.rng.u32();
        const uint32_t arg = c.rng.u32();
        const int which = i % 6;                                         // 0..3: that word matches (the earlier ones are made to differ), 4..5: no match
        for (int k = 0; k < 4; ++k) {
            uint16_t w = static_cast<uint16_t>(cmd);
            if (k > which || which >= 4) w = static_cast<uint16_t>(cmd + 1 + c.rng.below(100));      // a later field may also equal cmd: keep it random-but-different mostly
            if (k == which && which < 4) w = static_cast<uint16_t>(cmd);
            if (k < which) w = static_cast<uint16_t>(cmd ^ 0x0100);
            memcpy(self + offs[k], &w, 2);
        }
        if (which == 4) { uint16_t w = static_cast<uint16_t>(cmd); memcpy(self + 0x8A, &w, 2); }   // only the LAST field matches
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, arg); },
                  [&] { return h2::impl::ZSortCameraList_Command(self, nullptr, cmd, arg); });
    }
    lab::g_retPtrs.clear();
}
