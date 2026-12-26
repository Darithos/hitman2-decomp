// Differential test: ZAllocMany_vf192 (0x0042C2B0) against the original code. Direct calls mocked: 0x00424320 (GeomRefToBasePtr: returns one of two mock blocks whose +0x3C flags have bit 10
// set or clear) and 0x00422910 (AddEventToUpdateLists; its result is the function's EAX on that path). __ftol (0x005A145C) is NOT mocked (both sides run the real truncating FISTP helper).
// Global fixture: 0x006A8C64 (g_pSysInterface) through tests/lab/sysif.h; the engine block (sysif+0x98) holds the float accumulator at +0xADC (driven through special values: 0.1-steps
// crossing 1.0, equal to 1.0, NaN, signalling NaN, negative ...), the system time at sysif+0x38 and the multiplier float at this+0x14 (special values give ftol results beyond int32).
// EAX is compared in full on all three exits: `~this->0x24 & 0x58` (nothing new), `(flags>>10) ^ 0xFF` (bit 10 set) and the 0x00422910 result. The x87 status word (TOP, exception flags)
// is compared after every case. Not drivable: the original's test "&this->0x18 == address of its own stack argument" (a real object never overlaps the callee's stack).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZAllocMany_vf192.cpp"

namespace {
__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }

uint32_t rndFloatBits(lab::Rng& r, int mode) {            // mode 0: accumulator-like (0..1.5), mode 1: multiplier-like (large range)
    const uint32_t k = r.below(16);
    float f;
    switch (k) {
        case 0: return 0x3F800000u;                        // 1.0
        case 1: return 0x00000000u;
        case 2: return 0x80000000u;
        case 3: return lab::specialF32(r);                 // NaN / inf / denormal ...
        case 4: return lab::specialF32q(r);
        case 5: f = 0.9f; break;
        case 6: f = 0.8999999762f; break;
        case 7: f = 0.9500000477f; break;
        default: f = mode == 0 ? r.f(-0.5f, 1.5f) : (r.coin() ? r.f(-3000.0f, 3000.0f) : r.f(-3.0e7f, 3.0e7f)); break;
    }
    uint32_t u; memcpy(&u, &f, 4); return u;
}
} // namespace

LAB_TEST(0x0042C2B0, 230, ZAllocMany_vf192) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042C2B0;
    lab::CallMocks cm;
    cm.mock(0x00424320, (void*)&lab::MockPtr<0x00424320, uint32_t>::fn);
    cm.mock(0x00422910, (void*)&lab::MockU32<0x00422910, void*, uint32_t>::fn);
    cm.sites({0x0042C2E0, 0x0042C38C});                    // 0x0042C32A (__ftol) stays real
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t base0[0x80], base1[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(base0, sizeof base0);
    sc.add(base1, sizeof base1);
    sys.declare(sc);
    lab::g_retPtrs.assign({(void*)base0, (void*)base1});
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, base0, sizeof base0);
        lab::fill(c.rng, base1, sizeof base1);
        sys.fill(c.rng);
        lab::put32(base0, 0x3C, lab::get32(base0, 0x3C) & ~0x400u);                     // bit 10 clear: continue
        lab::put32(base1, 0x3C, lab::get32(base1, 0x3C) | 0x400u);                      // bit 10 set: early exit
        lab::put32(self, 0x14, rndFloatBits(c.rng, 1));
        lab::put32(sys.engine, 0xADC, rndFloatBits(c.rng, 0));
        uint32_t f24 = lab::get32(self, 0x24);
        uint32_t mask = c.rng.u32();
        switch (c.rng.below(8)) {
            case 0: mask = 0; break;                                                    // nothing requested
            case 1: f24 |= 0x58; break;                                                 // everything already set
            case 2: f24 &= ~0x58u; mask = 0x58; break;                                  // all three new, bit 3 included
            case 3: f24 &= ~0x58u; mask = 0x50; break;                                  // new flags without bit 3 (no float code)
            case 4: f24 &= ~0x58u; mask = 0x08; break;
            default: f24 &= ~(c.rng.u32() & 0x58u); break;
        }
        lab::put32(self, 0x24, f24);
        Fnclex();
        uint32_t swO = 0, swM = 0;
        c.eq32(FpuSw() & 0x3800, 0, "x87 TOP before");
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); const uint32_t r = original(self, mask); swO = FpuSw(); return r; },
                  [&] { Fnclex(); const uint32_t r = h2::impl::ZAllocMany_vf192(self, nullptr, mask); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word after (TOP / exception flags)");
    }
    lab::g_retPtrs.clear();
}
