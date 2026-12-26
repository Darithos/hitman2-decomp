// Differential test: ZLightOverlay_vf055 (0x0047B150) against the original code (called through lab::EaxThunk; the a4[2] < 5.0 exit returns entry EAX bits 16..31 + the
// x87 status word, so FNCLEX runs before both sides). g_pSysInterface: lab::SysIf with blk+0x18A0 -> a block whose +0x1C is the collision object (slot 12: 8 args, logs the
// bytes behind its three pointers, AL 0/1 + junk). Direct callees mocked: 0x0047B080 (RET 8; the intensity, 0 sometimes), 0x005C2BE0 (writes the 3x3 identity like the real
// one), 0x005C36B0 (__fastcall(ECX vec, EDX angles): logs both, writes 12 scripted float bytes into the vector), 0x005C3B40 (RET 4: logs the float arg + the 8 bytes, writes
// 8 scripted float bytes). The real __ftol runs. a2: vf152 / vf153 / vf34 / vf35 log the bytes they get and write scripted floats into their out buffers; this->vf34 the same;
// a1->vf97 logs all six arguments (buffers by value). Sprite objects at this+0x70.. with sub-objects at +4 receive the stores. Branch drivers: a4[2] below / equal /
// above 5.0 / NaN, a4[2] vs a2->0x64, e[2] = +0 / -0 / non-zero / NaN per sprite, hit counts 0..8, intensities (incl. 0 and negative).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZLightOverlay_vf055.cpp"

namespace {
alignas(16) uint8_t g_collHolder[0x40], g_coll[0x40], g_spr[6][0x20], g_sub[6][0x20];

uint32_t RandF() { const float f = (float)((int32_t)lab::ret32() % 200000) / 1000.0f; uint32_t u; memcpy(&u, &f, 4); return u; }
void LogB(const void* p, uint32_t n) { for (uint32_t i = 0; i < n; i += 4) { uint32_t v; memcpy(&v, (const uint8_t*)p + i, 4); lab::g_env.log.push_back(v); } }
void WriteF(void* p, uint32_t n) { for (uint32_t i = 0; i < n; i += 4) { const uint32_t u = RandF(); memcpy((uint8_t*)p + i, &u, 4); } }

uint32_t __fastcall M47B080(void* self, void*, void* a2, void* a4) {
    lab::rec(0x0047B080, self, a2, a4);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) return 0u;
    if ((r & 7) == 1) return lab::ret32();
    return (r >> 8) & 0x1FF;
}
uint32_t __fastcall M5C2BE0(uint8_t* m, void*) {
    lab::rec(0x005C2BE0, nullptr);
    static const uint32_t id[9] = {0, 0, 0x3F800000u, 0, 0x3F800000u, 0, 0x3F800000u, 0, 0};
    memcpy(m, id, 36);
    return 0;
}
void __fastcall M5C36B0(uint8_t* v, uint8_t* ang) { lab::rec(0x005C36B0, nullptr); LogB(v, 12); LogB(ang, 12); WriteF(v, 12); }
uint32_t __fastcall M5C3B40(uint8_t* v, void*, uint32_t s) { lab::rec(0x005C3B40, nullptr, s); LogB(v, 8); WriteF(v, 8); return lab::ret32(); }
uint32_t __fastcall M152(void* self, void*, uint8_t* out, void* a4) { lab::rec(152, self, a4); WriteF(out, 0x14); return lab::ret32(); }
uint32_t __fastcall M153(void* self, void*, uint8_t* out, uint8_t* in) { lab::rec(153, self); LogB(in, 12); LogB(out, 12); WriteF(out, 12); return lab::ret32(); }
uint32_t __fastcall M34(void* self, void*, uint8_t* out) { lab::rec(34, self); LogB(out, 12); WriteF(out, 12); return lab::ret32(); }
uint32_t __fastcall M35(void* self, void*, uint8_t* v) { lab::rec(35, self); LogB(v, 12); WriteF(v, 12); return lab::ret32(); }
uint32_t __fastcall MColl(void* self, void*, uint8_t* p0, uint32_t a, uint8_t* p2, uint8_t* p3, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
    lab::rec(12, self, a, b, c, d, e);
    LogB(p0, 4); LogB(p2, 12); LogB(p3, 12);
    return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() & 1u);
}
uint32_t __fastcall M97(void* self, void*, uint32_t e0, uint8_t* m, uint8_t* p, uint8_t* q, uint32_t k, void* o) {
    lab::rec(97, self, e0, k, o);
    LogB(m, 36); LogB(p, 12); LogB(q, 12);
    return lab::ret32();
}
void Clex() { __asm fnclex }
void FillFloats(lab::Rng& r, uint8_t* p, size_t n) {
    for (size_t o = 0; o + 4 <= n; o += 4) {
        float f = (float)((int32_t)r.u32() % 200000) / 1000.0f;
        if (r.below(20) == 0) { const uint32_t u = lab::specialF32q(r); memcpy(p + o, &u, 4); continue; }
        memcpy(p + o, &f, 4);
    }
}
} // namespace

