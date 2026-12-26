// Differential test: ZMarkTextureObjGroup_Init (0x0049B960) against the original code. __thiscall, RET 8 (two arguments the function never reads). Global fixture g_pSysInterface (0x006A8C64,
// lab::SysIf; the engine object is sys.engine at sys+0x98). Direct callees mocked at their sites: 0x00422270 (0x0049B970, plain RET, returns the scene object: a mock block of this test),
// 0x00424310 (0x0049B98B, ONE stack argument = this+0x6E). The scene object's vtable slot 24 (byte offset 0x60) is a NAKED pass-through mock (3 stack arguments, RET 12) that sometimes
// returns its ENTRY EAX unchanged (= the result of 0x00424310) or only AL replaced, so a missing preload fails the full-EAX compare. The arguments of the virtual call are logged.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZMarkTextureObjGroup_Init.cpp"

namespace {
uint8_t* g_zmtog_scene = nullptr;
uint32_t __fastcall ZMTOG_M422270(void* ecxv, void*) {
    lab::rec(0x00422270, ecxv);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_zmtog_scene));
}
uint32_t __cdecl ZMTOG_H(void* ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(24, ecxv, a, b, c);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void ZMTOG_M() {          // __thiscall virtual, 3 stack arguments, RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call ZMTOG_H
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x0049B960, 65, ZMarkTextureObjGroup_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0049B960;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&ZMTOG_M422270);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x0049B970, 0x0049B98B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t scene[0x100];
    g_zmtog_scene = scene;
    lab::MockVT vtScene;
    vtScene.set(24, (void*)&ZMTOG_M);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(scene, sizeof scene);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, scene, sizeof scene);
        sys.fill(c.rng);
        lab::putp(scene, 0, vtScene.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZMarkTextureObjGroup_Init(self, nullptr, a1, a2); });
    }
}
