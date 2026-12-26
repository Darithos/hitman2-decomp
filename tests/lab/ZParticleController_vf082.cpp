// Differential test: ZParticleController_vf082 (0x004468E0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 = the helper object whose +0x14 receives the result).
// Direct calls mocked: 0x00455290 (no args), 0x005BCC30 (1 pointer arg: writes the three floats of the vector = the whole 12-byte frame; logs ECX), 0x005BBCC0 (the float's bits; it also overwrites this+8
// sometimes: the original re-reads this+8 for the next call), 0x005BBD20 (1 arg), 0x00424310 (1 arg, full EAX result). `this` has a mock vtable (slot 9 returns the object whose +8 is the ECX of 0x005BCC30).
// The vector takes special values (zeros, NaNs incl. signalling, infinities, denormals, huge) as well as moderate numbers: the float handed to 0x005BBCC0 (logged as bits), the x87 TOP field and the
// exception flags afterwards are compared; run also at FNLAB_PC=24/53/64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZParticleController_vf082.cpp"

namespace {
__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }
uint8_t* g_self = nullptr;
uint32_t __fastcall M5BCC30(void* self, void*, uint8_t* p) {
    lab::rec(0x005BCC30, self);
    for (int i = 0; i < 3; ++i) {
        const uint32_t x = lab::ret32();
        uint32_t v = x;
        if ((x & 3) == 0) v = lab::specialF32(lab::g_env.ret);
        else if ((x & 3) == 1) { const float f = (float)((int)((x >> 8) % 2000u) - 1000) * 0.37f; memcpy(&v, &f, 4); }   // moderate numbers
        lab::put32(p, 4 * i, v);
    }
    return lab::ret32();
}
uint32_t __fastcall M5BBCC0(void* self, void*, uint32_t bits) {
    lab::rec(0x005BBCC0, self, bits);
    const uint32_t x = lab::ret32();
    if (x & 4) lab::put32(g_self, 8, lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x004468E0, 127, ZParticleController_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004468E0;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t objR[0x40];
    g_self = self;
    lab::g_retPtrs.assign({(void*)objR});
    lab::CallMocks cm;
    cm.mock(0x00455290, (void*)&lab::MockU32<0x00455290>::fn);
    cm.mock(0x005BCC30, (void*)&M5BCC30);
    cm.mock(0x005BBCC0, (void*)&M5BBCC0);
    cm.mock(0x005BBD20, (void*)&lab::MockU32<0x005BBD20, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, const void*>::fn);
    cm.sites({0x004468E6, 0x004468FA, 0x0044692A, 0x00446934, 0x00446946});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfVt;
    selfVt.set(9, (void*)&lab::MockPtr<9>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objR, sizeof objR);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objR, sizeof objR);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        Fnclex();
        uint32_t swO = 0, swM = 0;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); const uint32_t r = original(self); swO = FpuSw(); return r; },
                  [&] { Fnclex(); const uint32_t r = h2::impl::ZParticleController_vf082(self, nullptr); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word after (TOP / exception flags)");
    }
    lab::g_retPtrs.clear();
    g_self = nullptr;
}
