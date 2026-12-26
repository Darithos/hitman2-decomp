// Differential test: FUN_0049fa70 (0x0049FA70, __thiscall, one unused stack argument, RET 4) against the original code. byte this+0x90 is zero in some cases. Direct callees (mocked): 0x00422270
// (RET 0, site 0x0049FA90, returns the scene block), 0x00424330 (RET 4, site 0x0049FACB, returns the geom block or null). Virtual: the scene block's slot 34 (2 stack args: the name string address
// and the out id; custom mock that writes the id (zero in some cases) and logs its value, no stack address) and the geom's slot 70 (3 stack args, RET 0xC). EAX is 0 or 1 (compared in full).
// g_pSysInterface = lab::SysIf (read three times by the original).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0049fa70.cpp"

namespace {
void* g_syc_fa70_scene = nullptr;
void* g_syc_fa70_geom = nullptr;
void* __fastcall syc_fa70_D2270(void*, void*) { lab::rec(0x00422270, nullptr); return g_syc_fa70_scene; }
void* __fastcall syc_fa70_D4330(void* self, void*, uint32_t id) { lab::rec(0x00424330, self, id); return (lab::ret32() % 3u == 0u) ? nullptr : g_syc_fa70_geom; }
uint32_t __fastcall syc_fa70_V34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name, *out);
    const uint32_t r = lab::ret32();
    *out = (r % 3u == 0u) ? 0u : lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0049FA70, 141, FUN_0049fa70) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0049FA70;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&syc_fa70_D2270);
    cm.mock(0x00424330, (void*)&syc_fa70_D4330);
    cm.sites({0x0049FA90, 0x0049FACB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t scene[0x40];
    alignas(16) uint8_t geom[0x40];
    lab::MockVT svt, gvt;
    svt.set(34, (void*)&syc_fa70_V34);
    gvt.set(70, (void*)&lab::MockU32<70, uint32_t, uint32_t, uint32_t>::fn);
    g_syc_fa70_scene = scene;
    g_syc_fa70_geom = geom;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(scene, sizeof scene);
    sc.add(geom, sizeof geom);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, scene, sizeof scene);
        lab::fill(c.rng, geom, sizeof geom);
        sys.fill(c.rng);
        lab::putp(scene, 0, svt.slot);
        lab::putp(geom, 0, gvt.slot);
        if (c.rng.below(4) == 0) self[0x90] = 0;
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unused); }, [&] { return h2::impl::FUN_0049fa70(self, nullptr, unused); });
    }
}
