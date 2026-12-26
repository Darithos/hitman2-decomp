// Differential test: ConstrainedParticleSystem::ComputeDistances (0x004DFA40) against the original code. Lab v2 + global fixture g_pSysInterface (sysif.h); every callee is mocked:
//   0x004DF0C0 (vector update, 1 stack arg: scribbles the 12-byte vector at ECX and sometimes CHANGES the particle count [this+0x2C] (signed, also to <= 0) and [this+0x0F] behind the loop),
//   0x004E0C80 (distance, 2 stack args, returns a FLOAT in ST0: random / special floats incl. zeros, denormals, huge, infinities, quiet NaNs; it sometimes switches [this+0x17] to a second table),
//   0x004DF160 (table entry writer, 3 stack args: does what the real one does, {[ecx]=a, [ecx+4]=b, [ecx+8]=bits}, so the post-state shows the table entries), 0x004E0300 (result = EAX of the
//   function: random full dword), and slot 73 of the system interface (float config value: 0.5 exactly, just below/above, NaN, infinities, random).
//   The function multiplies the distances by .rdata constants with FMUL and stores them with FSTP; run it at FNLAB_PC=24 / 53 / 64 too. The fields at +0x0F / +0x13 / +0x17 / +0x2C are odd-offset dwords.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ConstrainedParticleSystem_ComputeDistances.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_tab2 = nullptr;
uint32_t __fastcall M4DF0C0(void* self, void*, uint32_t a) {
    lab::rec(0x004DF0C0u, self, a);
    for (int k = 0; k < 3; ++k) lab::put32(self, 4 * k, lab::ret32());
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::put32(g_self, 0x2C, (r >> 8) % 10u - 1u);        // new count in -1..8
    if ((r & 7) == 1) lab::put32(g_self, 0x0F, lab::ret32());
    return lab::ret32();
}
float __fastcall M4E0C80(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x004E0C80u, self, a, b);
    const uint32_t r = lab::ret32();
    if ((r & 15) == 0) lab::putp(g_self, 0x17, g_tab2);                       // [this+0x17] switched to the other table
    const uint32_t bits = lab::specialF32q(lab::g_env.ret);
    float f;
    memcpy(&f, &bits, 4);
    return f;
}
uint32_t __fastcall M4DF160(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x004DF160u, self, a, b, d);
    lab::put32(self, 0, a);
    lab::put32(self, 4, b);
    lab::put32(self, 8, d);
    return lab::ret32();
}
float __fastcall M73(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(73u, self, a, b);
    static const uint32_t k[] = {0x3F000000u, 0x3EFFFFFFu, 0x3F000001u, 0x7FC00000u, 0xFF800000u, 0x7F800000u, 0x00000000u, 0x3F800000u, 0xBF000000u};
    const uint32_t r = lab::ret32();
    uint32_t bits = (r & 3) == 0 ? lab::ret32() : k[(r >> 4) % (sizeof k / sizeof k[0])];
    if ((bits & 0x7F800000u) == 0x7F800000u && (bits & 0x007FFFFFu) != 0) bits |= 0x00400000u;     // no signalling NaN through the float return
    float f;
    memcpy(&f, &bits, 4);
    return f;
}
} // namespace

LAB_TEST(0x004DFA40, 474, ConstrainedParticleSystem_ComputeDistances) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004DFA40;
    lab::CallMocks cm;
    cm.mock(0x004DF0C0, (void*)&M4DF0C0);
    cm.mock(0x004E0C80, (void*)&M4E0C80);
    cm.mock(0x004DF160, (void*)&M4DF160);
    cm.mock(0x004E0300, (void*)&lab::MockU32<0x004E0300, uint32_t>::fn);
    cm.sites({0x004DFA58, 0x004DFA6E, 0x004DFA89, 0x004DFA99, 0x004DFAA4, 0x004DFAC2, 0x004DFAD2, 0x004DFADD, 0x004DFAF5, 0x004DFB05, 0x004DFB10, 0x004DFB2E, 0x004DFB3E, 0x004DFB49,
              0x004DFB61, 0x004DFB71, 0x004DFB8F, 0x004DFBA2, 0x004DFBD2, 0x004DFBEB, 0x004DFC07, 0x004DFC10});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) static uint8_t self[0x40], vecs[0x100], tab1[0xB0], tab2[0xB0];
    lab::SysIf sys;
    sys.vt.set(73, (void*)&M73);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(vecs, sizeof vecs);
    sc.add(tab1, sizeof tab1);
    sc.add(tab2, sizeof tab2);
    sys.declare(sc);
    g_self = self;
    g_tab2 = tab2;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, vecs, sizeof vecs);
        lab::fill(c.rng, tab1, sizeof tab1);
        lab::fill(c.rng, tab2, sizeof tab2);
        sys.fill(c.rng);
        lab::putp(self, 0x13, vecs);
        lab::putp(self, 0x17, tab1);
        uint32_t n;
        switch (c.rng.below(8)) {
            case 0: n = 0; break;
            case 1: n = 1; break;
            case 2: n = (uint32_t)-1; break;
            case 3: n = 0x80000000u; break;
            case 4: n = 8; break;
            default: n = c.rng.below(9); break;
        }
        lab::put32(self, 0x2C, n);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ConstrainedParticleSystem_ComputeDistances(self, nullptr); });
    }
}
