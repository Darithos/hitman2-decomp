// Differential test: ZTRACKLNKHM2_vf446 (0x0050D2D0, plain RET, x87 FCHS). Lab v2 + global fixture g_pSysInterface (SysIf: the engine object at sys+0x98 is the `this` of the first two direct calls).
//   Mocked direct calls: 0x00422270 (returns the scene object), 0x00424330 (returns 0 or the object), 0x005BCC50 (writes a scripted vec3 into the caller's frame), 0x00503A80 (NAKED: returns the
//   EAX it was called with, like the real FPU-only callee; logs ecx and the three stack args). Virtual mocks: scene.vf34 (fills the whole 16-byte frame region), obj.vf34, P.vf36, P.vf91 (random full
//   EAX with AL zero about half of the time). The full EAX is compared (partial-EAX paths: r with AL replaced by this[0x72] / this[0x73], then the pass-through of the 0x503A80 thunk).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf446.cpp"

namespace {
uint32_t Hash446(const void* p, int n) {
    uint32_t h = 2166136261u;
    for (int i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    return h;
}
alignas(16) uint8_t g_scene446[0x40];
alignas(16) uint8_t g_obj446[0x1300];
alignas(16) uint8_t g_obj8_446[0x80];
alignas(16) uint8_t g_tgt446[0x80];
alignas(16) uint8_t g_P446[0x40];

uint32_t __fastcall M422270(void* self, void*) { lab::rec(0x00422270u, self); return (uint32_t)(uintptr_t)g_scene446; }
uint32_t __fastcall M424330(void* self, void*, uint32_t a) { lab::rec(0x00424330u, self, a); const uint32_t r = lab::ret32(); return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_obj446; }
uint32_t __fastcall M5BCC50(void* self, void*, uint32_t* v) {
    lab::rec(0x005BCC50u, self);
    for (int i = 0; i < 3; ++i) v[i] = lab::specialF32(lab::g_env.ret);
    return lab::ret32();
}
uint32_t __fastcall MScene34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name);
    for (int i = 0; i < 4; ++i) out[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall MObj34(void* self, void*, const uint32_t* v) { lab::rec(34, self, Hash446(v, 12)); return lab::ret32(); }
uint32_t __fastcall MP36(void* self, void*, const uint32_t* v) { lab::rec(36, self, Hash446(v, 12)); return lab::ret32(); }
uint32_t __fastcall MP91(void* self, void*, const uint32_t* v, uint32_t f) {
    lab::rec(91, self, Hash446(v, 12), f);
    uint32_t r = lab::ret32();
    if (r & 0x100) r &= 0xFFFFFF00u;
    return r;
}
uint32_t __cdecl H503A80(void* self, uint32_t a, uint32_t b, uint32_t c) { lab::rec(0x00503A80u, self, a, b, c); return 0; }
// __thiscall RET 12; returns its entry EAX unchanged
__declspec(naked) void M503A80() {
    __asm {
        push eax
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        call H503A80
        add  esp, 16
        pop  eax
        ret  12
    }
}
unsigned FpuTop446() { uint16_t sw; __asm { fnstsw sw } return (sw >> 11) & 7; }
}

LAB_TEST(0x0050D2D0, 244, ZTRACKLNKHM2_vf446) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0050D2D0;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005BCC50, (void*)&M5BCC50);
    cm.mock(0x00503A80, (void*)&M503A80);
    cm.sites({0x0050D2E2, 0x0050D313, 0x0050D32A, 0x0050D3B5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtScene, vtObj, vtP;
    vtScene.set(34, (void*)&MScene34);
    vtObj.set(34, (void*)&MObj34);
    vtP.set(36, (void*)&MP36);
    vtP.set(91, (void*)&MP91);
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_scene446, sizeof g_scene446);
    sc.add(g_obj446, sizeof g_obj446);
    sc.add(g_obj8_446, sizeof g_obj8_446);
    sc.add(g_tgt446, sizeof g_tgt446);
    sc.add(g_P446, sizeof g_P446);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_scene446, sizeof g_scene446);
        lab::fill(c.rng, g_obj446, sizeof g_obj446);
        lab::fill(c.rng, g_obj8_446, sizeof g_obj8_446);
        lab::fill(c.rng, g_tgt446, sizeof g_tgt446);
        lab::fill(c.rng, g_P446, sizeof g_P446);
        sys.fill(c.rng);
        lab::putp(g_scene446, 0, vtScene.slot);
        lab::putp(g_obj446, 0, vtObj.slot);
        lab::putp(g_obj446, 8, g_obj8_446);
        lab::putp(g_obj446, 0x125F, g_tgt446);
        lab::putp(g_P446, 0, vtP.slot);
        lab::putp(self, 0x6E, g_P446);
        const uint32_t b = c.rng.below(5);
        self[0x72] = (b == 0 || b == 1) ? 0 : (b == 2 ? 1 : (uint8_t)c.rng.u32());
        self[0x73] = (b == 0 || b == 2) ? 0 : (b == 3 ? 1 : (uint8_t)c.rng.u32());
        for (int k = 0; k < 3; ++k) lab::put32(self, 0x74 + 4 * k, lab::specialF32(c.rng));
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const unsigned t0 = FpuTop446(); const uint32_t r = original(self); if (FpuTop446() != t0) c.fail("original changed the FPU stack"); return r; },
                  [&] { const unsigned t0 = FpuTop446(); const uint32_t r = h2::impl::ZTRACKLNKHM2_vf446(self, nullptr); if (FpuTop446() != t0) c.fail("mine changed the FPU stack"); return r; });
    }
}
