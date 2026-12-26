// Differential test: ZHM2ScopeCamera_EnterKeyHoleMode (0x004F0F60, __thiscall, no stack argument, plain RET). Global fixture lab::SysIf with mock objects at [sys+0x170C] (slot 31, two args)
// and [sys+0x1704] (slots 3 / 26, three / one args). The camera geometry [this+0x6E] has slot 136 (one argument: the mock logs the four colour dwords, not the stack pointer). 0x00424330 (thiscall
// RET 4) returns, on its first call, the overlay camera (slot 141, no argument) or 0, on its second call the "HitmanGround" object, whose slot 264 is a NAKED pass-through (entry EAX = p; returns
// the entry EAX / AL = 0 / random, so the `test al,al` branch and the full EAX are compared). 0x00422270 returns the scene object (slot 34: logs the name, writes a random ref). 0x004EBB10 (RET 0),
// 0x004EB980 (RET 4).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2ScopeCamera_EnterKeyHoleMode.cpp"

namespace {
alignas(16) uint8_t skh_cam[0x20], skh_p[0x1020], skh_scene[0x20];
int skh_n = 0;
void* __fastcall skh_Ptr(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    if (skh_n++ == 0) return (lab::ret32() % 3 == 0) ? nullptr : (void*)skh_cam;
    return skh_p;
}
void* __fastcall skh_Scene(void* self, void*) { lab::rec(0x00422270, self); return skh_scene; }
uint32_t __fastcall skh_M34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name);
    *out = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall skh_M136(void* self, void*, const uint32_t* v) {
    lab::rec(136, self, v[0], v[1], v[2], v[3]);
    return lab::ret32();
}
uint32_t __cdecl skh_H264(uint32_t eaxIn, uint32_t ecxIn) {
    lab::rec(264, (void*)(uintptr_t)ecxIn, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
__declspec(naked) void skh_M264() { __asm { push ecx
                                            push eax
                                            call skh_H264
                                            add  esp, 8
                                            ret } }
}

LAB_TEST(0x004F0F60, 308, ZHM2ScopeCamera_EnterKeyHoleMode) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F0F60;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&skh_Ptr);
    cm.mock(0x00422270, (void*)&skh_Scene);
    cm.mock(0x004EBB10, (void*)&lab::MockU32<0x004EBB10>::fn);
    cm.mock(0x004EB980, (void*)&lab::MockU32<0x004EB980, uint32_t>::fn);
    cm.sites({0x004F0FC2, 0x004F0FCF, 0x004F0FF8, 0x004F1041, 0x004F1072});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtG, vtA, vtB, vtC, vtS, vtP;
    vtG.set(136, (void*)&skh_M136);
    vtA.set(31, (void*)&lab::MockU32<31, uint32_t, uint32_t>::fn);
    vtB.set(3, (void*)&lab::MockU32<3, uint32_t, uint32_t, uint32_t>::fn);
    vtB.set(26, (void*)&lab::MockU32<26, uint32_t>::fn);
    vtC.set(141, (void*)&lab::MockU32<141>::fn);
    vtS.set(34, (void*)&skh_M34);
    vtP.set(264, (void*)&skh_M264);
    alignas(16) uint8_t self[0x200], geo[0x80], oa[0x20], ob[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geo, sizeof geo);
    sc.add(oa, sizeof oa);
    sc.add(ob, sizeof ob);
    sc.add(skh_cam, sizeof skh_cam);
    sc.add(skh_p, sizeof skh_p);
    sc.add(skh_scene, sizeof skh_scene);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geo, sizeof geo);
        lab::fill(c.rng, oa, sizeof oa);
        lab::fill(c.rng, ob, sizeof ob);
        lab::fill(c.rng, skh_cam, sizeof skh_cam);
        std::memset(skh_p, 0, sizeof skh_p);
        lab::fill(c.rng, skh_p, 0x20);
        skh_p[0x1018] = (uint8_t)c.rng.u32();
        lab::fill(c.rng, skh_scene, sizeof skh_scene);
        sys.fill(c.rng);
        lab::putp(self, 0x6E, geo);
        lab::putp(geo, 0, vtG.slot);
        lab::putp(sys.blk, 0x170C, oa);
        lab::putp(oa, 0, vtA.slot);
        lab::putp(sys.blk, 0x1704, ob);
        lab::putp(ob, 0, vtB.slot);
        lab::putp(skh_cam, 0, vtC.slot);
        lab::putp(skh_scene, 0, vtS.slot);
        lab::putp(skh_p, 0, vtP.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { skh_n = 0; return original(self); },
                  [&] { skh_n = 0; return h2::impl::ZHM2ScopeCamera_EnterKeyHoleMode(self, nullptr); });
    }
}
