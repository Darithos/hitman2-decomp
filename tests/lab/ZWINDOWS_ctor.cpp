// Differential test: ZWINDOWS_ctor (0x004BC890) against the original code. Direct calls mocked (callmock.h), the global g_pSysInterface (0x006A8C64) is the ready-made fixture
// (sysif.h), vtable slots: system interface slot 67 (0x10C), the scene-com object's slot 24 (0x60).
//  * 0x004B9010 (ZWINGROUP ctor) logs its arguments and OVERWRITES the first 0x98 bytes of the object with scripted random bytes (the stores after it, [0x00] = vtable and [0x94] = 1.0f,
//    must win: wrong order / missing stores show up in the post-state);
//  * 0x005B3510 returns a random full EAX: it is stored at this[0x60] and passed to the system interface (a wrong source value shows up);
//  * 0x00422270 returns the scene-com object (a test block) and flips [g_pSysInterface+0x98] between two engine blocks: the original re-reads the global chain (third read) for the
//    0x00424310 call, so that call's `this` must be the SECOND engine block; 0x00424310 returns a random full EAX (the reference passed to the scene-com vf24);
//  * 0x00424310 flips the scene-com object's vtable pointer between two tables (slot 24 logs 24 or 0x1024): the original loaded the vtable BEFORE the call (EBX) and calls through that one;
//  * 0x004DFA10 returns 0 about half of the time (then 0x005B3510 is skipped, 0 is stored and passed).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_ctor.cpp"

namespace {
lab::SysIf* g_sys = nullptr;
alignas(16) uint8_t g_engine2[0x2000], g_scene[0x40];
lab::MockVT g_vtA, g_vtB;

uint32_t __fastcall M4B9010(void* self, void*, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(0x004B9010, self, a, b, c3);
    for (uint32_t i = 0; i < 0x98; i += 4) lab::put32(self, i, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl AllocDef(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    if (g_sys) lab::putp(g_sys->blk, 0x98, (lab::ret32() & 1) ? (void*)g_sys->engine : (void*)g_engine2);
    lab::ret32();
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_scene));
}
uint32_t __fastcall M424310(void* self, void*, uint32_t geom) {
    lab::rec(0x00424310, self, geom);
    lab::putp(g_scene, 0, (lab::ret32() & 1) ? (void*)g_vtA.slot : (void*)g_vtB.slot);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BC890, 318, ZWINDOWS_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BC890;
    lab::CallMocks cm;
    cm.mock(0x004B9010, (void*)&M4B9010);
    cm.mock(0x005AF5A0, (void*)&lab::MockU32<0x005AF5A0, uint32_t, uint32_t>::fn);
    cm.mock(0x005AEDD0, (void*)&lab::MockU32<0x005AEDD0, uint32_t, uint32_t>::fn);
    cm.mock(0x005AE590, (void*)&lab::MockU32<0x005AE590>::fn);
    cm.mock(0x004DFA10, (void*)&AllocDef);
    cm.mock(0x005B3510, (void*)&lab::MockU32<0x005B3510, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424310, (void*)&M424310);
    cm.sites({0x004BC8C0, 0x004BC8D5, 0x004BC8E8, 0x004BC8F8, 0x004BC90B, 0x004BC93D, 0x004BC965, 0x004BC990, 0x004BC9A8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::SysIf sys;
    g_sys = &sys;
    sys.vt.set(67, (void*)&lab::MockU32<67, uint32_t>::fn);
    g_vtA.set(24, (void*)&lab::MockU32<24, uint32_t, uint32_t, uint32_t>::fn);
    g_vtB.set(24, (void*)&lab::MockU32<0x1024, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t obj[2][0x640];                      // the object is 0x5F7 bytes; the tail and a second object are guards
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(g_engine2, sizeof g_engine2);
    sc.add(g_scene, sizeof g_scene);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, g_engine2, sizeof g_engine2);
        lab::fill(c.rng, g_scene, sizeof g_scene);
        sys.fill(c.rng);
        lab::putp(g_engine2, 0, sys.evt.slot);
        lab::putp(g_scene, 0, g_vtA.slot);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZWINDOWS_ctor(self, nullptr, a1, a2, a3); });
    }
    g_sys = nullptr;
}
