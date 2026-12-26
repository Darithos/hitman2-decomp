// Differential test: CWaypointFollow_Command (0x0050DC20, thiscall, two stack arguments, RET 8, EAX = 0 always). Global fixture: g_pSysInterface (0x006A8C64) -> +0x98 is the receiver of the direct call
// 0x00424330 (mocked: returns a geometry block); the embedded object at this+0xA2 (slot 12, one argument), the geometry's object at +0x18 (slots 5 and 12), the object at [this+0x6E] (slot 33,
// two arguments) are vtable mocks; 0x0050E580 (RET 8) is a direct mock. Command ids: one of the four stored ids about 4 times in 5, else random.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CWaypointFollow_Command.cpp"

LAB_TEST(0x0050DC20, 285, CWaypointFollow_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0050DC20;
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t geom[0x40];
    alignas(16) uint8_t obj18[0x40];
    alignas(16) uint8_t objM[0x40];
    alignas(16) uint8_t arg[0x40];
    lab::MockVT embvt, gvt, mvt;
    embvt.set(12, (void*)&lab::MockU32<12, void*>::fn);
    gvt.set(5, (void*)&lab::MockU32<5>::fn);
    gvt.set(12, (void*)&lab::MockU32<12, uint32_t>::fn);
    mvt.set(33, (void*)&lab::MockU32<33, void*, void*>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sc.add(obj18, sizeof obj18);
    sc.add(objM, sizeof objM);
    sc.add(arg, sizeof arg);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x0050E580, (void*)&lab::MockU32<0x0050E580, uint32_t, void*>::fn);
    cm.sites({0x0050DC82, 0x0050DCB7});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_retPtrs = {geom};
    static const uint32_t idOff[4] = {0x1A2, 0x1A4, 0x1A8, 0x1A6};
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, obj18, sizeof obj18);
        lab::fill(c.rng, objM, sizeof objM);
        lab::fill(c.rng, arg, sizeof arg);
        sys.fill(c.rng);
        lab::putp(self, 0xA2, embvt.slot);
        lab::putp(self, 0x6E, objM);
        lab::putp(objM, 0, mvt.slot);
        lab::putp(geom, 0x18, obj18);
        lab::putp(obj18, 0, gvt.slot);
        for (int k = 0; k < 4; ++k) { self[idOff[k]] = (uint8_t)(0x10 + k * 3); self[idOff[k] + 1] = (uint8_t)(c.rng.u32() & 0x3F); }
        uint32_t a1 = c.rng.u32();
        const uint32_t pick = c.rng.below(5);
        if (pick < 4) a1 = (a1 & 0xFFFF0000u) | (uint16_t)(self[idOff[pick]] | (self[idOff[pick] + 1] << 8));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, arg); }, [&] { return h2::impl::CWaypointFollow_Command(self, nullptr, a1, arg); });
    }
}
