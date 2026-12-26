// Differential test: ZGEOM_vf098 (0x0043ED50) against the original code (x87: float result in ST0).
//   slot 34 (0x88)  fills a position vector through a pointer to a stack local. The original zeroes both 12-byte vectors first and keeps them in one 28-byte frame:
//                   vecB at E-0x18, vecA at E-0xC, so the call that is given &vecB may run 24 bytes up to the return address (clobbering vecA).
//                   `this` and `other` get DIFFERENT vtables: this-side mock writes 0..3 dwords (the zero fill must survive in the rest),
//                   other-side mock writes 0..6 dwords (more than 3 clobbers vecA).
//   0x005C1E00      __fastcall-style (ECX = &vecA, EDX = &vecB), RET 0, float distance in ST0: the mock logs both vectors BY VALUE and returns a scripted float.
// The result is compared with the lab's relative tolerance (Both) and then bit for bit (same x87 operations, so any precision control gives the same bits).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf098.cpp"

namespace {
void __fastcall PosThis(void* self, void*, uint32_t* p) {
    lab::rec(34, self);
    const uint32_t n = lab::ret32() % 4;
    for (uint32_t k = 0; k < n; ++k) p[k] = lab::specialF32(lab::g_env.ret);
}
void __fastcall PosOther(void* self, void*, uint32_t* p) {
    lab::rec(34, self);
    const uint32_t n = lab::ret32() % 7;                                          // up to 6 dwords: the whole frame region above &vecB
    for (uint32_t k = 0; k < n; ++k) p[k] = lab::specialF32(lab::g_env.ret);
}
float __fastcall DistMock(const uint32_t* a, const uint32_t* b) {
    lab::rec(0x005C1E00, nullptr, a[0], a[1], a[2], b[0], b[1], b[2]);
    return lab::retF();
}
} // namespace

LAB_TEST(0x0043ED50, 140, ZGEOM_vf098) {
    typedef float(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0043ED50;
    lab::MockVT vtA, vtB;
    vtA.set(34, (void*)&PosThis);
    vtB.set(34, (void*)&PosOther);
    lab::CallMocks cm;
    cm.mock(0x005C1E00, (void*)&DistMock);
    cm.sites({0x0043EDC5});                                                       // the `call 0x005c1e00` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t thisObj[0x40], thisNode[0x80], otherObj[0x40], otherNode[0x80];
    lab::Scene sc;
    sc.add(thisObj, sizeof thisObj);
    sc.add(thisNode, sizeof thisNode);
    sc.add(otherObj, sizeof otherObj);
    sc.add(otherNode, sizeof otherNode);
    long bitBad = 0;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, thisObj, sizeof thisObj);
        lab::fill(c.rng, thisNode, sizeof thisNode);
        lab::fill(c.rng, otherObj, sizeof otherObj);
        lab::fill(c.rng, otherNode, sizeof otherNode);
        lab::putp(thisObj, 0, vtA.slot);
        lab::putp(otherObj, 0, vtB.slot);
        lab::putp(thisObj, 8, thisNode);
        lab::putp(otherObj, 8, otherNode);
        lab::put32(thisNode, 0x4C, lab::specialF32(c.rng));
        lab::put32(otherNode, 0x4C, lab::specialF32(c.rng));
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(thisObj, otherObj); }, [&] { return h2::impl::ZGEOM_vf098(thisObj, nullptr, otherObj); });
        // bit-exact check (untraced): same mock script, both results stored as floats
        lab::g_env.reset(seed);
        const float fo = original(thisObj, otherObj);
        lab::g_env.reset(seed);
        const float fm = h2::impl::ZGEOM_vf098(thisObj, nullptr, otherObj);
        uint32_t bo, bm;
        std::memcpy(&bo, &fo, 4);
        std::memcpy(&bm, &fm, 4);
        const bool bothNan = std::isnan(fo) && std::isnan(fm);
        ++c.cases;
        if (bo != bm && !bothNan) { ++bitBad; c.fail("bit-exact return: original=0x%08X mine=0x%08X", bo, bm); }
    }
}
