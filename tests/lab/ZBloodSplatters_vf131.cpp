// Differential test: ZBloodSplatters_vf131 (0x0044DBE0) against the original code. x87 function: the first exits carry the x87 status word in EAX, so the x87 flags are cleared (fnclex, from a
// non-lambda helper) before both calls and the full EAX is compared; run it at FNLAB_PC=24, 53 and 64. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine object's byte
// +0xB9C is the first exit) whose +0x18A0 holds a manager `mgr` with a `holder` at +0x18 (vtable slot 51 = a mock returning a small count 0..4, slot 18 = a 4-arg mock).
// The floats the branches test (a = this+0xD8+idx*4 against the .rdata constant 0x0063BD34) are driven to equal / one ulp either side / NaN patterns / random values.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZBloodSplatters_vf131.cpp"

namespace {
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }     // inline asm is not allowed inside a lambda
uint32_t __fastcall MockCount(void* self, void*, uint32_t a) {      // vtable slot 51 of the holder: a small count (0..4) as full EAX
    lab::rec(51, self, a);
    return lab::ret32() % 5;
}
}

LAB_TEST(0x0044DBE0, 249, ZBloodSplatters_vf131) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0044DBE0;
    alignas(16) static uint8_t self[0x6400];
    alignas(16) uint8_t ids[0x20];
    alignas(16) uint8_t objArr[0x20];
    alignas(16) uint8_t objs[8][0x50];
    alignas(16) uint8_t mgr[0x40];
    alignas(16) uint8_t holder[0x40];
    lab::MockVT holderVt;
    holderVt.set(51, (void*)&MockCount);
    holderVt.set(18, (void*)&lab::MockU32<18, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    const uint32_t k0bits = lab::get32((const void*)0x0063BD34, 0);
    float k0; memcpy(&k0, &k0bits, 4);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ids, sizeof ids);
    sc.add(objArr, sizeof objArr);
    for (auto& o : objs) sc.add(o, sizeof o);
    sc.add(mgr, sizeof mgr);
    sc.add(holder, sizeof holder);
    sys.declare(sc);
    memset(self, 0, sizeof self);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, 0x1000);                                // header, the 0xD8 table and the 0x388.. record area (idx <= 3 -> up to 0x388+0x900+0x60)
        lab::fill(c.rng, self + 0x6380, 0x80);                         // the float at 0x6388 (the 0x1000..0x6380 gap is never touched)
        lab::fill(c.rng, ids, sizeof ids);
        lab::fill(c.rng, objArr, sizeof objArr);
        for (auto& o : objs) lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, holder, sizeof holder);
        sys.fill(c.rng);
        lab::putp(mgr, 0x18, holder);
        lab::putp(holder, 0, holderVt.slot);
        lab::putp(sys.blk, 0x18A0, mgr);
        lab::putp(self, 0x4C, ids);
        lab::putp(self, 0x40, objArr);
        for (int k = 0; k < 8; ++k) lab::putp(objArr, 4 * k, objs[k]);
        if (c.rng.below(5) == 0) sys.engine[0xB9C] = (uint8_t)(1 + c.rng.below(255));          // exit 1 (AL != 0)
        else                      sys.engine[0xB9C] = 0;
        const uint32_t idx = c.rng.below(4);
        float a;
        switch (c.rng.below(7)) {
            case 0: a = k0; break;                                                              // equal -> exit 2
            case 1: a = std::nextafterf(k0, 1e30f); break;                                      // one ulp above -> continue
            case 2: a = std::nextafterf(k0, -1e30f); break;                                     // one ulp below -> exit 2
            case 3: { const uint32_t v = lab::specialF32q(c.rng); memcpy(&a, &v, 4); break; }   // NaN / inf / denormal / +-0 patterns (quiet NaNs only)
            case 4: a = c.rng.f(0.001f, 100.0f); break;
            case 5: a = c.rng.f(-100.0f, 100.0f); break;
            default: { const uint32_t v = c.rng.u32(); memcpy(&a, &v, 4); break; }              // raw random bits (may be a signalling NaN: FLD quiets it)
        }
        lab::putF(self, 0xD8 + 4 * idx, a);
        if (c.rng.below(8) == 0) { const uint32_t v = lab::specialF32(c.rng); lab::put32(self, 0x6388, v); }    // b: sometimes a special value, else random bytes
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); return original(self, idx); }, [&] { clearX87Flags(); return h2::impl::ZBloodSplatters_vf131(self, nullptr, idx); });
    }
}
