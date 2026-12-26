// Differential test: ZSHAPE_vf138 (0x00451BC0, RET 8, x87). Lab v2: four direct calls of 0x005C1ED0 (__fastcall-like: ECX = dest, EDX = source vec3, one stack arg, RET 4) are mocked and the virtual call vf132
// (slot 132: this-call with (t, pointer to the caller's t slot), which the mock overwrites with a scripted float) too. Run at FNLAB_PC=24, 53 and 64.
// EAX at the RET is the address of a dead stack temporary (different frames in the original and in mine): not compared (mask 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSHAPE_vf138.cpp"

namespace {
uint32_t Hash138(const void* p, int n) {
    uint32_t h = 2166136261u;
    for (int i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    return h;
}
alignas(16) uint8_t g_ctl138[0x40];
uint32_t __fastcall M5C1ED0_138(void* dst, const void* src, uint32_t arg) {
    lab::rec(0x005C1ED0u, nullptr, arg, Hash138(src, 12));
    for (int i = 0; i < 3; ++i) { const uint32_t f = lab::specialF32q(lab::g_env.ret); memcpy(static_cast<uint8_t*>(dst) + 4 * i, &f, 4); }
    return lab::ret32();
}
// vf132: (t, float* slot) -> pointer to the 12 control dwords; overwrites *slot with a scripted float (or leaves it).
uint32_t __fastcall MVf132(void* self, void*, uint32_t t, uint32_t* slot) {
    const uint32_t mode = lab::ret32();
    uint32_t nv = (mode & 3) == 0 ? t : ((mode & 3) == 1 ? lab::specialF32q(lab::g_env.ret) : (uint32_t)0x3F000000u + ((lab::ret32() & 0xFFFFF) << 3));
    if ((nv & 0x7F800000u) == 0x7F800000u && (nv & 0x007FFFFFu)) nv |= 0x00400000u;
    *slot = nv;
    lab::rec(132, self, t, nv);
    return (uint32_t)(uintptr_t)g_ctl138;
}
unsigned FpuTop138() { uint16_t sw; __asm { fnstsw sw } return (sw >> 11) & 7; }
void ClearFpu138() { __asm { fnclex } }
}

LAB_TEST(0x00451BC0, 450, ZSHAPE_vf138) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00451BC0;
    lab::CallMocks cm;
    cm.mock(0x005C1ED0, (void*)&M5C1ED0_138);
    cm.sites({0x00451C78, 0x00451CC1, 0x00451D0A, 0x00451D4D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(132, (void*)&MVf132);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t out[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    sc.add(g_ctl138, sizeof g_ctl138);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(self, 0, vt.slot);
        const bool chaos = c.rng.below(4) == 0;
        for (int k = 0; k < 16; ++k) {
            if (chaos) lab::put32(g_ctl138, 4 * k, lab::specialF32q(c.rng));
            else lab::putF(g_ctl138, 4 * k, c.rng.f(-20.0f, 20.0f));
        }
        uint32_t t = chaos ? lab::specialF32q(c.rng) : 0;
        if (!chaos) { float f = c.rng.f(-0.5f, 1.5f); memcpy(&t, &f, 4); }
        for (int k = 0; k < 3; ++k) { if (chaos) lab::put32(out, 4 * k, lab::specialF32q(c.rng)); }
        lab::Both(c, sc, c.rng.u32(),
                  [&] { ClearFpu138(); const unsigned t0 = FpuTop138(); const uint32_t r = original(self, out, t); if (FpuTop138() != t0) c.fail("original changed the FPU stack"); return r; },
                  [&] { ClearFpu138(); const unsigned t0 = FpuTop138(); const uint32_t r = h2::impl::ZSHAPE_vf138(self, nullptr, reinterpret_cast<uint32_t*>(out), t); if (FpuTop138() != t0) c.fail("mine changed the FPU stack"); return r; },
                  0u);
    }
}
