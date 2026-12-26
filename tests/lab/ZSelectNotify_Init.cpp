// Differential test: ZSelectNotify_Init (0x004A1C50, __thiscall, two unused stack arguments, RET 8) against the original code. Direct callees (mocked): 0x00422270 (RET 0, site 0x004A1C5F, returns
// the scene block) and 0x004206E0 (RET 0x10, sites 0x004A1CA0 / 0x004A1CCA, random full EAX: the second result reaches EAX, only AX is stored). The scene block's slot 34 (2 stack args: the name
// string address and the out id; custom mock that writes a random id and logs the id before, not the stack address). EAX is compared in full. g_pSysInterface = lab::SysIf (read three times).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSelectNotify_Init.cpp"

namespace {
void* g_syc_1c50_scene = nullptr;
void* __fastcall syc_1c50_D2270(void*, void*) { lab::rec(0x00422270, nullptr); return g_syc_1c50_scene; }
uint32_t __fastcall syc_1c50_V34(void* self, void*, uint32_t name, uint32_t* out) { lab::rec(34, self, name, *out); *out = lab::ret32(); return lab::ret32(); }
} // namespace

LAB_TEST(0x004A1C50, 143, ZSelectNotify_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004A1C50;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&syc_1c50_D2270);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004A1C5F, 0x004A1CA0, 0x004A1CCA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t scene[0x40];
    lab::MockVT svt;
    svt.set(34, (void*)&syc_1c50_V34);
    g_syc_1c50_scene = scene;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(scene, sizeof scene);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, scene, sizeof scene);
        sys.fill(c.rng);
        lab::putp(scene, 0, svt.slot);
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1); }, [&] { return h2::impl::ZSelectNotify_Init(self, nullptr, a0, a1); });
    }
}
