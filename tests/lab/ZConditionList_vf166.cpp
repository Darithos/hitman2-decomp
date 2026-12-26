// Differential test: ZConditionList_vf166 (0x0046F030) against the original code (x87: float result in ST0, RET 0x10).
// Mocks (Lab v2):
//   virtual, on `this`: slot 167 (0x29C, FOUR dword stack args, float in ST0, logs d's raw bits) and slot 168 (0x2A0, two pointer args, float in ST0)
//   virtual, on `obj` : slot 34 (0x88, one pointer arg to the 12-byte vector in the callee's frame): writes 0..3 scripted floats (the zero fill must survive in the rest)
//   direct 0x005C1E00 : __fastcall-style (ECX = pos, EDX = the frame vector), RET 0, float distance in ST0: logs both vectors BY VALUE; the distance is scripted around
//                       the boundary `d + 200` (equal, one float above/below, far, NaN ...) so both outcomes of the final compare and its equal case are driven
//   0x00412F90 (sqrt, pure, `fld [esp+4] ; fsqrt ; ret 4`) runs for real on both sides.
//   slots 167 / 168 also rewrite the record's weight (+0x0C) a quarter of the time: the original re-reads it after both calls (`fmul [edi+0xc]`), so a reimplementation that reads it earlier fails.
// The record's raw0 / id filter / weight are set to hit every branch: filter 0 / equal / different, weight 0 / -0 / NaN / tiny / normal, raw0 = 40000 (d == 200 exactly), just
// above / below, negative (NaN), NaN, inf. The returned ST0 is read as a double: bit for bit at FNLAB_PC=24 and 53, within a double ulp at 64 (the extended product of the original is
// kept in 64 bits there, ours rounds to 53); rec->+0x10 is part of the byte-compared post-state at every precision. Signalling NaNs are excluded from the script (see specialF32q).
#include <float.h>
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZConditionList_vf166.cpp"

namespace {
float g_distTarget = 0.0f;                                       // d + 200 as the test computed it (a hint for the distance mock)
uint8_t* g_rec = nullptr;                                         // the record: slots 167 / 168 sometimes REWRITE its weight (+0x0C), which the original re-reads after both calls

uint32_t pickBits(lab::Rng& r) {                                  // a quiet-NaN-or-finite float for the scripted results
    const uint32_t k = r.u32() % 10u;
    switch (k) {
        case 0: return lab::specialF32q(r);
        case 1: { float f = r.f(0.0f, 2.0f); uint32_t b; std::memcpy(&b, &f, 4); return b; }
        case 2: { float f = r.f(-3.0f, 3.0f); uint32_t b; std::memcpy(&b, &f, 4); return b; }
        case 3: return 0x0DA24260u;                               // ~1e-30
        case 4: return 0x71B1D8F9u;                               // ~1.7e30
        case 5: return (r.u32() & 1u) ? 0x80000000u : 0u;         // +-0
        case 6: return (r.u32() & 1u) ? 0x3F800000u : 0xBF800000u;// +-1
        case 7: { float f = r.f(0.0f, 600.0f); uint32_t b; std::memcpy(&b, &f, 4); return b; }
        case 8: return 0x00000001u;                               // smallest denormal
        default: { uint32_t b = r.u32(); if ((b & 0x7F800000u) == 0x7F800000u) b &= 0x807FFFFFu | 0x40000000u; return b; }   // random bits, NaN/inf folded to a quiet NaN / finite
    }
}
float asF(uint32_t b) { float f; std::memcpy(&f, &b, 4); return f; }

void maybeRewriteWeight() {
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0) lab::put32(g_rec, 0x0C, pickBits(lab::g_env.ret));
}
float __fastcall M167(void* self, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(167, self, a, b, c, d);
    maybeRewriteWeight();
    return asF(pickBits(lab::g_env.ret));
}
float __fastcall M168(void* self, void*, uint32_t pos, uint32_t obj) {
    lab::rec(168, self, pos, obj);
    maybeRewriteWeight();
    return asF(pickBits(lab::g_env.ret));
}
uint32_t __fastcall M34(void* self, void*, uint32_t* p) {          // the vector sits in the caller's frame: its address is not logged
    lab::rec(34, self);
    const uint32_t n = lab::ret32() % 4u;                          // 0..3 dwords (the region available before the original's return address is 12 bytes)
    for (uint32_t k = 0; k < n; ++k) p[k] = lab::specialF32q(lab::g_env.ret);
    return lab::ret32();
}
float __fastcall DistMock(const uint32_t* a, const uint32_t* b) {
    lab::rec(0x005C1E00, nullptr, a[0], a[1], a[2], b[0], b[1], b[2]);
    const uint32_t k = lab::ret32() % 8u;
    uint32_t bits;
    std::memcpy(&bits, &g_distTarget, 4);
    switch (k) {
        case 0: return g_distTarget;                               // d + 200 == dist  (not greater)
        case 1: return asF(bits + 1u);                             // one float above/below (sign makes the direction irrelevant: both occur over the run)
        case 2: return asF(bits - 1u);
        case 3: return g_distTarget * 0.5f;
        case 4: return g_distTarget * 2.0f + 1.0f;
        case 5: return asF(pickBits(lab::g_env.ret));
        case 6: return 0.0f;
        default: return lab::retF() + 200.0f;
    }
}
} // namespace

