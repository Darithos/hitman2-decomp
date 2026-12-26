// Differential test: ZBloodStains_vf131 (0x0044DF90) against the original code. x87 function: the first exits carry the x87 status word in EAX (and `eng` in the upper bits), so the x87 flags
// are cleared (fnclex, from a non-lambda helper) before both calls and the full EAX is compared; run it at FNLAB_PC=24, 53 and 64. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf;
// the engine object's byte +0xB9C is the first exit, the float at sys+0x40 is subtracted) whose +0x18A0 holds a manager `mgr` with a `holder` at +0x18 (vtable slot 51 = a mock returning a small
// count 0..4, slot 18 = a 4-arg mock). The floats the branches test (the lifetime at this+0x627C+idx*4 against 0x0063B628; every record float against 0x0063B7F0) are driven to equal /
// one ulp either side / NaN patterns / random values.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZBloodStains_vf131.cpp"

namespace {
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }     // inline asm is not allowed inside a lambda
uint32_t __fastcall MockCount(void* self, void*, uint32_t a) {      // vtable slot 51 of the holder: a small count (0..4) as full EAX
    lab::rec(51, self, a);
    return lab::ret32() % 5;
}
float pickFloat(lab::Rng& r, float k) {                             // a float around the constant k that the original compares with
    float a;
    switch (r.below(7)) {
        case 0: a = k; break;
        case 1: a = std::nextafterf(k, 1e30f); break;
        case 2: a = std::nextafterf(k, -1e30f); break;
        case 3: { const uint32_t v = lab::specialF32q(r); memcpy(&a, &v, 4); break; }
        case 4: a = r.f(0.001f, 100.0f); break;
        case 5: a = r.f(-100.0f, 100.0f); break;
        default: { const uint32_t v = r.u32(); memcpy(&a, &v, 4); break; }   // raw random bits (may be a signalling NaN)
    }
    return a;
}
}

LAB_TEST(0x0044DF90, 272, ZBloodStains_vf131) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0044DF90;
    alignas(16) static uint8_t self[0x6400];
    alignas(16) uint8_t ids[0x20];
    alignas(16) uint8_t objArr[0x20];
    alignas(16) uint8_t objs[8][0x50];
    alignas(16) uint8_t mgr[0x40];
    alignas(16) uint8_t holder[0x40];
    lab::MockVT holderVt;
    holderVt.set(51, (void*)&MockCount);
    holderVt.set(18, (void*)&lab::MockU32<18, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    const uint32_t k0bits = lab::get32((const void*)0x0063B628, 0);
    float k0; memcpy(&k0, &k0bits, 4);
    const uint32_t k2bits = lab::get32((const void*)0x0063B7F0, 0);
    float k2; memcpy(&k2, &k2bits, 4);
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
        lab::fill(c.rng, self, 0x1000);                                // header and the 0x27C.. record area (idx <= 3, n <= 4 -> up to 0x27C+0x900+0x60)
        lab::fill(c.rng, self + 0x6200, 0x200);                        // the lifetime table at 0x627C and the scale float at 0x62FC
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
        if (c.rng.below(5) == 0) sys.engine[0xB9C] = (uint8_t)(1 + c.rng.below(255));          // exit 1 (DL != 0)
        else                      sys.engine[0xB9C] = 0;
        const uint32_t idx = c.rng.below(4);
        lab::putF(self, 0x627C + 4 * idx, pickFloat(c.rng, k0));
        for (int r = 0; r < 4; ++r)
            for (int j = 0; j < 6; ++j)
                if (c.rng.below(4) != 0) lab::putF(self, 0x27C + idx * 0x300 + r * 0x18 + j * 4, pickFloat(c.rng, k2));
        if (c.rng.below(4) == 0) { const uint32_t v = lab::specialF32q(c.rng); lab::put32(sys.blk, 0x40, v); }   // frame time: sometimes a special value, else random bytes
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); return original(self, idx); }, [&] { clearX87Flags(); return h2::impl::ZBloodStains_vf131(self, nullptr, idx); });
    }
}