LAB_TEST(0x0047B150, 885, ZLightOverlay_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*, uint32_t, const float*);
    lab::EaxThunk th(0x0047B150);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0047B080, (void*)&M47B080);
    cm.mock(0x005C2BE0, (void*)&M5C2BE0);
    cm.mock(0x005C36B0, (void*)&M5C36B0);
    cm.mock(0x005C3B40, (void*)&M5C3B40);
    cm.sites({0x0047B17F, 0x0047B19A, 0x0047B386, 0x0047B455});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vSelf, vA1, vA2, vColl;
    vSelf.set(34, (void*)&M34);
    vA2.set(152, (void*)&M152);
    vA2.set(153, (void*)&M153);
    vA2.set(34, (void*)&M34);
    vA2.set(35, (void*)&M35);
    vA1.set(97, (void*)&M97);
    vColl.set(12, (void*)&MColl);
    alignas(16) uint8_t self[0x90], a1[0x40], a2[0x80], a4[0x10];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    sc.add(a2, sizeof a2);
    sc.add(a4, sizeof a4);
    sc.add(g_collHolder, sizeof g_collHolder);
    sc.add(g_coll, sizeof g_coll);
    sc.add(g_spr, sizeof g_spr);
    sc.add(g_sub, sizeof g_sub);
    sys.declare(sc);
    static const uint32_t zv[4] = {0x00000000u, 0x80000000u, 0x7FC00000u, 0x3F800000u};
    for (int it = 0; it < 4000; ++it) {
        lab::fill(c.rng, self, sizeof self);
        FillFloats(c.rng, self + 0x18, 4);
        FillFloats(c.rng, self + 0x28, 0x48);
        lab::fill(c.rng, a1, sizeof a1);
        FillFloats(c.rng, a2, sizeof a2);
        FillFloats(c.rng, a4, sizeof a4);
        lab::fill(c.rng, g_collHolder, sizeof g_collHolder);
        lab::fill(c.rng, g_coll, sizeof g_coll);
        lab::fill(c.rng, g_spr, sizeof g_spr);
        lab::fill(c.rng, g_sub, sizeof g_sub);
        sys.fill(c.rng);
        lab::putp(self, 0, vSelf.slot);
        lab::putp(a1, 0, vA1.slot);
        lab::putp(a2, 0, vA2.slot);
        lab::putp(g_coll, 0, vColl.slot);
        lab::putp(sys.blk, 0x18A0, g_collHolder);
        lab::putp(g_collHolder, 0x1C, g_coll);
        for (int j = 0; j < 6; ++j) {
            lab::putp(self, 0x70 + 4 * j, g_spr[j]);
            lab::putp(g_spr[j], 4, g_sub[j]);
            if (c.rng.below(3) == 0) lab::put32(self, 0x30 + 12 * j, zv[c.rng.below(4)]);
        }
        const uint32_t sel = c.rng.u32();
        switch (sel & 7) {
        case 0: lab::putF(a4, 8, 5.0f); break;
        case 1: lab::put32(a4, 8, 0x7FC00000u); break;
        case 2: lab::putF(a4, 8, 4.0f); break;
        default: lab::putF(a4, 8, 5.0f + (float)c.rng.below(10000) / 100.0f); break;
        }
        if (((sel >> 4) & 3) == 0) lab::put32(a2, 0x64, lab::get32(a4, 8));
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { Clex(); return original(self, a1, a2, 0u, (const float*)a4); },
                  [&] { Clex(); return h2::impl::ZLightOverlay_vf055(self, k, a1, a2, 0u, (const float*)a4); });
    }
}
