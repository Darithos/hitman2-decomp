// Differential test: ZConditionList_vf083 (0x0046B430) against the original code. Lab v2 + global fixture: 0x006A8C64 (g_pSysInterface, sysif.h). The direct calls 0x0043E670,
// 0x00422270 (GetSceneCom: returns a mock scene object) and 0x00424330 are mocked; virtual slot 34 of the scene object writes the caller's one-dword local through a pointer.
// The result of 0x00424330 reaches EAX and is stored at this+0x42 (checked through the post-state of `self`).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_vf083.cpp"

namespace {
void* g_sceneCom = nullptr;
void* __fastcall MGetSceneCom(void* self, void*) { lab::rec(0x00422270, self); return g_sceneCom; }
uint32_t __fastcall M34(void* self, void*, const void* name, uint32_t* out) {   // __thiscall, 2 stack args (RET 8)
    lab::rec(34, self, name, *out);                                // the original initialises the local to 0 before the call
    if (lab::ret32() & 1) *out = lab::ret32();                     // about half of the time the callee fills the local in
    return lab::ret32();
}
}

LAB_TEST(0x0046B430, 80, ZConditionList_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046B430;
    lab::CallMocks cm;
    cm.mock(0x0043E670, (void*)&lab::MockU32<0x0043E670>::fn);
    cm.mock(0x00422270, (void*)&MGetSceneCom);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0046B434, 0x0046B444, 0x0046B475});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t scene[0x40];
    lab::MockVT vtScene;
    vtScene.set(34, (void*)&M34);
    g_sceneCom = scene;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(scene, sizeof scene);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, scene, sizeof scene);
        lab::putp(scene, 0, vtScene.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZConditionList_vf083(self, nullptr); });
    }
}
