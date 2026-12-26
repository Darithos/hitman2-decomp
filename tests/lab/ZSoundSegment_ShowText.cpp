// Differential test: ZSoundSegment_ShowText (0x004A8350, __thiscall, no stack args, plain RET) against the original code. g_pSysInterface (0x006A8C64) is the lab's
// SysIf fixture (engine object at sys+0x98, its +0xAE0 = the resource collection, null in a quarter of the cases). Mocked: 0x00422270 (GetSceneCom -> a scene block with a mock
// vtable, slot 34 = (name, &ref): logs the name and writes a scripted ref), 0x00424330 (GeomRefToPtr: one of two geometry blocks or null), 0x004206E0 (RegisterZMsg, RET 16, naked
// pass-through: returns its entry EAX unchanged / only AX written / full random: only AX is stored by the function), 0x0042A9B0 (GetResource, RET 8: fills the 0x204-byte buffer it
// is given with a pattern, returns null or a resource block), 0x0042A790 / 0x0042A7B0 (random EAX), and slot 72 of the geometry blocks (3 stack args, RET 12, naked pass-through
// returning its entry EAX unchanged / partial / full: that value is the function's return value). Stack buffers are never logged by address. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSoundSegment_ShowText.cpp"

namespace {
alignas(16) uint8_t T4A8350_scene[0x40];
alignas(16) uint8_t T4A8350_rc[0x40];
alignas(16) uint8_t T4A8350_res[0x40];
alignas(16) uint8_t T4A8350_geom[2][0x400];
lab::MockVT T4A8350_svt, T4A8350_gvt;

uint32_t __fastcall T4A8350_M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    return (uint32_t)(uintptr_t)T4A8350_scene;
}
void __fastcall T4A8350_M34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name);
    *out = lab::ret32();
}
uint32_t __fastcall T4A8350_M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return 0u;
    return (uint32_t)(uintptr_t)T4A8350_geom[(r >> 4) & 1];
}
uint32_t __cdecl T4A8350_H4206E0(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x004206E0, ecxv, a, b, c, d);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T4A8350_M4206E0() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call T4A8350_H4206E0
        add  esp, 24
        ret  16
    }
}
uint32_t __fastcall T4A8350_M42A9B0(void* self, void*, void* name, void* buf) {
    lab::rec(0x0042A9B0, self, name);
    std::memset(buf, 0xA5, 0x204);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return 0u;
    return (uint32_t)(uintptr_t)T4A8350_res;
}
uint32_t __cdecl T4A8350_H72(uint32_t eaxIn, void* ecxv, uint32_t a0, uint32_t a1, uint32_t a2) {
    lab::rec(72, ecxv, a0, a1, a2);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T4A8350_M72() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call T4A8350_H72
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x004A8350, 309, ZSoundSegment_ShowText) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004A8350;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&T4A8350_M422270);
    cm.mock(0x00424330, (void*)&T4A8350_M424330);
    cm.mock(0x004206E0, (void*)&T4A8350_M4206E0);
    cm.mock(0x0042A9B0, (void*)&T4A8350_M42A9B0);
    cm.mock(0x0042A790, (void*)&lab::MockU32<0x0042A790>::fn);
    cm.mock(0x0042A7B0, (void*)&lab::MockU32<0x0042A7B0>::fn);
    cm.sites({0x004A8366, 0x004A8395, 0x004A83AC, 0x004A83D9, 0x004A8400, 0x004A843F, 0x004A844C, 0x004A8455});
    if (!cm.ok()) c.fail("call mock setup failed");
    T4A8350_svt.set(34, (void*)&T4A8350_M34);
    T4A8350_gvt.set(72, (void*)&T4A8350_M72);
    alignas(16) uint8_t self[0x270];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(T4A8350_scene, sizeof T4A8350_scene);
    sc.add(T4A8350_rc, sizeof T4A8350_rc);
    sc.add(T4A8350_res, sizeof T4A8350_res);
    sc.add(T4A8350_geom[0], sizeof T4A8350_geom[0]);
    sc.add(T4A8350_geom[1], sizeof T4A8350_geom[1]);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, T4A8350_scene, sizeof T4A8350_scene);
        lab::fill(c.rng, T4A8350_rc, sizeof T4A8350_rc);
        lab::fill(c.rng, T4A8350_res, sizeof T4A8350_res);
        lab::fill(c.rng, T4A8350_geom[0], sizeof T4A8350_geom[0]);
        lab::fill(c.rng, T4A8350_geom[1], sizeof T4A8350_geom[1]);
        lab::putp(T4A8350_scene, 0, T4A8350_svt.slot);
        lab::putp(T4A8350_geom[0], 0, T4A8350_gvt.slot);
        lab::putp(T4A8350_geom[1], 0, T4A8350_gvt.slot);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0xAE0, c.rng.below(4) == 0 ? nullptr : (void*)T4A8350_rc);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSoundSegment_ShowText(self, nullptr); });
    }
}