LAB_TEST(0x0046F030, 266, ZConditionList_vf166) {
    typedef double(__thiscall * Fn)(void*, uint32_t, void*, void*, void*);          // RET 0x10; float in ST0 read as a double
    const Fn original = (Fn)0x0046F030;
    const unsigned pc = _control87(0, 0) & _MCW_PC;
    const bool pc64 = (pc == _PC_64);
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(167, (void*)&M167);
    vtSelf.set(168, (void*)&M168);
    vtObj.set(34, (void*)&M34);
    lab::CallMocks cm;
    cm.mock(0x005C1E00, (void*)&DistMock);
    cm.sites({0x0046F100});                                                         // the `call 0x005c1e00` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t selfObj[0x40], objObj[0x40], pos[0x20], rec[0x30];
    lab::Scene sc;
    sc.add(selfObj, sizeof selfObj);
    sc.add(objObj, sizeof objObj);
    sc.add(pos, sizeof pos);
    sc.add(rec, sizeof rec);
    g_rec = rec;
    long bitBad = 0;
    double worstRel = 0;
    for (int i = 0; i < 20000; ++i) {
        lab::fill(c.rng, selfObj, sizeof selfObj);
        lab::fill(c.rng, objObj, sizeof objObj);
        lab::fill(c.rng, rec, sizeof rec);
        for (int k = 0; k < 8; ++k) lab::put32(pos, 4 * k, lab::specialF32q(c.rng));
        lab::putp(selfObj, 0, vtSelf.slot);
        lab::putp(objObj, 0, vtObj.slot);
        const uint32_t id = c.rng.u32();
        // rec->+0x1C : 0 / equal to id / different non-zero
        switch (c.rng.below(4)) {
            case 0: lab::put32(rec, 0x1C, 0); break;
            case 1: case 2: lab::put32(rec, 0x1C, id); break;
            default: { uint32_t o = c.rng.u32() | 1u; if (o == id) o ^= 0x10u; lab::put32(rec, 0x1C, o); break; }
        }
        // rec->+0x0C weight
        switch (c.rng.below(7)) {
            case 0: lab::put32(rec, 0x0C, 0); break;
            case 1: lab::put32(rec, 0x0C, 0x80000000u); break;
            case 2: lab::put32(rec, 0x0C, 0x7FC00000u); break;
            case 3: lab::put32(rec, 0x0C, 0x0DA24260u); break;                      // tiny: the product underflows in float but not in extended precision
            case 4: lab::putF(rec, 0x0C, c.rng.f(0.1f, 3.0f)); break;
            case 5: lab::put32(rec, 0x0C, lab::specialF32q(c.rng)); break;
            default: lab::putF(rec, 0x0C, c.rng.f(-3.0f, 3.0f)); break;
        }
        // rec->+0x00 : raw bits fed to sqrt
        float p0;
        switch (c.rng.below(9)) {
            case 0: p0 = 40000.0f; break;                                            // d == 200 exactly
            case 1: p0 = 40000.004f; break;                                          // just above
            case 2: p0 = 39999.996f; break;                                          // just below
            case 3: p0 = -c.rng.f(0.0f, 1000.0f); break;                              // sqrt(negative) = NaN
            case 4: p0 = c.rng.f(0.0f, 45000.0f); break;
            case 5: p0 = c.rng.f(0.0f, 45000.0f); break;
            case 6: p0 = c.rng.f(0.0f, 90000.0f); break;
            case 7: p0 = 0.0f; break;
            default: { uint32_t b = lab::specialF32q(c.rng); std::memcpy(&p0, &b, 4); break; }
        }
        lab::putF(rec, 0x00, p0);
        {   // the distance mock's boundary hint: d + 200 in float
            const float d = std::sqrt(p0);
            g_distTarget = d + 200.0f;
        }
        void* const objArg = objObj;
        void* const posArg = pos;
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed,
                  [&] { return original(selfObj, id, posArg, objArg, rec); },
                  [&] { return h2::impl::ZConditionList_vf166(selfObj, nullptr, id, posArg, objArg, rec); });
        // bit-exact check of the returned ST0 (untraced re-run with the same script): the record is rewritten identically
        lab::g_env.reset(seed);
        const double o = original(selfObj, id, posArg, objArg, rec);
        lab::g_env.reset(seed);
        const double m = h2::impl::ZConditionList_vf166(selfObj, nullptr, id, posArg, objArg, rec);
        ++c.cases;
        uint64_t bo, bm;
        std::memcpy(&bo, &o, 8);
        std::memcpy(&bm, &m, 8);
        if (bo != bm && !(std::isnan(o) && std::isnan(m))) {
            const double rel = std::fabs(o - m) / (1.0 + std::fabs(o));
            if (rel > worstRel) worstRel = rel;
            if (!pc64 || rel > 1e-14) { ++bitBad; c.fail("bit-exact return (PC=%s): original=%.17g (0x%016llX) mine=%.17g (0x%016llX)", pc64 ? "64" : (pc == _PC_53 ? "53" : "24"), o, (unsigned long long)bo, m, (unsigned long long)bm); }
        }
    }
}
